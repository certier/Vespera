# ADR-007: Android runtime library loading

**Status: BLOCKED — no production-safe runtime loading strategy proven yet.**

## Context

Vespera downloads or installs an Android JRE in app-private storage. The native process must load that runtime's `libjli.so` and allow the launcher to load the matching `libjvm.so` and its dependencies. The current prototype attempts to resolve `android_update_LD_LIBRARY_PATH` or `__loader_android_update_LD_LIBRARY_PATH` from `libdl.so` to add the runtime folders to the active linker search path.

These are private implementation symbols, not a stable NDK API contract. Android's NDK guidance explicitly recommends against private C/C++ symbols because they may be absent or change between devices/releases. The Android NDK documents `android_dlopen_ext` as a public loader function, but the namespace-selection flag `ANDROID_DLEXT_USE_NAMESPACE` is marked internal-only and Android states there is no NDK API for creating/selecting arbitrary namespaces.

## Decision

- Keep the current private-symbol path clearly marked as experimental and fail-closed. It is not approved for release or broad API 26+ support.
- Do not add a symbol-name fallback list or other private linker entry points as a compatibility workaround.
- The engine must not report the Android JRE as launchable solely because files and ELF symbols were found.
- A production strategy must be selected only after examining the exact runtime build's ELF dependencies and testing the loading method on real Android versions and ABIs.

## Candidate strategies to prove

1. **App-private absolute-path loading:** load the exact `libjli.so` path and verify that its transitive dependencies and JLI's computed `libjvm.so` path resolve inside the app namespace. This likely requires the JRE build to supply suitable `DT_RUNPATH`/origin-relative lookup or absolute paths. Merely changing the process environment with `setenv(LD_LIBRARY_PATH)` after startup is not proof that Bionic's active search list changes.
2. **JRE packaging integrated with APK native-library install paths:** determine whether the JRE can be packaged and installed in a linker-visible location without violating APK packaging, storage, size, or redistribution constraints.
3. **Process-exec launcher:** validate a runtime-specific Android `bin/java` execution path in the app's own process context. It must not depend on shell/root access and must preserve app-private storage and lifecycle requirements.

The choice must cover arm64-v8a and x86_64 on API 26, 29, 31, 34 and a current API target. Tests must include direct JLI load, transitive dependencies, JLI's JVM-path selection, Java main invocation, clean exit and crash reporting.

## Consequences

The JLI bridge remains useful as an ABI/argv prototype, but Android runtime loading is a release blocker. Do not describe the engine as working on Android until this ADR is resolved and real-device tests pass.

## References

- [Android NDK Dynamic Linker reference](https://developer.android.com/ndk/reference/group/libdl): documents `android_dlopen_ext`; marks namespace loading as internal-only.
- [Android linker changes for NDK developers](https://android.googlesource.com/platform/bionic/+/master/android-changes-for-ndk-developers.md): private platform APIs are restricted and discouraged for apps.
- [AOSP: Namespaces for native libraries](https://source.android.com/docs/core/permissions/namespaces_libraries): describes namespace isolation introduced in Android 7.0.
- [Termux Android OpenJDK launcher patch](https://github.com/termux/termux-packages/blob/master/packages/openjdk-25/0011-Fix-libjvm.so-path-when-run-from-Android-app.patch): illustrates why Android JLI's executable-path calculation must use `JAVA_HOME`; this does not, by itself, prove Vespera's runtime loading.
