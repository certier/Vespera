# FEATURES.md — Feature Matrix

Every row: ID | Priority | Owner | Status | Evidence

Priority: Must / Should / Could
Status: TODO / DOING / REVIEW / DONE / BLOCKED

## Accounts
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| ACC-01 | Microsoft → Xbox Live → XSTS → Minecraft login | Must | B | TODO | |
| ACC-02 | Multi-account | Must | B | TODO | |
| ACC-03 | Token refresh | Must | B | TODO | |
| ACC-04 | Ownership check | Must | B | TODO | |
| ACC-05 | Skin/profile display | Should | B | TODO | |
| ACC-06 | Tokens only in Android Keystore | Must | B | TODO | |

## Downloads
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| DL-01 | Official Mojang version manifest | Must | B | DOING | |
| DL-02 | All versions (release/snapshot/old) | Must | B | TODO | |
| DL-03 | Libraries with OS/arch rules | Must | B | DOING | |
| DL-04 | Assets + client jar + log configs | Must | B | TODO | |
| DL-05 | Parallel download manager + resume + SHA1 + retry | Must | B | TODO | |
| DL-06 | Mirror/proxy settings | Should | B | TODO | |
| DL-07 | Import existing installs | Should | B | TODO | |

## Instances
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| INST-01 | Unlimited isolated instances | Must | B | TODO | |
| INST-02 | Clone / export / import | Should | B | TODO | |
| INST-03 | Per-instance icon/name/JVM/renderer/driver | Must | B | TODO | |

## Java Runtimes
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| JRE-01 | Multiple JREs (8/17/21/newest) | Must | A+B | TODO | |
| JRE-02 | Auto-select from version JSON javaVersion | Must | B | TODO | |
| JRE-03 | Install/update/verify + user import | Must | A+B | TODO | |
| JRE-04 | Pinned hashes + licenses | Must | A | TODO | |

## Rendering
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| REN-01 | Multiple renderers (GL4ES-class, ANGLE, Zink, MobileGlues-class) | Must | A | TODO | |
| REN-02 | Auto best-renderer + compatibility DB | Should | A+B | TODO | |
| REN-03 | Fallback chain | Must | A | TODO | |

## GPU Drivers
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| DRV-01 | libadrenotools Turnip/Mesa for Adreno | Must | A | TODO | |
| DRV-02 | Mali / PowerVR best paths | Should | A | TODO | |

## Mod Loaders
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| MOD-01 | Fabric / Quilt / Forge / NeoForge installers | Must | B | TODO | |
| MOD-02 | Manual jar import (OptiFine etc.) | Must | B | TODO | |

## Mod/Pack Platforms
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| PLAT-01 | Modrinth public API | Must | B | TODO | |
| PLAT-02 | CurseForge official API | Should | B | TODO | |
| PLAT-03 | .mrpack + CurseForge zip import/export | Must | B | TODO | |
| PLAT-04 | Dependency resolution | Must | B | TODO | |

## Content
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| CNT-01 | Resource/shader/datapacks + worlds import/export/backup | Must | B | TODO | |
| CNT-02 | Screenshots + servers list + options editor | Should | B | TODO | |

## Controls
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| CTL-01 | Touch layout editor (drag/resize/profiles) | Must | B | TODO | |
| CTL-02 | Gamepad + keyboard + mouse + pointer capture | Must | B | TODO | |
| CTL-03 | Gyro / virtual mouse / key remap / haptics | Should | B | TODO | |

## Performance
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| PERF-01 | JVM args presets + allocator + RAM slider | Must | B | TODO | |
| PERF-02 | FPS/CPU/GPU/RAM overlay + thermal | Should | A+B | TODO | |
| PERF-03 | Benchmark mode | Should | A | TODO | |

## Diagnostics
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| DIAG-01 | Live log viewer + crash capture | Must | B | TODO | |
| DIAG-02 | Automatic crash analyzer + fix suggestions | Should | B | TODO | |
| DIAG-03 | One-tap share report + "why won't it launch" | Should | B | TODO | |

## App
| ID | Feature | Priority | Owner | Status | Evidence |
|----|---------|----------|-------|--------|----------|
| APP-01 | Update checker (GitHub Releases) | Must | B | TODO | |
| APP-02 | Material 3 + light/dark/AMOLED | Must | B | TODO | |
| APP-03 | All languages incl. Arabic RTL | Must | B | TODO | |
| APP-04 | Accessibility + onboarding + storage manager | Must | B | TODO | |
| APP-05 | Background download service + notifications | Must | B | TODO | |

Out of scope forever: offline/cracked accounts, auth bypass, piracy, bundled Mojang files.
