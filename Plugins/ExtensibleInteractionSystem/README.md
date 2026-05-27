# Extensible Interaction System

A modular, server-authoritative interaction system for Unreal Engine 5. Drop the
plugin into a project, add two components, and you have working interactions —
then swap in custom tracers, presentation handlers, rulesets, and regulation
handlers as needed.

Built as a degree project to demonstrate how an interaction system can be small
and stable at the core while remaining open to project-specific extension. See
the [portfolio writeup](https://linujern.github.io/interactionsystem.html) for
the design rationale.

## Status

This is a portfolio piece. The core system works in single-player and
multiplayer, ships with preset implementations for the common cases, and is
documented. It hasn't been battle-tested in shipping production, but the
architecture is intended to support that.

## Architecture

Two `ActorComponent`s make up the stable core:

- **`UInteractorComponent`** — goes on the player pawn. Runs focus detection
  via a swappable tracer, handles the hold-to-interact timer, and routes
  interaction requests through server RPCs.

- **`UInteractableComponent`** — goes on any interactable actor. Manages
  replicated interaction state, broadcasts delegates for gameplay logic, and
  routes visual feedback through configurable presentation handlers.

Four extension points plug in around them:

| Extension                            | Purpose                                         | Base class                          |
| ------------------------------------ | ----------------------------------------------- | ----------------------------------- |
| **Tracer**                           | Picks the focused interactable each tick        | `UInteractionTracer`                |
| **Ruleset**                          | Behaviour parameters (hold duration, drain, etc.) | `UInteractionRuleset` (DataAsset) |
| **Presentation handler**             | Outlines, widgets, audio, haptics               | `UInteractionPresentationHandler`   |
| **Regulation handler**               | Gates focus and interaction (cooldowns, etc.)   | `UInteractionRegulationHandler`     |

Presentation handlers attach in two flavours: **local** (only the instigating
player's machine fires them) and **global** (every client fires via
NetMulticast). Regulation handlers expose `_Local` and `_Global` gating
functions for per-player vs world-wide rules.

## Installation

1. Clone or download this repository into your project's `Plugins/` folder.
2. Right-click your `.uproject` file → *Generate Visual Studio project files*.
3. Build the project from your IDE or open the editor (it will prompt to
   compile).
4. The plugin loads automatically. Configure project-wide defaults in
   *Project Settings → Interaction*.

## Minimal Usage

The simplest possible interactable:

1. Add `UInteractableComponent` to any actor (Blueprint or C++).
2. In your gameplay logic, bind to `OnFinishInteraction` to react when an
   interaction completes.

The simplest possible interactor:

1. Add `UInteractorComponent` to your player pawn.
2. Bind your input to call `StartInteracting()` on key down and
   `StopInteracting()` on key release.
3. Set a tracer in project settings or on the component (`UInteractionOverlapTracer`
   is included as a preset).

That's it. Without further configuration, interactions work but have no visual
feedback — add presentation handlers to fix that.

## Extension Points

### Custom Tracer

Subclass `UInteractionTracer` and override `FindBestInteractable`. Override in
C++ or Blueprint.

```cpp
UCLASS(EditInlineNew)
class UMyLineTracer : public UInteractionTracer
{
    GENERATED_BODY()
public:
    virtual UInteractableComponent* FindBestInteractable_Implementation(
        AActor* Owner, UInteractorComponent* Interactor) override;
};
```

### Custom Presentation Handler

Subclass `UInteractionPresentationHandler` and override the events you care
about. All events are `BlueprintNativeEvent` so Blueprint subclasses are
first-class.

Events:
- `HandleFocusGained` / `HandleFocusLost`
- `HandleInteractionStart` / `HandleInteractionFinished` / `HandleInteractionCancelled`
- `HandleProgressUpdate` (called every local tick during the hold)
- `HandleInteractionStateChanged` (fires when interactability changes mid-focus)
- `HandleInteractionDenied` (fires when a gate denies an interaction attempt)

Add the handler to either `LocalPresentationHandlers` or
`GlobalPresentationHandlers` on the `UInteractableComponent` depending on whether
all players should see the effect.

### Custom Regulation Handler

Subclass `UInteractionRegulationHandler` and override the gate functions:

```cpp
virtual bool CanInteract_Global_Implementation(
    const UInteractableComponent* Interactable,
    UInteractorComponent* Interactor,
    FInteractionDeniedContext& OutContext) override;
```

Fill `OutContext` with a `FGameplayTag` reason, a localized message, and a
pointer to your component when denying. Local presentation handlers receive the
same context via `HandleInteractionDenied` and can react accordingly.

Regulation handlers are `ActorComponent`s — they automatically support
server-replicated state. See `UCooldownRegulationHandler` for a preset
implementation that combines global and per-player cooldown logic.

### Custom Ruleset

Create a Data Asset deriving from `UInteractionRuleset`. Configure hold
duration, drain rate, denial behaviour, and a few other parameters. Assign per
interactable, or set a project default in *Project Settings*.

## Multiplayer Notes

The system is server-authoritative. Clients send their intent via Server RPCs;
the server validates and broadcasts results to all clients via NetMulticast.

- **Focus** is purely local. Each player's tracer runs only on their own
  machine. No network traffic.
- **Interaction state** (`Idle` / `Interacting` + `CurrentInteractors` array)
  is replicated.
- **Transient events** (begin, finish, cancel) travel as reliable multicasts
  so they're never missed.
- **Progress updates** travel as throttled unreliable RPCs — configurable per
  ruleset.
- **Gate evaluation** happens on both client (for immediate feedback) and
  server (for authority). The server's decision wins.

Presentation handlers split into Local and Global channels. Local handlers
fire only on the instigating client. Global handlers fire on every client via
multicast, with an `IsLocallyInstigated` filter to prevent double-firing on
the instigator's own machine.

## Preset Implementations

The plugin ships with a few preset extensions to cover the common cases:

- `UInteractionOverlapTracer` — sphere overlap with dot-product cone filtering
- `UCooldownRegulationHandler` — global and per-player cooldown logic
- Several Blueprint presentation handlers — outline, focus widget, denial
  feedback, progress display

Use them as-is, copy and modify, or write your own. The presets live under
`Source/.../PresetImplementations/` and `Content/PresetImplementations/`.

## Limitations and Future Work

The system assumes a single interaction channel per pawn — pressing E for
world objects and F for NPCs would currently require two `UInteractorComponent`s
on the same pawn. A channel tag on `UInteractableComponent` matched against a
parameter on `StartInteracting` would solve this cleanly. Left as future work.

Late joiners pick up `InteractState` from initial replication but do not
receive the `HandleInteractionStart` event. If your game design needs this,
fire it from a custom `OnRep` on the state property.

## License

MIT — see [LICENSE](../../LICENSE).

Free to use, modify, and redistribute. Attribution appreciated but not required.
