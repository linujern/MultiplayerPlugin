# Extensible Interaction System — Showcase

The development project for the [Extensible Interaction System](Plugins/ExtensibleInteractionSystem)
plugin. A small Unreal Engine 5 project demonstrating the plugin in use, with
a "museum" level showcasing its core capabilities.

The plugin itself is the main attraction — see its
[README](Plugins/ExtensibleInteractionSystem/README.md) for installation,
usage, and architecture documentation, or the
[portfolio writeup](https://linujern.github.io/interactionsystem.html) for
the design rationale.

## What's in here

- **`Plugins/ExtensibleInteractionSystem/`** — the plugin itself. This is the
  main deliverable. Self-contained and ready to drop into another project.
- **`Content/Showcase/`** — the museum level and its supporting assets,
  demonstrating various plugin features (cooldowns, hot-swappable handlers,
  multiplayer behaviour).
- **`Source/`** — minimal project-level C++. The plugin does the heavy lifting.

## Running the project

1. Clone the repository.
2. Right-click `MultiplayerPlugin.uproject` → *Generate Visual Studio project files*.
3. Open `MultiplayerPlugin.sln` and build, or open the `.uproject` directly
   (the editor will prompt to compile).
4. Open `L_InteractionMuseum` from `Content/Showcase/`.
5. Press Play.

For multiplayer testing, set the Number of Players to 2 in *Play* dropdown
options and use *Net Mode: Play As Listen Server*.

## Project context

This plugin project was developed solo in UE5.7 by me and for me. It is currently in the testing stages. 
My plan was to create a system I can use for any and all future game projects 
where I want interactions, regardless of how those interactions look. 
The goal was a non-trivial multiplayer system that demonstrates architectural thinking,
extensibility, and replication design — not *just* a "press E to open door" feature.

## License

MIT — see [LICENSE](LICENSE).
