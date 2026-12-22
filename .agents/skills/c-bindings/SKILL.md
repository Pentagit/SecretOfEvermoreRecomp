---
name: c-bindings
description: Use when binding a routine to reconstructed C, changing src/soe_bindings.c, src/soe_cost.c or recomp/bindings.txt, or proving a binding (replays, mutation controls, progress-internal.md).
applyTo: "**"
---

# Skill: C bindings

Docs: `docs/game-rtl.md` §4b (how a binding stays exact: admission, cost walk, calls, I/O), `docs/progress-internal.md`
("Bound C": one row per binding and its proof), `docs/testing.md` (replays), `docs/setup.md` §4 (import and regen),
`docs/c-port.md` (the plan: every routine as C). Which routines to bind next, in which order and batch: everscript-vscode
`docs/recomp/c-strategy.md` and its census (`node tools/c-to-rom/census.mts` there).

## 1. Who owns what

- **everscript-vscode** writes the C (`reconstructed-c/<bank>/`, skill `c-style`), proves it per routine (G1,
  `tools/c-to-rom/g1.mts`), marks its blocks (`SOE_AT`), and exports the seeds and the **bindings manifest**
  (`npm run recomp` → `out/recomp/asar/recomp/bindings.json`, `tools/c-to-rom/manifest.mts`: one row per `SOE_BIND`,
  with entry, body, widths, DB gate, bound and its **blockers**).
- **This repository** chooses what runs as C (`recomp/bindings.txt`), generates the glue from the manifest
  (`tools/bindings.mts`), and proves it in the game (replays against MesenCE, mutation controls). The C is never edited
  here: `src/bound-c/` is an imported copy.

## 2. Bind a routine (the default: one line)

1. In everscript-vscode: the routine's C has `SOE_BIND(name, 0xBBAAAA, RTL|RTS)`, G1 passes, and the manifest lists no
   blocker for it (`node tools/c-to-rom/manifest.mts --summary`). Blockers and their fixes:
   - **branches and no `SOE_AT` marks / branch targets without a mark**: a mark at the entry and at every branch target
     the C takes (`node tools/c-to-rom/check-marks.mts`). The walk takes a branch exactly when its target is the next
     mark, so a mark at a target the asm did not take is as wrong as a missing one.
   - **I/O not through `soe_io_*`**, **raw `IO8/IO16`**: every `$21xx/$42xx/$43xx` access as `soe_io_read8/16`,
     `soe_io_write8/16` (the ROM build is the same volatile access).
   - **8-bit X at the entry**: not supported by the generic helper yet.
2. Here: add the name to `recomp/bindings.txt`. A routine that loops needs `bound=<master clocks>`: measure it
   (§4, `SOE_HLE_MEASURE`), take a margin, and say so in the note. `bound=999999` never fits a slice: bound but never
   admitted (safe while unmeasured).
3. `npm run recomp` there, `node tools/import.mts --from <checkout>` here (it runs `tools/bindings.mts`). A new name
   changes the `hle` block, which the seeds read: run `npm run recomp` and the import **once more**, then
   `tools/regen.sh` and `cmake --build build`. A changed row (bound, C) needs only the import and a build.
4. Prove it (§4) and add its row to progress-internal.md, "Bound C".

What the generic helper (`hle_leaf`) admits, and what the C may do: game-rtl.md §4b. In short: WRAM and ROM directly
(`ROM8/16` follow the bus: a system bank below `$2000` is the WRAM mirror), I/O through `soe_io_*`, ROM code through
`soe_call_rtl/rts` (the C must have done exactly what the asm did before each call), pushes the walk cannot know
through `SOE_PUSH`. The C must leave S balanced: the helper aborts when the walk's S disagrees with the RTL.

**Hand-written helpers** (`Hle*` in `src/soe_bindings.c`) are for loop heads (`wait_for_nmi`, `field_spare_time_loop`),
the stepped raycast, the RNG's combat-mod hook and the mod hook points. Do not add one for an ordinary routine.

## 3. Traps

- `ABS16`, `DP16`, `LONG16` are macros that evaluate their arguments more than once: store an index in a local first.
  `ROM8/16` are functions.
- A DB-relative operand (`LDA $0E94`) must be `ABS16(r, 0x0E94)`, not `RAM16(0x0E94)`: with DB `$7F` they differ. The
  manifest sets `wdb` (DB `$7E`/`$7F` only) for a DB-relative operand DB could move into `$2000-$7FFF` (`db_risky` lists
  them); `y_ptr_span` and `sdb` are the other gates (`docs/game-rtl.md`, generic bindings). A store the game makes through
  DB into an unmapped address is a dead write: the C does it through `soe_io_*` (`screen_shake_init_*`, DB `$90`).
- `TDC` is `r->a = r->d`, not 0.
- A callee that yields hands the rest of the routine to the ROM ("left to the ROM at a call" in the stats): not a
  failure, but a routine that is always left there never proves its C after the call.
- A hand-written helper whose C has `SOE_AT` marks must run it through `run_checked` (`run_c` starts no walk).
- 01 and 02 reach no ring menu, alchemy or fight: a row only other play reaches is unproven, G1 included (its states come
  from the no-input run). Record a MesenCE reference for a local replay (`compare.mts mesen=<rom> --replay ... --record
  tests/recorded/local/<name>.crc`, not committed) and `bisect --replay local/<name>`: that found four wrong rows.
- A loop that can outlast a frame (an APU poll, a DMA per row): `SOE_AT_LOOP(pc, r)` at its head and a bound per
  pass (`SOE_HLE_MEASURE=1` gives the longest pass); the registers at the head must be the asm's there, or the ROM
  resumes the loop on wrong ones. A routine that waits for the NMI is G1-UNTESTABLE (the harness raises none).
- A row declined on DB ("declined: DB") whose accesses are provably safe gets `SOE_DB_GATE(name)` in its C
  (everscript-vscode soe.h), not a glue special case.
- Never use the local 7-hour replay i03 (it does not sync). Iterate with replay 01; run 02 (ctest) before committing a batch.
- "Used" means the C ran: `run-stats.mts --stats` counts "N in C (M across a refresh stop)", both are runs. A row can be
  bound and never run: parked (`bound=999999`), declined on every entry ("declined: DB"), or never entered.
- A desync with only stack bytes below S different is timing: diff `SOE_HLE_LOG=2` (every row entry, master clock) without
  and with the row; `SNESRECOMP_CYC_WATCH=<lo>-<hi>` gives the start clock of each I/O instruction in both runs. Marks are
  proven in everscript-vscode first (`walk-check.mts`, `--explain`). Stack bytes the ROM pushes from a register the walk
  lost (loaded from memory in a C callee) need `SOE_PUSH` in the C (the raycast's `PHX; PHY`, replay 02 key 13800).
- The same gap before a `soe_call_*` crashes: when the callee yields, the ROM pulls the bytes the walk never wrote (grass,
  `$90:A71D`). Check every PHA/PHX/PHY that is open across a call.
- "8-bit index: its page cross needs the index": the walk only guesses a value loaded from memory and stops at an
  8-bit indexed read through it. The C names the load with `SOE_LOAD(pc, value)` (src/soe_cost.c takes it as known;
  the sprite assembler's tile cache, `LDY $7D51,x; SEP #$30; LDX $96A5,y`).
- A desync with G1 and walk-check clean is a price: an index the walk lost is priced at the base's region
  (`ADC $97D5,x; TAY; LDA $0000,y` with Y in ROM: WRAM-mirror speed, 8 clocks a run of `$90:9561`). `SOE_LOAD` at the
  ALU instruction names A after it. To find the call, match the native and all-interpreted `SNESRECOMP_CYC_WATCH` streams
  by PC and look where the clock offset changes for good (`clock-trace.mts` stops at the first hook, such as the RNG).
- `SOE_HLE_BOUND=<name>=<clocks>` admits a parked row for one run, no build needed.
- `SOE_HLE_MEASURE=1` runs parked rows for the first time: an abort there is usually the C's marks. It is not exact; judge
  bounds in the exact replays afterwards ("PAST ITS BOUND": measure mode may have seen only short paths).

## 4. Prove

All under everscript-vscode's governor (`npm run govern -- -- <cmd>`, `--jobs 4` at most).

| What | Command |
|---|---|
| C path ran, per binding (`in C`, `left to the ROM at a call`, `longest N clocks`, `PAST ITS BOUND`) | `node tools/compare/probes/run-stats.mts <rom> tools/compare/replays/01-no-inputs-1-loop.mmo --stats` |
| Replays against their stored MesenCE runs | `ctest --test-dir build --output-on-failure` (01 and 02, plain and widescreen) |
| Which bindings break a replay | `node tools/compare/bindings-proof.mts bisect <rom> [--replay 02-new-game-to-flowers] [--names a,b]` |
| Mutation controls (the C's WRAM writes dropped, A flipped: must be caught) | `node tools/compare/bindings-proof.mts mutate <rom> [--replay ...]` |
| A loop's bound | `SOE_HLE_MEASURE=1` with the stats run above (not exact: a probe only), then `bound=` above `longest` |
| The walk's cost per instruction | `SOE_COST_TRACE=1` |
| One line per generic C run (`enter`, `done`, `left at a call`) | `SOE_HLE_LOG=1` |
| A crash's whole stderr in a replay (the error shows only its last 3 lines) | `SOE_FULL_LOG=1 tests/replay_recorded.sh ...` |

A binding counts as proven when the replays stay in sync, its C ran on them, and its mutation is caught;
"bound, unproven" otherwise. Record either in progress-internal.md with the replay, the counts and the key.

## 5. Commit

Stage by path: `recomp/bindings.txt`, the generated `src/soe_leaves.inc`, `src/soe_leaves.cmake`, the `hle` block of
`recomp/seed-exclusions.txt`, `recomp/bank*.cfg`, `src/bound-c/`, the docs. Never `src/gen/`, ROMs, or a replay that
holds a save state (AGENTS.md rule 1).
