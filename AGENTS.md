# Secret of Evermore Recomp — Agent Rules

A native build of Secret of Evermore, generated from the player's own ROM, that plays clock for clock like MesenCE.
`<everscript>` in these files is a checkout of everscript-vscode, normally `../everscript-vscode`.

## Standing rules

1. **Legal first.** Git holds our code, our words, and replays of input and settings only. ROM bytes, generated C (`src/gen/`),
   dumps, screenshots, extracted assets, private addresses and local paths stay out; everyone regenerates from their own ROM.
2. **The framework stays upstream's.** `snesrecomp/` and `recomp-ui/` are pinned public submodules (`framework_pins.txt`), taken as
   they are; `framework/snesrecomp.patch` stays empty (owner, 2026-12-22). What main lacks is made up in our glue, with a ticket in
   [docs/snesrecomp-bugs/](docs/snesrecomp-bugs/README.md). Moving the pin: [docs/framework.md](docs/framework.md).
3. **This repository stands alone.** Build and test read only it and its submodules. Seeds (`recomp/bank8x..9x.cfg`, the data-region
   block of `recomp/bank00.cfg`) and `src/bound-c/` are imported copies: change them in `<everscript>`, then `tools/import.mts`.
   `src/soe_leaves.*` and the `hle` block of `recomp/seed-exclusions.txt` are generated from `recomp/bindings.txt`.
4. **MesenCE 2.2.1 is the reference.** "Correct" means every byte identical to MesenCE at every NMI from power-on, nothing copied in
   or masked. snes9x only shows where to look; ares, by hand, settles a doubt about MesenCE
   ([docs/reference-emulators.md](docs/reference-emulators.md)). Name the emulator behind every result.
5. **Replay 01 is mandatory.** A code change passes `ctest`; a timing change also passes replay 01 against MesenCE itself. Other
   replays inform and never block a commit. A change to docs or AI files needs only `node tests/ai-context.test.mts`.
6. **Write down what you learn,** in the same commit: a bug's cause, fix and lesson in `docs/bugs-and-todos.md`, a difference from
   MesenCE in `docs/imperfections/`, a game fact (address, routine, RAM) in `<everscript>`'s knowledge entries. An AI file you
   found wrong is corrected there and then.
7. **A picture is not a running game.** Verify headless: the room id `$7E0ADB`, `$7E0B19` advancing, a picture that matches the game.
8. **Commit and push every finished change** to `develop`, unasked (owner, 2026-12-22), then look at the GitHub run. Several agents
   share this checkout: stage your own files by path. A change a player notices gets a line in `CHANGELOG.md`. `main` moves only in a
   release, on the owner's word: a push there publishes.

**Governed:** run anything longer than a minute as `node <everscript>/tools/heat/govern.mts -- <cmd>`, `--jobs 4` at most; it keeps
the owner's fanless Mac cool. Without that checkout, run the command as it is.

## Which skill

Skills are `.agents/skills/<name>/SKILL.md`, personas `.agents/agents/<name>.md` (`.claude/` links to both).

| Task | Read |
|---|---|
| build, regenerate, import seeds, run headless | `recomp` |
| choose a test, compare with MesenCE, find the first differing frame | `replay-testing` |
| the game misbehaves, or a comparison parted | `recomp-debugging` |
| run a routine as reconstructed C | `c-bindings` (also a persona, for a batch) |
| a mod or its MesenCE twin | `mods` |
| the 3D maps mod: geometry, light, water, speed | `maps3d` |
| describe a room for it | `rooms-3d`, with the personas `map-separator`, `map-3d-judge`, `map-modeller`; background in [docs/3d/](docs/3d/README.md) |
| find what looks wrong in 3D rooms | persona `map-3d-tester`; its list: [docs/3d/bugs.md](docs/3d/bugs.md) |
| a version | `release`; the persona `release-manager` judges it |

## Where things are

| Where | What |
|---|---|
| `src/game_rtl.c`, `src/main.c` | our glue: config hook, save states, the compare harness (`SOE_COMPARE_*`) |
| `src/soe_frame_driver.c` | drives snesrecomp's beam frame driver: compare, free time, deadlines for bound C |
| `src/soe_mesen_rules.c`, `src/soe_ppu_fixes.c` | what main lacks: sound clock, display off mid-line; PPU, open bus and DMA |
| `src/soe_bindings.c`, `src/soe_cost.c` | routines run as C, and the walk that charges them the ROM's clocks |
| `src/no_generated_code.c` | the small pack's game: our C entered from the interpreter ([docs/small-pack.md](docs/small-pack.md)) |
| `src/soe_mesen_state.c` | a MesenCE save state as a run's start |
| other `src/soe_*.c` | one mod each; `src/soe_ws_*.c` and `src/soe_widescreen.c` are widescreen |
| `recomp/` | seeds, `generate.toml` (all generation switches), `bindings.txt`, `seed-exclusions.txt`, `symbols.toml` |
| `mods/` | `preloaded/packages/` (shipped mods), `mesen/` (their Lua twins) |
| `tools/compare/` | MesenCE against the recomp, replays, `probes/` (its README lists every option) |
| `tests/` | ctest scripts; `recorded/` holds MesenCE's hashes |
| `docs/` | [docs/README.md](docs/README.md) maps it; open work in [docs/roadmap.md](docs/roadmap.md) and `docs/todo/` |

`docs/bugs-and-todos.md` and `docs/progress-internal.md` are about 40-65 KB each: grep first, read the hit.
What native, generated and bound C mean, and which goals are not worth it: `docs/native-and-c.md`.
