---
name: c-bindings
description: Run a routine as reconstructed C and prove it. Use when changing recomp/bindings.txt, src/soe_bindings.c or src/soe_cost.c, importing C from everscript-vscode, or when a bound row aborts, is declined or breaks a replay.
---

# Skill: C bindings

Why a binding is exact (admission, cost walk, calls, I/O): `docs/game-rtl.md` §4b. What is bound and proven:
`docs/progress-internal.md`, heading "Bound C". Everything recorded is bound; what is left to
do: `docs/native-and-c.md` §5, for the C itself `<everscript>/docs/recomp/c-strategy.md`. An abort, a declined row or a desync: [TRAPS.md](TRAPS.md), before you investigate.

## 1. Who owns what

- **Most C is generated** (since 2026-12-24): `<everscript>/tools/c-to-rom/draft.mts`, exact and unpolished (`<everscript>/docs/reverse-engineering/c-to-rom.md`
  §10a). A wrong draft is fixed in the generator, never in the file.
- **everscript-vscode** writes the C (`<everscript>/reconstructed-c/<bank>/`, `<everscript>` skill `c-style`), proves it per routine (G1,
  `<everscript>/tools/c-to-rom/g1.mts`), marks its blocks (`SOE_AT`), and exports the seeds and the **bindings manifest**
  (`npm run recomp` → `out/recomp/asar/recomp/bindings.json`, `<everscript>/tools/c-to-rom/manifest.mts`: one row per `SOE_BIND`,
  with entry, body, widths, DB gate, bound and its **blockers**).
- **This repository** chooses what runs as C (`recomp/bindings.txt`), generates the glue from the manifest
  (`tools/bindings.mts`), and proves it in the game (replays against MesenCE, mutation controls). The C is never edited
  here: `src/bound-c/` is an imported copy.

## 2. Bind a routine (the default: one line)

1. In everscript-vscode: the routine's C has `SOE_BIND(name, 0xBBAAAA, RTL|RTS)`, G1 passes, and the manifest lists no
   blocker for it (`node <everscript>/tools/c-to-rom/manifest.mts --summary`). Blockers and their fixes:
   - **branches and no `SOE_AT` marks / branch targets without a mark**: a mark at the entry and at every branch target
     the C takes (`node <everscript>/tools/c-to-rom/check-marks.mts`). The walk takes a branch exactly when its target is the next
     mark, so a mark at a target the asm did not take is as wrong as a missing one.
   - **I/O not through `soe_io_*`**, **raw `IO8/IO16`**: every `$21xx/$42xx/$43xx` access as `soe_io_read8/16`,
     `soe_io_write8/16` (the ROM build is the same volatile access).
   - **8-bit X at the entry**: not supported by the generic helper yet.
2. Here: add the name to `recomp/bindings.txt` (with `hook` when a mod's helper in `src/soe_bindings.c` has the entry: it hands on to
   `HleLeaf_<name>`). A routine that loops needs `bound=<master clocks>`: measure it
   (§3, `SOE_HLE_MEASURE`), take a margin, and say so in the note. `bound=999999` never fits a slice: bound but never
   admitted (safe while unmeasured).
3. `npm run recomp` there, `node tools/import.mts --from <everscript>` here (it runs `tools/bindings.mts`). A new name
   changes the `hle` block, which the seeds read: run `npm run recomp` and the import **once more**, then
   `tools/regen.sh` and `cmake --build build`. A changed row (bound, C) needs only the import and a build.
   To try a new row first: `node tools/import.mts --from <everscript> --c-only` (C and bindings, seeds untouched) and the small
   pack (`docs/small-pack.md`), which reads no seeds. The full import and a regen follow before the merge.
4. Prove it (§3) and add its row to progress-internal.md, "Bound C".

What the generic helper (`hle_leaf`) admits, and what the C may do: game-rtl.md §4b. In short: WRAM and ROM directly
(`ROM8/16` follow the bus: a system bank below `$2000` is the WRAM mirror), I/O through `soe_io_*`, ROM code through
`soe_call_rtl/rts` (the C must have done exactly what the asm did before each call), pushes the walk cannot know
through `SOE_PUSH`. The C must leave S balanced: the helper aborts when the walk's S disagrees with the RTL.

**Hand-written helpers** (`Hle*` in `src/soe_bindings.c`) are for loop heads (`wait_for_nmi`, `field_spare_time_loop`),
the stepped raycast, the RNG's combat-mod hook and the mod hook points. Do not add one for an ordinary routine.

## 3. Prove

**First `bind-check`, then the replays.** `node tools/compare/probes/bind-check.mts <rom> <names>` runs each row's C and the ROM's code from the same
entry states inside the recomp (small pack, no regen): registers, all of WRAM, VRAM, CGRAM, OAM and the master clock, also when the C stops at a loop
head, also with random registers, memory and DB. It takes seconds a row and covers what no replay reaches. It cannot see what is around the C (refresh, HDMA,
interrupts, the slice's end), nor a routine that never returns (main loop, menus that wait): those are the replays'. Read its `declined` line: a C that
was not let in was not checked.

Governed (AGENTS.md). Iterate with replay 01, run `ctest` before the batch's commit. 01 and 02 reach no ring menu, alchemy or fight, and
G1's states come from the no-input run, so a row only other play reaches is unproven: record a MesenCE reference for a local replay
(skill `replay-testing`) and `bisect --replay local/<name>`. That found four wrong rows.

| What | Command |
|---|---|
| C path ran, per binding (`in C`, `left to the ROM at a call`, `longest N clocks`, `PAST ITS BOUND`) | `node tools/compare/probes/run-stats.mts <rom> tools/compare/replays/01-no-inputs-1-loop.mmo --stats` |
| Replays against their stored MesenCE runs | `ctest --test-dir build --output-on-failure` (01 and 02, plain and widescreen) |
| Which bindings break a replay | `node tools/compare/bindings-proof.mts bisect <rom> [--replay 02-new-game-to-flowers] [--names a,b]` |
| Each row's C against the ROM's code from recorded and random entry states | `node tools/compare/probes/bind-check.mts <rom> [name ...] [--max N] [--fuzz N]` |
| Mutation controls (the C's WRAM writes dropped, A flipped: must be caught) | `node tools/compare/bindings-proof.mts mutate <rom> [--replay ...]` |
| Where one row parts the run, without MesenCE: the first NMI, its clock and the bytes | `node tools/compare/probes/bindings-part.mts <rom> <replay.mmo> none <name> [--to <nmi>]` |
| A build other than `build/` (the small pack needs no regen: minutes, not 20) | `--exe out/build-small/SecretOfEvermoreSNESRecomp` for `bindings-proof`, `run-stats`, `bindings-part` |
| Real entry states for G1 and bind-check from a replay in sync (menus, fights: the no-input run has none; `--from <frame>`: the state in which a replay parts) | `node tools/compare/probes/capture-states.mts <rom> <replay.mmo> --entries <file> --out <everscript>/out/c-to-rom/states` |
| A loop's bound | `SOE_HLE_MEASURE=1` with the stats run above (not exact: a probe only), then `bound=` above `longest` |
| The walk's cost per instruction | `SOE_COST_TRACE=1` |
| One line per generic C run (`enter`, `done`, `left at a call`) | `SOE_HLE_LOG=1` |
| A crash's whole stderr in a replay (the error shows only its last 3 lines) | `SOE_FULL_LOG=1 tests/replay_recorded.sh ...` |

A binding counts as proven when the replays stay in sync, its C ran on them, and its mutation is caught;
"bound, unproven" otherwise. Record either in progress-internal.md with the replay, the counts and the key.

## 4. Commit

Stage by path: `recomp/bindings.txt`, the generated `src/soe_leaves.inc`, `src/soe_leaves.cmake`, the `hle` block of
`recomp/seed-exclusions.txt`, `recomp/bank*.cfg`, `src/bound-c/`, the docs. Never `src/gen/`, ROMs, or a replay that
holds a save state (AGENTS.md rule 1).

`c-binding` is a helper branch with its own worktree (`c-binding/`, git-excluded) for binding work beside `develop`. Merge `develop`
into it, run the tests, merge it back, then `git merge --ff-only develop` there: nothing lives on it.
