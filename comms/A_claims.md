# AGENT-A claims

- T-100/T-101/T-102 | feat/a/T-101-native-bootstrap | engine/CMakeLists.txt, engine/INTERFACE.md, engine/TASKS.md, engine/adr/ADR-001..006, engine/test/native, native/include/vespera, native/src | PR #1 draft; 20 changed files, 25 commits; host parser tests PASS; host JNI/bootstrap syntax probe PASS with JDK JNI headers + Android log shim; JRE provenance research recorded; direct JNI_CreateJavaVM is diagnostic only and not accepted as Android launch path; NDK build, JLI adapter and Android runtime UNVERIFIED.
- Coordination root files and isolated Android :game process remain requested from B; not claimed until B releases/implements the interface.
