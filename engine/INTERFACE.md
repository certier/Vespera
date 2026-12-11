# Engine ↔ App Interface v1

**Status: PROPOSED — not frozen. Joint AGENT-A / AGENT-B approval is required before app integration.**

## Process boundary

The app starts the engine only from the isolated Android `:game` process. The Compose/UI process must never call the blocking launch method. For v1, the JNI call remains synchronous and blocks until `JLI_Launch` returns. The app-side service is responsible for moving the call off the UI thread and supervising process lifetime.

## JNI surface

- Library: `libvespera_engine.so`
- Kotlin object: `dev.vespera.engine.NativeEngine`
- Entry point: `nativeLaunch(configJson: String): String`
- Success: `OK`
- Configuration failure: `ERROR[config]: <message>`
- Runtime/JVM bootstrap failure: `ERROR[2]: <message>`
- Non-zero Java launcher exit: `ERROR[<JLI exit code>]: <message>`

The JLI result is not conflated with Android process exit or crash status. Signal crashes and tombstone analysis belong to the process supervisor and are not reported as ordinary JLI return values.

## Exact v1 JSON

The Kotlin `String` input is UTF-16. JNI reads it with `GetStringChars` and converts it to standard UTF-8 before JSON parsing; unpaired surrogates are rejected. Native result strings are ASCII-safe before being passed to `NewStringUTF` (which expects Modified UTF-8).

The current parser accepts exactly these five top-level fields and rejects unknown fields. JSON input is limited to 1 MiB. All path values must be absolute. The app-side caller is responsible for supplying paths beneath its app-private storage root; native v1 checks absoluteness and delimiter safety but does not independently prove storage ownership. Embedded NUL bytes are rejected.

```json
{
  "javaHome": "/data/user/0/<package>/files/runtimes/<runtime-id>",
  "mainClass": "net.minecraft.client.main.Main",
  "classpath": [
    "/data/user/0/<package>/files/libraries/example.jar"
  ],
  "jvmArgs": [
    "-Xmx2G"
  ],
  "gameArgs": [
    "--username",
    "Player"
  ]
}
```

Field contract:

| Field | Type | Meaning |
|---|---|---|
| `javaHome` | non-empty string | Absolute root of a fully installed, ABI-matched Android JRE; must contain `release` and the expected JLI/JVM libraries. Must not contain `:`. Caller must ensure it is within app-private storage. |
| `mainClass` | non-empty string | Java binary class name, not a slash-separated path. |
| `classpath` | non-empty string array | Ordered absolute paths. Each item must not contain the `:` classpath-list separator. Native code joins entries with `:`. Caller must ensure all entries are within app-private storage. |
| `jvmArgs` | string array | JVM options only. Classpath options and `-Djava.class.path` are reserved for the engine. |
| `gameArgs` | string array | Exact main-class arguments, preserved as argv elements without shell parsing. |

Unknown fields currently fail with `unsupported launch config field`. In particular, `renderer`, `driver`, `env`, `logFd`, `instanceId`, `gameDir`, and `versionId` are **not part of v1 yet**. Do not send them and assume they are active. They require a jointly reviewed v2 schema and native implementation.

## Security and lifecycle

- The app must resolve paths from verified metadata and app-private storage; the engine does not download files.
- The caller must not put access tokens or secrets in JVM/game arguments. Arguments are not logged.
- Native code validates JSON syntax, duplicate keys, arrays, NULs, path shape, path-list separators and total input size.
- The caller must create an isolated game process and provide cancellation/log forwarding at the service layer. These features are not implemented in the current JNI prototype.
- Renderer and driver selection are separate future interfaces; the current engine does not load LWJGL, GLFW, Mesa, Turnip or any GPU driver.

## Build and test boundary

Android engine build (Android NDK, API 26+):

```sh
cmake -S engine -B build/engine-arm64 \
  -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-26 \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build/engine-arm64 --parallel
```

Host contract tests (requires a host JDK for JNI headers):

```sh
JAVA_HOME=/path/to/jdk cmake -S engine/test/native -B build/engine-host
cmake --build build/engine-host --parallel
ctest --test-dir build/engine-host --output-on-failure
```

Host tests use a fake `libjli.so`; they do not prove Android linker namespaces, real JVM startup, renderer support, or game launch. Those remain UNVERIFIED until Android NDK builds and real-device smoke tests pass.
