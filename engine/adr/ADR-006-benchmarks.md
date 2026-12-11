# ADR-006: Benchmark plan
Status: Accepted measurement design; no performance claims authorized.

Measure cold/warm JVM startup, time to menu/world, frame-time p50/p95/p99, FPS distribution, RSS/PSS, Java/native heap, thermal state, crash/ANR and renderer/driver selection. Profiles include device class, Android API, GPU/driver, JRE, game version, renderer, resolution and mod set. Run at least five repetitions after cool-down; publish median/spread with raw logs and harness version. Compare against baseline launchers under equivalent user-owned game/runtime/settings. Spikes: Android JRE JNI startup; renderer workload on Adreno/Mali/PowerVR; proof of Turnip activation; lifecycle/thermal stress. No superiority claims without reproducible results.
