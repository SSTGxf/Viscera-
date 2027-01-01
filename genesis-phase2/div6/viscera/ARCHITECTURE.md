# Viscera UE 5.9 plugin architecture (Phase II)

Status, plain: **source architecture only. Not engine-compiled.** No Unreal
Engine 5.9 SDK / UBT / UHT is available on the VM or confirmed on the PC in
this run, so no UE build, Blueprint, or cooked-package claim is made. What
is compiled and tested is the portable core (`viscera_core`, `viscera_delta`)
with MSVC/g++ synthetic tests. Fictional gameplay meters only, no medical
claims, diagnosis, or treatment modeling.

## Module graph

```
Viscera.uplugin (EngineVersion 5.9.0, FileVersion 3)
├─ Viscera        Runtime, LoadingPhase Default
│  ├─ Public/viscera_core.hpp     portable state, zero UE includes
│  ├─ Public/viscera_delta.hpp    SnapshotDiff, checksum, TickAccumulator
│  ├─ Public/VisceraTypes.h       UENUM/USTRUCT reflected mirrors (WITH_UNREAL)
│  ├─ Public/VisceraComponent.h   UActorComponent, owns one CharacterState
│  ├─ Public/VisceraSubsystem.h   UGameInstanceSubsystem registry + save fan-out
│  ├─ Public/VisceraBlueprintInterface.h  Blueprint interface (Phase I)
│  └─ Private/VisceraModule.cpp   IMPLEMENT_MODULE
└─ VisceraEditor  Editor, LoadingPhase Default
   └─ detail customization / debug viewer, never in cooked builds
```

## Layering rules

1. Portable core never includes UE headers; UE headers include the core.
   Offline builds compile the core + stubs; UBT builds define WITH_UNREAL.
2. `UVisceraComponent` ticks through `TickAccumulator` (60 Hz fixed step,
   0.25 s frame clamp) so simulation is deterministic across frame rates.
3. Replication design: server owns state, sends `SnapshotDiff`
   (changed-region mask + meters); clients `apply_diff` and compare
   `state_checksum` (FNV-1a over deterministic serialization) to detect
   desync. Full `serialize()` is the save-game payload, schema v1.
4. Editor module depends on Runtime, never the reverse.

## To prove on a UE 5.9 machine (blocker list)

- Install UE 5.9, drop `viscera/` into `Plugins/`, run UBT for Win64
  Development + Shipping, fix UHT issues (generated.h order, UFUNCTION
  exposure on the interface, which Phase I deliberately left annotated).
- Blueprint smoke: spawn actor with UVisceraComponent, ApplyImpact,
  check mobility/manipulation, save/load round-trip in PIE.
- Cooked package check that VisceraEditor is absent.
Until those run, every UE-facing file here is unproven source.
