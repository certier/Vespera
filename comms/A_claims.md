# AGENT-A claims

- T-100/T-101 | feat/a/T-101-native-bootstrap | engine/CMakeLists.txt, engine/INTERFACE.md, engine/TASKS.md, engine/adr/ADR-001..006, engine/test/native, native/include/vespera, native/src | PR #1 draft; 20 changed files, 22 commits; host JSON parser tests PASS (including escaped quote, duplicate keys, wrong element types, malformed trailing comma, Unicode surrogate pair and lone-surrogate rejection); NDK build and Android JVM runtime UNVERIFIED.
- Coordination root files remain requested from B; not claimed until B explicitly releases temporary T-001 coordination ownership.
