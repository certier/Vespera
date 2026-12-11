# STATE.md — Single Source of Truth

**Phase:** P1 Skeleton (B leads)
**Milestone:** v0.1.0 foundation
**Last updated:** 2026-12-11T11:40Z by AGENT-B

## Status Table

| Area | Owner | Status | Notes |
|------|-------|--------|-------|
| Repo admin / rename | B | DOING | Target name **Vespera**. USER must rename via GitHub settings |
| Old Bedrock material | B | DONE | ADR-001 archives it |
| Coordination files | B | DONE | This file + TASKS + INTERFACE |
| FEATURES.md | B | DONE | Full matrix |
| Multi-module Gradle | B | DOING | Skeleton on this branch |
| CI workflow | B | TODO | Next |
| Version manifest core | B | DOING | Models + parser |
| Engine contract | A | TODO | INTERFACE.md draft |
| JRE / render / drivers ADRs | A | TODO | P0 |

## Blockers
- None yet. USER rename of repo is soft (redirects work).

## Next 3 tasks
1. B: Finish Gradle skeleton + CI + unit tests for version parser (this branch)
2. A: P0 ADRs (JRE strategy, launch pipeline, renderer stack)
3. B: Microsoft auth models + Keystore token store
