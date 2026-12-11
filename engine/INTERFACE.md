# Engine ↔ App Interface v1
Status: PROPOSED; AGENT-B approval required.

JNI library: `libvespera_engine.so`; adapter class: `dev.vespera.engine.NativeEngine`; method: `nativeLaunch(configJson: String): String`. Returns `OK` for a zero JLI exit code or `ERROR[code]: message` for validation/loader/JLI failure. The call blocks until the Java launcher exits; invoke it only from the isolated Android `:game` process, never the UI process.

Required JSON:
- `javaHome`: absolute app-private JRE root containing the `release` metadata file and ABI-specific libraries.
- `mainClass`: Java binary class name.
- `classpath`: ordered array of verified jar paths; the native adapter joins these with the Android `:` path separator.
- `jvmArgs`: ordered JVM option strings; classpath options are forbidden here.
- `gameArgs`: ordered application arguments.

The native parser validates JSON syntax, string escaping, Unicode escapes, required field types, duplicate keys, and string-array element types. The JLI adapter derives runtime version from `javaHome/release`, sets `JAVA_HOME` and `PATH`, builds a shell-free argv, loads `libjli.so`, resolves `JLI_Launch`, and updates Android's linker search path using the platform linker symbol. Missing linker symbols or JLI exports fail closed.

JLI is an internal OpenJDK launcher ABI, not a stable public JNI API. The adapter must be validated against the exact pinned runtime build and major version. The Android JRE patch uses JAVA_HOME to derive its executable path; a desktop JLI host invocation is not a valid substitute for an Android-targeted runtime.

Log tags: VesperaEngine, VesperaConfig, VesperaJLI. Never log tokens or secret-bearing args. Renderer/driver identifiers are a future versioned extension. The engine does not yet implement process isolation, cancellation, log streaming, renderer selection, or driver activation.

Host tests (requires a JDK for JNI headers):
```sh
JAVA_HOME=/path/to/jdk cmake -S engine/test/native -B /tmp/vespera-host-tests
cmake --build /tmp/vespera-host-tests -j2
ctest --test-dir /tmp/vespera-host-tests --output-on-failure
```
The host suite contains a strict JSON parser test and a fake-libjli adapter test. The latter validates ABI argument order, release metadata parsing, JRE path discovery and dynamic symbol resolution; it does not run a real JVM.

The JLI/bootstrap translation unit passes a host syntax-only compile against JDK 21 JNI headers. A host JLI invocation did not complete because desktop JLI attempted to re-exec the host test process; Android-specific JLI behavior remains unverified. These checks are not Android NDK or runtime evidence.
