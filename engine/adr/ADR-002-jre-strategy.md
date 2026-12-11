# ADR-002: JRE strategy
Status: Proposed; no runtime approved for redistribution.

## Selection rule
Read `javaVersion.majorVersion` from the official per-version JSON for every selected Minecraft version. Do not infer Java major from a hard-coded game-version table. The runtime manifest must bind a runtime to Java major, ABI, minimum Android API, source revision, build recipe, package digest and license set.

## Candidate research (2026-12-11)
- `AngelAuraMC/angelauramc-openjdk-build` is an active fork of the archived PojavLauncherTeam multiarch builder. Its `buildjre8` branch is `f03a5a05d76394bc3e91317e9ff4b8c21e5cb802`. GitHub Actions run `41266229539` completed successfully on 2026-11-01.
- Downloaded and hash-verified the Android ARM64 artifact ZIP: 28,029,649 bytes, SHA-256 `4f0270750b262945603544a5fb46648e7fc2bc5089b0d8922aab606ea57a8bbf`. Its inner archive contains `lib/aarch64/jli/libjli.so` and `lib/aarch64/server/libjvm.so`; both are AArch64 ELF. `bin/java` is also AArch64 ELF with Android linker interpreter `/system/bin/linker64`. The JRE `release` file reports `JAVA_VERSION="1.8.0_482"`. `readelf -Ws` confirms an exported `JLI_Launch` symbol in libjli.
- Downloaded and hash-verified the Android x86_64 artifact ZIP: 29,162,284 bytes, SHA-256 `3dc0d7db1e00351a62020d5b040cb2074482ac24810a0dcfd5a0a55fec99c768`. Its inner archive contains `lib/amd64/jli/libjli.so` and `lib/amd64/server/libjvm.so`; both are x86-64 ELF. `bin/java` is x86-64 ELF with Android linker interpreter `/system/bin/linker64`. Its `release` file reports `JAVA_VERSION="1.8.0_512"`. `readelf -Ws` confirms an exported `JLI_Launch` symbol in libjli.
- Important: the same workflow run produced different Java 8 patch levels across ABIs (ARM64 `1.8.0_482`, x86_64 `1.8.0_512`). Runtime manifests must pin version and hash independently per ABI; never assume a shared build number.
- The Actions artifacts expire on 2027-01-30. Static ZIP/ELF inspection verifies layout, ABI and symbol presence only; neither artifact has been executed on Android or validated against API 26+.
- The Android patchset `patches/jdk8u_android.diff` includes an Android-specific `SetExecname` branch that uses `JAVA_HOME/bin/java` because `/proc/self/exe` points to Android's app_process. This explains why desktop OpenJDK JLI is not a valid host substitute for Android JLI.
- Amethyst-Android's documented build workflow downloads its JRE 8 artifact from that builder. Its README lists OpenJDK 8/17/21 ports, but its current workflow has the JRE 17/21/25 download steps commented out. This is an ecosystem precedent only; Vespera must independently verify each major and ABI.
- The original `PojavLauncherTeam/android-openjdk-build-multiarch` repository is archived (2025-05-19); its README calls for NDK r10e. Do not adopt that build process unchanged.
- The runtime-builder repositories expose no GitHub license metadata, and the inspected root trees do not contain a repository-level LICENSE file. This does not establish that OpenJDK source is unlicensed; it means the exact OpenJDK revision, patches, build scripts, bundled dependencies and redistribution obligations have not been audited.

## Decision
Do not bundle or redistribute any candidate yet. Preferred direction remains a reproducible Android-targeted OpenJDK build pinned to exact upstream source and patch revisions, or a vetted external runtime source only after provenance and license review. Never bundle Mojang/Microsoft game files.

## Required proof before approval
1. Confirm Java-major coverage for every supported official Minecraft version, including current and future majors (do not assume JRE 8/17/21 is sufficient).
2. Produce stable immutable packages for arm64-v8a and x86_64 with per-ABI SHA-256, source commit, patch set, build workflow/run, dependency SBOM and complete license notices. Temporary Actions artifacts are not a release channel.
3. Verify the runtime's minimum Android API, Bionic compatibility, ELF dependencies, executable layout, `libjvm.so` location, JLI ABI, JIT behavior and linker namespace behavior on API 26 and later.
4. Test actual startup and a Java smoke main on Android devices/emulators for each runtime major/ABI.
5. Keep downloads in app-private storage; verify digest before extraction; reject path traversal; never execute an unverified package.

References:
- https://github.com/AngelAuraMC/angelauramc-openjdk-build
- https://github.com/AngelAuraMC/Amethyst-Android
- https://github.com/PojavLauncherTeam/android-openjdk-build-multiarch
