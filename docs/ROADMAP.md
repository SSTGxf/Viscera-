# Development roadmap

All milestones are **planned** until verified with source, tests, and recorded hardware results.

| Milestone | Focus | Exit criteria |
| --- | --- | --- |
| v0.1 Genesis | FPS sandbox and state schemas | Reproducible build, controllable character, 1 NPC, automated tests |
| v0.2 Pulse | Cardiovascular and respiratory abstractions | Parameter bounds, reproducible stress-response cases |
| v0.3 Cortex | Stress, fatigue, perception | Stress progression/recovery tests; accessible effects |
| v0.4 Anatomy | Regional function and mobility | Stable injury states; consistent gameplay/animation outputs |
| v0.5 Reflex | Procedural animation | Locomotion and interaction blends validated in demo |
| v0.6 Epidermis | Clothing and material response | Localized visual effects and performance budget |
| v0.7 Homeostasis | Coupled systems | Deterministic integrated simulations and regression tests |
| v0.8 Instinct | NPC behavior | Multiple agent profiles and decision tests |
| v0.9 Emergence | Optimization and vertical slice | Captured benchmarks, known limitations, playable slice |
| v1.0 | Release candidate | QA, accessibility pass, packaging and documentation |

## Evidence policy
For each performance number record GPU, CPU, driver, OS, settings, build SHA, workload, samples, and test type (offline vs physical hardware).

## Near-term priorities
- Choose Unreal, Godot, or custom renderer; preserve engine-neutral simulation interfaces.
- Set the language/build system and configure CI for the actual toolchain.
- Design the first fixed-step `CharacterState` prototype and unit tests.
