# VISCERA
**An experimental first-person shooter and character physiology simulation project.**

> **Status:** Pre-alpha / architecture stage. No playable build or validated physiology simulation is claimed yet.

VISCERA explores FPS gameplay driven by interconnected character systems: acute stress, perception, locomotion, injury, animation, clothing damage, and persistent character state. Biological models will be deliberately simplified, configurable, and tested; they are gameplay abstractions, not medical tools.

## Project goals
- Build a minimal FPS prototype with movement, camera, interactions, and target practice.
- Model per-character stress, fatigue, perceived safety, and recovery with deterministic tests.
- Introduce regional functional impairment and animation-state outputs.
- Support NPC behavior responding to stressors and previous events.
- Build layered clothing/material damage as a separate visual system.
- Make sensory effects adjustable or disableable for accessibility.
- Profile CPU/GPU cost and use simulation level-of-detail for crowds.

## Architecture (planned)
```text
src/
  core/                # timing, events, serialization
  simulation/
    physiology/        # cardiovascular, respiratory, metabolic models
    psychology/        # stress, perception, long-term state
    injury/            # regional functional states
  gameplay/            # FPS mechanics, interactions
  animation/           # procedural pose and ragdoll interfaces
  rendering/           # rendering adapters and visual effects
  ai/                  # NPC decisions
tests/                 # deterministic unit and integration tests
benchmarks/            # reproducible profiling
docs/                  # architecture, design, roadmap, research notes
assets/                # licensed source assets tracked via Git LFS
.github/workflows/     # CI
```
Directories are created as implementation lands; this layout is a target, not proof of existing components.

## First milestone: Genesis (v0.1)
1. Select an engine and establish reproducible Windows builds.
2. Create a controllable FPS test map and a single NPC test subject.
3. Define serializable character-state interfaces.
4. Implement and test the stress state transition prototype.
5. Add performance and accessibility baselines.

See [the roadmap](docs/ROADMAP.md), [architecture](docs/ARCHITECTURE.md), and [contributing guidelines](CONTRIBUTING.md).

## Research integrity
Document assumptions and sources; distinguish medically grounded relationships from artistic abstraction. Avoid claims of clinical accuracy without validation. AI models such as Sinclair/Yamanaka and GPU runtimes such as BioCompute-RDNA are **potential future integrations**, not currently connected dependencies.

## Content
Intended for mature audiences. Visual intensity and sensory effects should be configurable. No graphic imagery is included in this initial source skeleton.

## License
No open-source license has been selected yet. Public visibility does **not** grant reuse permission; see [LICENSE-STATUS.md](LICENSE-STATUS.md).
