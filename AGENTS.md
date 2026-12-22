# Secret of Evermore Recomp — Agent Rules

These rules apply to every AI agent working in this repository.

## Standing rules

1. **Legal first.** No ROM or ROM bytes, no generated C (`src/gen/`), no dumps, screenshots or extracted assets in git.
   A committed replay holds input and settings only (`compare_units` checks it). Everyone regenerates from their own ROM.
2. **Never edit the framework by hand.** `snesrecomp/` and `recomp-ui/` are pinned public submodules (`framework_pins.txt`).
   `framework/snesrecomp.patch` is empty and stays empty (owner, 2026-12-22): take upstream's main as it is, make up what it
   lacks in our glue, and write each bug as a future ticket in [docs/snesrecomp-bugs/](docs/snesrecomp-bugs/README.md), its state in
   `progress.md` there. Older pull requests: [docs/pr/README.md](docs/pr/README.md). The hardware timing rules are the framework's (PR 6); our glue adds the compare and host features through its hooks.
3. **This repository stands alone.** Build and test read nothing outside it and its submodules. Seeds, the
   data-region block in `recomp/bank00.cfg` and `src/bound-c/` come from everscript-vscode only through
   `tools/import.mts --from <checkout>`: change them there (or through `recomp/seed-exclusions.txt`), never by hand. Which
   routines run as C is `recomp/bindings.txt`; `tools/bindings.mts` generates the rest (skill `c-bindings`).
4. **MesenCE 2.2.1 is the reference.** "Correct" means identical to MesenCE at every NMI from power-on, every byte, nothing
   copied in or masked ([docs/testing.md](docs/testing.md)). snes9x is a probe and never decides; ares settles disputes by
   hand ([docs/reference-emulators.md](docs/reference-emulators.md)).
5. **Replay 01 is mandatory.** Every change passes `ctest` (both replays against the stored MesenCE runs) and, before a
   commit that changes timing, replay 01 against MesenCE itself. A change that alters what both do records the
   references again (testing.md).
6. **Write down what you learn.** A bug gets its root cause, fix and lesson in `docs/bugs-and-todos.md`, a difference from
   MesenCE a file in `docs/imperfections/`, in the same commit. Game facts (addresses, routines, RAM) belong in
   everscript-vscode's knowledge entries.
7. **A picture is not a running game.** Verify headless ([docs/headless-exploration.md](docs/headless-exploration.md)):
   the room id, `$7E0B19` advancing, a picture that matches the game.
8. **Commit and push every change.** Work on `develop`; when a task is done and tested, commit it and push `develop`, without being
   asked (owner, 2026-12-22): GitHub builds the four packs, look at the run. Never push `main` outside a release: gitflow, `develop` →
   `release/X.Y.Z` → `main`, and a push to `main` publishes. Only when the owner says so, with skill `release`
   ([docs/releasing.md](docs/releasing.md)). A change a player notices gets a line in `CHANGELOG.md`. Several agents may share this checkout:
   stage only your own files by path, never `git add -A` or `git commit -a`.
   `c-binding` is the helper branch for binding work done in parallel to `develop` (its worktree is
   `c-binding/`, git-excluded): merge `develop` into it, run the tests, merge it back, then
   `git merge --ff-only develop` so it is empty (equal to `develop`) again. Nothing lives on it.

## Where things are

| Where | What |
|---|---|
| `src/game_rtl.c` | our glue: config hook, save states, the compare harness (`SOE_COMPARE_*`) |
| `src/soe_frame_driver.c` | runs snesrecomp's beam frame driver with its MesenCE rules (PR 6, `docs/pr/06-frame-driver.md`) and our hooks: the compare, free time, the deadlines for C bindings |
| `src/soe_mesen_rules.c` | MesenCE rules main lacks: the sound CPU's clock rate, display off mid-line (docs/snesrecomp-bugs) |
| `src/soe_ppu_fixes.c` | PPU and register behaviour snesrecomp lacks, applied through its hooks, for DMA (open bus, writes during rendering) |
| `src/soe_bindings.c`, `src/bound-c/`, `recomp/bindings.txt` | routines run as reconstructed C: hand-written helpers and the generic rows generated from `bindings.txt` and everscript-vscode's manifest (`src/soe_leaves.*`, the `hle` block; rules in `docs/game-rtl.md` §4b) |
| `src/soe_mesen_state.c` | a MesenCE save state as a run's start (`SOE_COMPARE_MESEN_STATE`) |
| `recomp/` | `generate.toml` (how the C is generated, for us and for players), seeds (`bank*.cfg`), `seed-exclusions.txt`, `symbols.toml` |
| `mods/` | `preloaded/packages/` (the mods the build ships), `mesen/` (their MesenCE Lua twins); docs/mods/README.md |
| `tests/` | ctest scripts and `recorded/` (stored MesenCE runs, CRCs only) |
| `tools/` | `regen.sh` (ROM to C), `compare/` (MesenCE against the recomp, replays, probes), `mods/` (pack, parity input), `import.mts`, `bindings.mts`, `compare/bindings-proof.mts` (bisect a set of bindings, mutation controls), `bisect.js`, `renderer/` (prototype: a room in 3D as pictures, docs/renderer) |
| `.github/workflows/`, `tools/ci/`, `CHANGELOG.md`, `THIRD_PARTY_NOTICES.md` | the builds and releases (docs/releasing.md) |
| `docs/` | [docs/README.md](docs/README.md): guides, the PR tracker, research notes |

## Skills

`.agents/skills/<name>/SKILL.md` (Claude Code reads them through `.claude/skills`):
`recomp` (build, test, ownership, seeds), `recomp-debugging` (reproduce, compare, classify, fix),
`c-bindings` (import, glue adaptation, cost marks, mutation control and replay-01 parity),
`mods` (a mod's package and plugin, its MesenCE Lua twin, the parity check, docs/mods),
`reference-emulators` (MesenCE decides, ares by hand, snes9x only probes),
`replay-testing` (test budget: memories and interval, MesenCE hashes kept as truth, bracketing a fault),
`release` (branch, newest snesrecomp, every test, publish, merge back).

Personas (`.agents/agents/`, `.claude/agents` for Claude Code): `c-bindings`, `release-manager` (judges a release: gitflow,
tests, versions, dependencies, licenses, credits, README, dead files; go or no-go).
