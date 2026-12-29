# Architecture — preliminary

## Guiding principles
1. Simulation logic is independent from presentation/rendering.
2. Fixed-timestep deterministic simulation for tests and replays.
3. Explicit units, bounded parameters, and versioned save data.
4. Separate state, update functions, and visual/animation adapters.
5. Performance budgets and adaptive level-of-detail for multiple NPCs.
6. Clear distinction between approximated biology and verified models.

## Proposed per-character state
- Psychology: acute stress, fatigue, perceived safety, recovery profile.
- Physiology: heart rate, respiration rate, exertion, energy and relevant feedback variables.
- Function: movement and fine motor control by region, posture, interaction ability.
- Presentation: camera and audio effects, expression, animation parameters.
- Persistence: stable traits and history between missions.

## Interface sketch (not implemented)
```text
CharacterState step(CharacterState old, Environment env, Event[] events, float dt)
AnimationParameters pose(CharacterState state)
PerceptionEffects effects(CharacterState state, AccessibilitySettings settings)
```

## Update pipeline
Inputs/events → fixed-step state integration → bounded state → AI and movement → animation/audio/VFX → save snapshots.

## Biological modelling
Avoid unjustified one-to-one claims between stress, trauma, or PTSD and specific eye damage. Parameters should be reviewed against reputable sources when models are implemented; use gameplay-oriented approximations where evidence is weak.

## Future integration
BioLLM/Yamanaka and BioCompute-RDNA might provide research, offline model assistance, or compute acceleration after a playable, CPU-baseline prototype exists. These integrations are not yet implemented.
