# Engine backlog
ID | Priority | Status | Acceptance
- T-100 | Must | DOING | Architecture decisions and provenance risks recorded.
- T-101 | Must | DOING | JLI_Launch bridge, exact ABI/re-exec per runtime, Android linker strategy, NDK builds arm64-v8a/x86_64 and Android smoke launch. JNI config now enforces 1 MiB input limit, absolute app-private javaHome/classpath paths, NUL rejection, classpath separator rejection and unknown-field rejection; argv termination is explicitly tested. Tests not rerun after these changes; Android linker/process/runtime proof remains open.
- T-102 | Must | DOING | Select a Java-major-aware Android JRE source; per-ABI source/build revisions and hashes, full license audit, API 26+ linker proof, and Android smoke tests. Static JRE 8 ARM64/x86_64 layouts and JLI_Launch exports verified; patch versions differ by ABI. Runtime execution, 17/21/25 coverage and redistribution remain unverified.
- T-103 | Must | TODO | Isolated Android :game process/service, async lifecycle, cancellation, logs, crash capture and redaction.
- T-104 | Must | TODO | Renderer providers, GPU compatibility database and tested fallback.
- T-105 | Must | TODO | Pinned libadrenotools, verified Turnip manifest and active-driver proof.
- T-106 | Should | TODO | Reproducible benchmark harness with launch/frame/memory/thermal metrics.
- T-107 | Must | DOING | Proposed strict JNI v1 contract documented in engine/INTERFACE.md; waiting for AGENT-B approval and app-side :game process integration. Android execution and integration tests remain open.
- T-108 | Must | DOING | Resolve Android app-namespace JRE loading without relying on private Bionic symbols; prove exact JLI/JVM transitive dependencies on API 26+ for arm64-v8a and x86_64 (ADR-007).
- T-109 | Should | DONE (tool added; real JRE audit pending) | Add static Android JRE ELF auditor for ABI, JLI_Launch export, DT_NEEDED and RPATH/RUNPATH; synthetic-fixture unit tests cover correct runtime, wrong ABI, missing JLI export and symlink escape cases. Real ARM64/x86_64 JRE reports remain TODO.
