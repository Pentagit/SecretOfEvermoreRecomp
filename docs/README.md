# Documentation

Start with the repository [README](../README.md). Each guide below is an instruction for one job; the research notes at the
end are background, dated and not kept current.

## Using the recomp

| Guide | For |
|---|---|
| [setup.md](setup.md) | Toolchain, build, new seeds from everscript-vscode, troubleshooting |
| [testing.md](testing.md) | The tests, the replays, reproducing every result against MesenCE |
| [progress.md](progress.md) | How far each replay matches MesenCE, per memory region; how much runs compiled and as C |

## Working on the recomp

| Guide | For |
|---|---|
| [game-rtl.md](game-rtl.md) | Our glue: the frame driver, the config hook, names in the generated C, routines bound to C |
| [c-port.md](c-port.md) | The plan for porting the whole game to reconstructed C: levels, architecture, phases, proof, metrics |
| [todo/readable-c.md](todo/readable-c.md) | The work list for that plan: readable C as the recomp's base, by phase |
| [pr/upstream-main-79a2afb4.md](pr/upstream-main-79a2afb4.md) | Moving to snesrecomp main 79a2afb4: done 2026-12-22; what broke the sync and the fixes, as history |
| [snesrecomp-bugs/progress.md](snesrecomp-bugs/progress.md) | What upstream snesrecomp does wrong or lacks for this game: one future ticket per file, what our glue does until then, and each one's state |
| [todo/release-0.1.1.md](todo/release-0.1.1.md) | What the inspection of 0.1.0 found, to settle for 0.1.1 |
| [small-pack.md](small-pack.md) | The pack that plays at once: the interpreter and our C without generated code, how it works, build and test |
| [todo/5gb.md](todo/5gb.md) | What the small pack still lacks |
| [todo/compare-cache.md](todo/compare-cache.md) | A MesenCE hash cache, compares every N seconds, frame-by-frame brackets and save states: least CPU per test |
| [framework.md](framework.md) | The snesrecomp submodule, taken as it is: how to move to a new upstream state |
| [pr/README.md](pr/README.md) | Each framework change as an upstream pull request: tracker, texts, what each needs, how to reproduce it |
| [debugging.md](debugging.md) | Narrowing a bug: execution modes, dumps, scripts, seed bisection |
| [headless-exploration.md](headless-exploration.md) | Driving the game from a script: into a save, moving, fighting, finding the frame of a glitch |
| [reference-emulators.md](reference-emulators.md) | Which emulator decides what: MesenCE the reference, ares by hand, snes9x only a probe |
| [imperfections/README.md](imperfections/README.md) | Every known way the recomp differed from MesenCE, how it was measured and fixed |
| [bugs-and-todos.md](bugs-and-todos.md) | Open and solved bugs, each with its root cause and lesson |
| [roadmap.md](roadmap.md) | The open work, in working order |
| [widescreen/README.md](widescreen/README.md) | Widescreen research: what the game does past 256 px, the settings, enemy modes, the order of work |
| [renderer/README.md](renderer/README.md) | Rooms in 3D: how a 2D room becomes a model, the prototype, what is open; in the game it is the mod [3D maps](mods/maps3d.md). [Any room](renderer/world.md), [light](renderer/light.md), [terraces](renderer/terraces.md), [gourds and flowers](renderer/props.md), [smoke](renderer/smoke.md), [weather and air](renderer/weather.md) |
| [3d/README.md](3d/README.md) | Every room described once, by agents: things, structure and heights, judged from the side. **[Progress of all 3D work](3d/progress.md)**, the owner's rules, lessons, analysis, format, pipeline |
| [mods/README.md](mods/README.md) | Every mod (practice hotkeys, widescreen): what it does, its MesenCE counterpart, whether both do the same |
| [releasing.md](releasing.md) | Branches, version, the steps of a release, what a pack holds and what checks it |
| [cdl-and-seeds.md](cdl-and-seeds.md) | How good the recording behind the seeds is, and why only the seeds are committed |
| [progress-internal.md](progress-internal.md) | The local replays (save states, battery RAM: not in git) and the measurements behind progress.md: native share, speed, banks, bound C |

## Pipeline

```text
 everscript-vscode (npm run recomp)              this repository
 ┌──────────────────────────────────────┐        ┌──────────────────────────────────────┐
 │ ROM + recorded CDL + names           │ import │ recomp/bank*.cfg      seeds           │
 │ -> seeds (roots, widths, dispatch,   │ ─────▶ │ src/bound-c/          reconstructed C │
 │    data regions), reconstructed C    │        │ tools/regen.sh        ROM -> src/gen/ │
 │                                      │ ◀───── │ recomp/seed-exclusions.txt            │
 └──────────────────────────────────────┘        │ CMake                 -> build/       │
                                                 └──────────────────────────────────────┘
```

Only the import (`tools/import.mts --from <checkout>`) reads another checkout; build and test never do.

## Research notes

[research/README.md](research/README.md): the upstream timing proposal, the parity work's history and lessons, comparisons
with other ports, and ideas for mods, widescreen and rendering.
