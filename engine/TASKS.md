# Engine backlog
ID | Priority | Status | Acceptance
- T-100 | Must | DOING | Architecture decisions and provenance risks recorded.
- T-101 | Must | DOING | JLI_Launch bridge through app-private JRE loader; exact ABI and Android re-exec behavior per runtime major; Android linker namespace handling; NDK builds arm64-v8a/x86_64; Android smoke launch and stable errors. Host parser and fake-JLI adapter tests pass; Android linker/process/runtime proof remains open.
- T-102 | Must | DOING | Select a Java-major-aware Android JRE source; per-ABI source/build revisions and hashes, full license audit, API 26+ linker proof, and Android smoke tests. Static JRE 8 ARM64/x86_64 layouts and JLI_Launch exports verified; patch versions differ by ABI. Runtime execution, 17/21/25 coverage and redistribution remain unverified.
- T-103 | Must | TODO | Isolated Android :game process/service, async lifecycle, cancellation, logs, crash capture and redaction.
- T-104 | Must | TODO | Renderer providers, GPU compatibility database and tested fallback.
- T-105 | Must | TODO | Pinned libadrenotools, verified Turnip manifest and active-driver proof.
- T-106 | Should | TODO | Reproducible benchmark harness with launch/frame/memory/thermal metrics.
- T-107 | Must | TODO | Freeze interface with AGENT-B approval and integration tests.
