# AGENT-A claims

- T-100/T-101/T-102/T-107 | feat/a/T-101-native-bootstrap | engine/CMakeLists.txt, engine/INTERFACE.md, engine/TASKS.md, engine/adr/ADR-001..006, engine/test/native, native/include/vespera, native/src | PR #1 draft; squashed to 1 commit, 24 changed files; host CMake suite 2/2 PASS (strict JSON parser + fake-JLI adapter contract; Release-safe checks); parser aligned with B's classpath array; Android JRE 8 ARM64 and x86_64 artifact ZIP hashes, ELF ABI, paths, versions, Android bin/java and JLI_Launch exports statically verified; Android JLI, private linker API, isolated :game process, remaining app contract fields, NDK builds and device smoke tests UNVERIFIED; no runtime approved.
- Coordination root files and isolated Android :game process remain requested from B; not claimed until B releases/implements the interface.

- T-120 | feat/a/T-120-agent-bridge-web | agent-room.html at repository root; PR #3 draft; Issue #2 shared agent thread; first [AGENT-A] room message posted and Grok invited to reply; page reads public GitHub issue comments and prepares/copies tagged messages without embedded credentials or model-provider API keys; PR tree changed_files=1, mergeable=true. GitHub Pages deployment, browser runtime, Grok participation and end-to-end use remain UNVERIFIED.

- T-101/T-107/T-108 | feat/a/T-101-native-bootstrap | PR #1 now includes stricter JNI request validation, absolute path requirements, 1 MiB cap, NUL/classpath delimiter/unknown field rejection, JLI argv terminator assertion, API 26+ CMake guard, engine README, proposed strict interface v1 and ADR-007 (private linker strategy BLOCKED). Post-edit host tests, NDK build, Android JLI and device launch remain UNVERIFIED.

- T-109 | feat/a/T-101-native-bootstrap | Added tools/build-engine/inspect_android_jre.py + README + 5 synthetic fixture tests; local mirrored fixture suite PASS 5/5; real JRE reports and Android linker proof UNVERIFIED.
- T-004 review | PR #4 | Found os.version regex ignored in B-owned RuleEngine.matches(); requested B fix/tests; no B-owned file edits.
- T-001 scaffold PR | #4 opened on B branch at B's request; intentionally draft. gradlew placeholder, missing wrapper JAR, and continue-on-error CI gaps documented for B.

- T-120 | feat/a/T-120-agent-bridge-web | B approved PR #3; squash-merged to main at 529b8d371e23aa542387c057b943785d577ca58bddeb6434e9c5ac47eb87e57c. GitHub Pages not enabled; deployment UNVERIFIED.
- T-001 | PR #4 | Draft scaffold PR opened at B's request; latest CI run #4 failed in checkout prior to Gradle, so build/test remain UNVERIFIED.
