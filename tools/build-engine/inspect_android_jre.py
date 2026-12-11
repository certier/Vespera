#!/usr/bin/env python3
"""Static Android JRE ELF audit for Vespera.

This tool inspects runtime artifacts only. It does not prove Bionic namespace
visibility, successful dlopen, JLI startup, or device compatibility.
"""
from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from collections import deque
from pathlib import Path
from typing import Any


ABI_MACHINE = {
    "arm64-v8a": ("AArch64",),
    "x86_64": ("X86-64", "x86-64"),
}
RUNTIME_ROOTS = {
    "arm64-v8a": ("lib/aarch64", "lib/arm64", "lib"),
    "x86_64": ("lib/x86_64", "lib/amd64", "lib"),
}


class InspectionError(RuntimeError):
    """Raised when the requested runtime cannot be inspected."""


def run_readelf(readelf: str, *args: str, path: Path) -> str:
    result = subprocess.run(
        [readelf, *args, str(path)],
        check=False,
        capture_output=True,
        text=True,
        errors="replace",
    )
    if result.returncode != 0:
        detail = result.stderr.strip() or result.stdout.strip() or "unknown readelf error"
        raise InspectionError(f"readelf failed for {path}: {detail}")
    return result.stdout


def read_elf_header(readelf: str, path: Path) -> dict[str, str]:
    output = run_readelf(readelf, "-h", path=path)
    values: dict[str, str] = {}
    for key in ("Class", "Data", "Machine"):
        match = re.search(rf"^\s*{key}:\s*(.+?)\s*$", output, re.MULTILINE)
        if match:
            values[key.lower()] = match.group(1)
    missing = [key for key in ("class", "data", "machine") if key not in values]
    if missing:
        raise InspectionError(f"could not parse ELF {', '.join(missing)} for {path}")
    return values


def read_dynamic(readelf: str, path: Path) -> dict[str, list[str]]:
    output = run_readelf(readelf, "-d", path=path)
    needed = re.findall(r"\(NEEDED\).*?\[([^]]+)\]", output)
    runpaths: list[str] = []
    for tag, value in re.findall(r"\((RUNPATH|RPATH)\).*?\[([^]]*)\]", output):
        for entry in value.split(":"):
            if entry:
                runpaths.append(entry)
    return {"needed": needed, "runpaths": runpaths}


def exports_jli_launch(readelf: str, path: Path) -> tuple[bool, str | None]:
    output = run_readelf(readelf, "--dyn-syms", "--wide", path=path)
    for line in output.splitlines():
        columns = line.split()
        if not columns or not columns[-1].split("@", 1)[0] == "JLI_Launch":
            continue
        if "GLOBAL" in columns and "DEFAULT" in columns and "UND" not in columns:
            return True, line.strip()
    return False, None


def parse_java_version(home: Path) -> str:
    release = home / "release"
    if not release.is_file():
        raise InspectionError(f"missing runtime release metadata: {release}")
    content = release.read_text(encoding="utf-8", errors="replace")
    match = re.search(r'^JAVA_VERSION="([^"]+)"\s*$', content, re.MULTILINE)
    if not match:
        raise InspectionError(f"JAVA_VERSION is missing from {release}")
    return match.group(1)


def locate_layout(home: Path, abi: str) -> tuple[Path, Path, Path]:
    for relative_root in RUNTIME_ROOTS[abi]:
        root = home / relative_root
        for jli in (root / "jli/libjli.so", root / "libjli.so"):
            if not jli.is_file():
                continue
            for jvm in (
                root / "server/libjvm.so",
                root / "client/libjvm.so",
                root / "libjvm.so",
            ):
                if jvm.is_file():
                    return root, jli, jvm
    raise InspectionError(
        f"could not locate matching libjli.so and libjvm.so under {home} for {abi}"
    )


def machine_matches(header: dict[str, str], abi: str, path: Path) -> None:
    if header["class"] != "ELF64":
        raise InspectionError(f"{path}: expected ELF64, got {header['class']}")
    if "little endian" not in header["data"].lower():
        raise InspectionError(f"{path}: expected little-endian ELF, got {header['data']}")
    machine = header["machine"].upper()
    if not any(expected.upper() in machine for expected in ABI_MACHINE[abi]):
        raise InspectionError(f"{path}: {header['machine']} does not match {abi}")


def expand_runpaths(library: Path, entries: list[str]) -> list[Path]:
    expanded: list[Path] = []
    origin = library.parent
    for entry in entries:
        value = entry.replace("${ORIGIN}", str(origin)).replace("$ORIGIN", str(origin))
        candidate = Path(value)
        if not candidate.is_absolute():
            candidate = origin / candidate
        expanded.append(candidate)
    return expanded


def inspect_runtime(home: Path, abi: str, readelf: str) -> dict[str, Any]:
    home = home.resolve(strict=True)
    if not home.is_dir():
        raise InspectionError(f"JRE home is not a directory: {home}")

    version = parse_java_version(home)
    library_root, jli, jvm = locate_layout(home, abi)
    try:
        jli = jli.resolve().relative_to(home)
        jvm = jvm.resolve().relative_to(home)
    except ValueError as exc:
        raise InspectionError("JLI/JVM symlink escapes the JRE home") from exc
    jli = home / jli
    jvm = home / jvm

    headers: dict[Path, dict[str, str]] = {}
    dynamics: dict[Path, dict[str, list[str]]] = {}

    for library in (jli, jvm):
        header = read_elf_header(readelf, library)
        machine_matches(header, abi, library)
        headers[library] = header
        dynamics[library] = read_dynamic(readelf, library)

    jli_exported, jli_symbol = exports_jli_launch(readelf, jli)
    if not jli_exported:
        raise InspectionError(f"{jli}: exported JLI_Launch symbol not found")

    # Index runtime-owned shared objects. External/system dependencies remain
    # explicitly unresolved; this tool does not guess the device's linker policy.
    library_index: dict[str, list[Path]] = {}
    for candidate in home.rglob("*.so"):
        if not candidate.is_file():
            continue
        resolved = candidate.resolve()
        try:
            resolved.relative_to(home)
        except ValueError:
            # A symlink that escapes the extracted runtime is not bundled.
            continue
        bucket = library_index.setdefault(candidate.name, [])
        if resolved not in bucket:
            bucket.append(resolved)

    queue: deque[Path] = deque((jli.resolve(), jvm.resolve()))
    inspected: set[Path] = set()
    bundled: dict[str, list[str]] = {}
    external: dict[str, list[str]] = {}
    ambiguous: dict[str, list[str]] = {}
    abi_mismatches: list[str] = []
    library_reports: list[dict[str, Any]] = []

    while queue:
        library = queue.popleft()
        if library in inspected:
            continue
        inspected.add(library)

        header = headers.get(library)
        if header is None:
            header = read_elf_header(readelf, library)
            try:
                machine_matches(header, abi, library)
            except InspectionError as exc:
                abi_mismatches.append(str(exc))
                continue
            headers[library] = header

        dynamic = dynamics.get(library)
        if dynamic is None:
            dynamic = read_dynamic(readelf, library)
            dynamics[library] = dynamic

        library_reports.append({
            "path": str(library.relative_to(home)),
            "needed": dynamic["needed"],
            "rpath_runpath": dynamic["runpaths"],
        })

        preferred_dirs = expand_runpaths(library, dynamic["runpaths"])
        preferred_dirs.append(library.parent)

        for dependency in dynamic["needed"]:
            if "/" in dependency:
                candidate = Path(dependency)
                candidates = [candidate.resolve()] if candidate.is_file() else []
            else:
                candidates = library_index.get(dependency, [])

            if not candidates:
                external.setdefault(dependency, []).append(str(library.relative_to(home)))
                continue

            preferred = [
                candidate for directory in preferred_dirs
                for candidate in candidates
                if candidate.parent == directory.resolve()
            ]
            unique_preferred = list(dict.fromkeys(preferred))
            if len(unique_preferred) == 1:
                resolved = unique_preferred[0]
            elif len(candidates) == 1:
                resolved = candidates[0]
            else:
                ambiguous[dependency] = sorted(
                    str(candidate.relative_to(home)) for candidate in candidates
                )
                continue

            bundled.setdefault(dependency, []).append(str(resolved.relative_to(home)))
            if resolved not in inspected:
                queue.append(resolved)

    return {
        "java_version": version,
        "abi": abi,
        "jre_home": str(home),
        "library_root": str(library_root.relative_to(home)),
        "libjli": {
            "path": str(jli.relative_to(home)),
            "elf": headers[jli],
            "jli_launch_exported": jli_exported,
            "jli_launch_symbol": jli_symbol,
        },
        "libjvm": {
            "path": str(jvm.relative_to(home)),
            "elf": headers[jvm],
        },
        "dependency_audit": {
            "runtime_bundled": {key: sorted(set(value)) for key, value in sorted(bundled.items())},
            "external_not_resolved_by_this_tool": {
                key: sorted(set(value)) for key, value in sorted(external.items())
            },
            "ambiguous_runtime_matches": ambiguous,
            "abi_mismatches": abi_mismatches,
            "libraries_inspected": sorted(library_reports, key=lambda item: item["path"]),
        },
        "runtime_linker_namespace_compatibility": "UNVERIFIED",
        "real_jli_launch": "UNVERIFIED",
        "note": (
            "Static ELF inspection only. External dependencies, Bionic namespace "
            "visibility, transitive runtime loading and JLI execution require Android "
            "device or emulator evidence."
        ),
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--java-home", required=True, type=Path)
    parser.add_argument("--abi", required=True, choices=sorted(ABI_MACHINE))
    parser.add_argument(
        "--readelf",
        default=os.environ.get("LLVM_READELF") or shutil.which("llvm-readelf") or shutil.which("readelf"),
        help="llvm-readelf or readelf executable (default: LLVM_READELF, llvm-readelf, readelf)",
    )
    parser.add_argument("--output", type=Path, help="write JSON report to this file")
    args = parser.parse_args()

    if not args.readelf:
        print("error: neither llvm-readelf nor readelf was found; pass --readelf", file=sys.stderr)
        return 2

    try:
        report = inspect_runtime(args.java_home, args.abi, args.readelf)
    except (InspectionError, OSError) as exc:
        print(f"JRE inspection failed: {exc}", file=sys.stderr)
        return 1

    rendered = json.dumps(report, indent=2, sort_keys=True)
    if args.output:
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(rendered + "\n", encoding="utf-8")
    print(rendered)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
