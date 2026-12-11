# Vespera native engine

This directory owns the Android-side native JVM bootstrap and its app-facing JNI contract. It is a Minecraft: Java Edition launcher engine, not a Bedrock/Wine compatibility layer.

## Source map

| Path | Responsibility |
|---|---|
| `CMakeLists.txt` | Android NDK shared-library target; arm64-v8a and x86_64; API 26+ guard. |
| `INTERFACE.md` | Proposed JNI request/response contract shared with the app owner. |
| `TASKS.md` | Engine implementation backlog and verification state. |
| `adr/` | Architecture decisions and unresolved platform constraints. |
| `kotlin/dev/vespera/engine/` | Thin Kotlin JNI declaration owned by the engine side. |
| `../native/include/vespera/` | Native internal interfaces. |
| `../native/src/` | JNI entry point, UTF-16/UTF-8 conversion, launch-config parser, logging and JVM bootstrap. |
| `test/native/` | Host CMake tests using a fake JLI shared library; not Android/runtime proof. |
| `../tools/build-engine/` | Static Android JRE ELF inspection tool and synthetic-fixture tests. |

The Android app and its Compose UI live outside this ownership boundary. The app team owns the isolated `:game` process and invokes `NativeEngine.nativeLaunch` from that process only.

## Android build

Requires Android NDK with CMake toolchain support:

```sh
cmake -S engine -B build/engine-arm64 \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build/engine-arm64 --parallel
```

For x86_64, use a separate build directory and set `-DANDROID_ABI=x86_64`. The CMake project rejects other ABIs and Android API levels below 26.

## Host contract tests

```sh
JAVA_HOME=/path/to/jdk cmake -S engine/test/native -B build/engine-host
cmake --build build/engine-host --parallel
ctest --test-dir build/engine-host --output-on-failure
```

These tests check config parsing, JNI Unicode conversion and the JLI adapter call contract against a fake library. They do not start a real JVM.

See [the JRE inspection tool](../tools/build-engine/README.md) for ABI, JLI export and ELF dependency auditing before runtime-load experiments. Its report is static-only and does not prove Android linker namespace compatibility.

## Current release blockers

1. The Android linker path update currently relies on private Bionic symbols. This is a prototype-only path, not a production compatibility guarantee. See [ADR-007](adr/ADR-007-android-linker-loading.md).
2. No Android NDK build or real Android JLI smoke test is recorded yet.
3. Runtime versions and redistribution licenses are not approved for shipping.
4. Isolated-process lifecycle, cancellation, log streaming, crash capture, LWJGL/GLFW, renderer selection and driver activation are not implemented.

Read [INTERFACE.md](INTERFACE.md) before changing JNI request fields. The v1 schema is deliberately strict and rejects fields that native code does not implement.
