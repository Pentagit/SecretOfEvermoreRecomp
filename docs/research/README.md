# Research notes

Background for the guides in [../README.md](../README.md). Each note is dated where it states a result; none is kept
current. When a note and a guide disagree, the guide is right.

| Note | What it is |
|---|---|
| [upstream-access-timing.md](upstream-access-timing.md) | The proposal behind the framework PRs: every bus access at its own clock |
| [mesence-parity-lessons.md](mesence-parity-lessons.md) | What the MesenCE parity work taught: why each framework change was needed, method, traps |
| [replay-sync.md](replay-sync.md) | The history of replay sync against MesenCE, step by step |
| [lessons-from-mmx-and-lufia2.md](lessons-from-mmx-and-lufia2.md) | What Mega Man X Recompiled and Lufia II Recompiled do for accuracy, and what it means here |
| [great-recomp-gap-analysis.md](great-recomp-gap-analysis.md) | What a finished port needs beyond accuracy: pins, whole-game proof, releases, CI, mods |
| [snesmod-addons.md](snesmod-addons.md) | Ideas: `.snesmod` packages, addons and options |
| [enhancements.md](enhancements.md) | Ideas: translations, overlays (widescreen moved to [../widescreen/](../widescreen/README.md)) |
| [experimental-renderer.md](experimental-renderer.md) | Ideas: lighting, HD Mode 7, interpolation, CRT simulation |
| [weather-and-environment.md](weather-and-environment.md) | Weather and environmental effects across all 127 maps: *WoW Forever* pillars, `kOpenSky` audit, biomes, architecture |
| [c-port-design.md](c-port-design.md) | Design behind the C port: Lufia II's way, C against memory, calls and interrupts, traps |
| [bound-c-on-main.md](bound-c-on-main.md) | Native share on plain main: why bound routines ran interpreted, the frame fix, the ceiling |
| [evs-script-debugging.md](evs-script-debugging.md) | Idea: debugging everscript `.evs` scripts in the native build |
