# ADR-003: JVM launch pipeline
Status: Proposed; JLI bridge implemented as an unverified prototype. Android linker and isolated-process integration remain open.

## Launch model
The Android Java app already runs on ART. The Android OpenJDK launcher pattern inspected in Amethyst/Pojav uses a Java native bridge, loads the runtime's `libjli.so`, resolves exported `JLI_Launch`, and passes a normal Java launcher argv. `JLI_Launch` loads the runtime JVM and starts the requested main class. OpenJDK source exports this entry point and declares its 14-argument ABI in the JDK source header. This is an internal launcher ABI, not a stable public JNI API; pin and validate it against each exact JRE source revision and major version.

Vespera's native bootstrap resolves `JLI_Launch` from `libjli.so`, derives the version from the runtime `release` file, sets `JAVA_HOME` and `PATH`, builds argv without a shell, and updates Android's linker path through the platform symbol. A host CMake test with a fake libjli passed; it verifies runtime path discovery, release metadata parsing, environment setup, symbol resolution and the exact JLI argument contract. It is not a real JVM test. The real desktop OpenJDK JLI probe attempted to re-exec the host executable and failed; Android's patch has a separate `__ANDROID__` SetExecname branch using `JAVA_HOME/bin/java`. The Android-specific re-exec path still requires a real Android smoke test.

It must run from an isolated Android `:game` process/service; the app/UI process must not host JLI until lifecycle and crash behavior are proven.

## Android linker requirements
A runtime is stored in app-private files, not in the app's normal native library directory. Ordinary `setenv("LD_LIBRARY_PATH", ...)` after process startup is not sufficient. The current prototype resolves Android's private `android_update_LD_LIBRARY_PATH` or `__loader_android_update_LD_LIBRARY_PATH` symbol from `libdl.so`, updates the linker search path, and then loads `libjli.so`. If neither symbol exists, it fails closed.

This private API is platform-sensitive and may change or be hidden. Namespace loading is a separate concern; direct absolute-path `dlopen` is not proof that every dependency can be loaded. A possible dependency for investigation is `alexytomi/androidnsbypass` at commit `39026fd27bb3b3dd6560114101eaa4f00be3a0cb`. Its README claims Android 7+ support; its repository declares MIT licensing except the compatibility header, which is BSD-2-Clause. It is NOT integrated or approved; review source, dependency behavior, API coverage and licenses before adopting it.

Required loader work:
- locate ABI-matched `libjli.so` and `libjvm.so` under the verified runtime root;
- update the permitted loader path and load dependencies with correct global visibility;
- resolve `JLI_Launch` and verify the ABI for the exact runtime build;
- capture loader errors and fail without crashing the UI process;
- test API 26, 29, 31, 34 and current Android on arm64-v8a and x86_64.

## Launch contract
Construct argv without a shell: program name, JVM options, classpath option and value, main class, then game arguments. Derive Java major and full runtime version from verified runtime metadata; never hard-code an unrelated `FULL_VERSION`. Reject embedded NUL bytes. Keep secrets out of logs. Invoke from isolated process with cancellation, structured logs and crash capture.

LWJGL requires Android-specific native libraries and a GLFW-compatible Android surface/input bridge; desktop natives are not assumed compatible. Renderer selection and driver activation remain separate versioned interfaces.

## Required proof
Verify JLI ABI and re-exec behavior against each supported JRE major; verify linker path and namespace behavior on API 26+; run an Android-targeted Java smoke main; test startup and clean exit on arm64-v8a and x86_64. No runtime/device compatibility is claimed until these pass.

References:
- https://github.com/AngelAuraMC/Amethyst-Android/blob/v3_openjdk/app_pojavlauncher/src/main/java/net/kdt/pojavlaunch/utils/JREUtils.java
- https://github.com/AngelAuraMC/Amethyst-Android/blob/v3_openjdk/app_pojavlauncher/src/main/jni/jre_launcher.c
- https://github.com/AngelAuraMC/angelauramc-openjdk-build/blob/buildjre8/patches/jdk8u_android.diff
- https://github.com/openjdk/jdk17u/blob/master/src/java.base/share/native/libjli/java.c
- https://github.com/openjdk/jdk/blob/master/src/java.base/unix/native/libjli/java_md.c
- https://github.com/alexytomi/androidnsbypass
