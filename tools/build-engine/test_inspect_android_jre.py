import json
import os
import tempfile
import unittest
from pathlib import Path

from inspect_android_jre import InspectionError, inspect_runtime


class InspectAndroidJreTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.readelf = self.root / "fake-readelf"
        self.readelf.write_text(r'''#!/usr/bin/env python3
import os
import sys
path = sys.argv[-1]
name = os.path.basename(path)
if sys.argv[1] == "-h":
    print("  Class:                             ELF64")
    print("  Data:                              2's complement, little endian")
    print("  Machine:                           AArch64")
elif sys.argv[1] == "-d":
    if name == "libjli.so":
        print("  (NEEDED) Shared library: [libjvm.so]")
        print("  (NEEDED) Shared library: [libc.so]")
        print("  (RUNPATH) Library runpath: [$ORIGIN/../server]")
    elif name == "libjvm.so":
        print("  (NEEDED) Shared library: [libruntime-helper.so]")
        print("  (NEEDED) Shared library: [liblog.so]")
    else:
        print("")
elif sys.argv[1] == "--dyn-syms":
    if name == "libjli.so":
        print("   12: 0000000000010000  100 FUNC GLOBAL DEFAULT  10 JLI_Launch")
else:
    sys.exit(2)
''', encoding="utf-8")
        self.readelf.chmod(0o755)
        (self.root / "release").write_text('JAVA_VERSION="21.0.5"\n', encoding="utf-8")
        self.lib = self.root / "lib" / "aarch64"
        (self.lib / "jli").mkdir(parents=True)
        (self.lib / "server").mkdir(parents=True)
        (self.lib / "jli" / "libjli.so").touch()
        (self.lib / "server" / "libjvm.so").touch()
        (self.lib / "libruntime-helper.so").touch()

    def tearDown(self):
        self.temp.cleanup()

    def test_reports_abi_jli_symbol_and_external_dependencies(self):
        report = inspect_runtime(self.root, "arm64-v8a", str(self.readelf))
        self.assertEqual(report["java_version"], "21.0.5")
        self.assertEqual(report["abi"], "arm64-v8a")
        self.assertTrue(report["libjli"]["jli_launch_exported"])
        dependencies = report["dependency_audit"]
        self.assertIn("libruntime-helper.so", dependencies["runtime_bundled"])
        self.assertIn("libc.so", dependencies["external_not_resolved_by_this_tool"])
        self.assertIn("liblog.so", dependencies["external_not_resolved_by_this_tool"])
        self.assertEqual(report["runtime_linker_namespace_compatibility"], "UNVERIFIED")

    def test_rejects_wrong_abi(self):
        with self.assertRaises(InspectionError):
            inspect_runtime(self.root, "x86_64", str(self.readelf))

    def test_rejects_missing_jli_export(self):
        source = self.readelf.read_text(encoding="utf-8")
        self.readelf.write_text(source.replace("JLI_Launch", "SomeOtherSymbol"), encoding="utf-8")
        with self.assertRaises(InspectionError):
            inspect_runtime(self.root, "arm64-v8a", str(self.readelf))

    def test_external_symlink_is_not_reported_as_bundled(self):
        external = self.root.parent / (self.root.name + "-outside.so")
        external.touch()
        helper = self.lib / "libruntime-helper.so"
        helper.unlink()
        helper.symlink_to(external)
        try:
            report = inspect_runtime(self.root, "arm64-v8a", str(self.readelf))
            dependencies = report["dependency_audit"]
            self.assertNotIn("libruntime-helper.so", dependencies["runtime_bundled"])
            self.assertIn("libruntime-helper.so", dependencies["external_not_resolved_by_this_tool"])
        finally:
            external.unlink(missing_ok=True)

    def test_rejects_jli_symlink_that_escapes_runtime(self):
        external = self.root.parent / (self.root.name + "-outside-jli.so")
        external.touch()
        jli = self.lib / "jli" / "libjli.so"
        jli.unlink()
        jli.symlink_to(external)
        try:
            with self.assertRaises(InspectionError):
                inspect_runtime(self.root, "arm64-v8a", str(self.readelf))
        finally:
            external.unlink(missing_ok=True)


if __name__ == "__main__":
    unittest.main()
