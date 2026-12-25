# C bindings: symptoms and traps

Reached from [SKILL.md](SKILL.md). Three groups: the C aborts or is written wrongly, a row does not run as C, a replay parts.

## Writing the C, and aborts

- `ABS16`, `DP16`, `LONG16` are macros that evaluate their arguments more than once: store an index in a local first.
  `ROM8/16` are functions.
- A DB-relative operand (`LDA $0E94`) must be `ABS16(r, 0x0E94)`, not `RAM16(0x0E94)`: with DB `$7F` they differ. The
  manifest sets `wdb` (DB `$7E`/`$7F` only) for a DB-relative operand DB could move into `$2000-$7FFF` (`db_risky` lists
  them); `y_ptr_span` and `sdb` are the other gates (`docs/game-rtl.md`, generic bindings). A store the game makes through
  DB into an unmapped address is a dead write: the C does it through `soe_io_*` (`screen_shake_init_*`, DB `$90`).
- `TDC` is `r->a = r->d`, not 0.
- A hand-written helper whose C has `SOE_AT` marks must run it through `run_checked` (`run_c` starts no walk).
- A loop that can outlast a frame (an APU poll, a DMA per row): `SOE_AT_LOOP(pc, r)` at its head and a bound per
  pass (`SOE_HLE_MEASURE=1` gives the longest pass); the registers at the head must be the asm's there, or the ROM
  resumes the loop on wrong ones. A routine that waits for the NMI is G1-UNTESTABLE (the harness raises none).
- `STA n,s` over an earlier push: name the stored word at that PC (`SOE_PUSH(0xD77A, v)`), not at the push.
- An RTL-by-stack jump (`LDA #x; PHA; RTS`) is a jump to x + 1 for the marks; everscript-vscode's tools follow it (`$8C:98C9`).
- A push the walk cannot know, open across a `soe_call_*`, crashes: when the callee yields, the ROM pulls
  the bytes the walk never wrote (grass, `$90:A71D`). Check every PHA/PHX/PHY that is open across a call.

- A hand-written C is right where somebody looked. The check with random states found dozens of hand-written bodies that were off where no recording goes: a
  `while` for the asm's `do`, `RAM16` for an operand that follows DB, a flag nobody read on 01 or 02. Their bodies are drafts now.
- `SOE_AT` behind a loop when its last pass read through a direct-page pointer: the walk prices that read at the next mark, and by then the caller may
  have moved the pointer on (`$80:B157`).

## A row does not run as C

- "Used" means the C ran: `run-stats.mts --stats` counts "N in C (M across a refresh stop)", both are runs. A row can be
  bound and never run: parked (`bound=999999`), declined on every entry ("declined: DB"), or never entered.
- A callee that yields hands the rest of the routine to the ROM ("left to the ROM at a call" in the stats): not a
  failure, but a routine that is always left there never proves its C after the call.
- A row declined on DB ("declined: DB") whose accesses are provably safe gets `SOE_DB_GATE(name)` in its C
  (its `soe.h`), not a glue special case.
- "8-bit index: its page cross needs the index": the walk only guesses a value loaded from memory and stops at an
  8-bit indexed read through it. The C names the load with `SOE_LOAD(pc, value)` (src/soe_cost.c takes it as known;
  the sprite assembler's tile cache, `LDY $7D51,x; SEP #$30; LDX $96A5,y`).
- `SOE_HLE_BOUND=<name>=<clocks>` admits a parked row for one run, no build needed.
- `SOE_HLE_MEASURE=1` runs parked rows for the first time: an abort there is usually the C's marks. It is not exact; judge
  bounds in the exact replays afterwards ("PAST ITS BOUND": measure mode may have seen only short paths).

## A replay parts

- The C is right in `bind-check` and the replay parts all the same: it is what lies around the C. A halt the C ran across (HDMA), a bound too small ("PAST
  ITS BOUND": the NMI comes late by what the C ran over), an interrupt. Log every row entry with its clock in both runs from shortly before the frame on
  (`SOE_HLE_LOG=2 SOE_HLE_LOG_FROM=<frame>`, without C: `SOE_HLE_ONLY=none`): the first entry with another clock follows the culprit.

- First: `node tools/compare/probes/bindings-part.mts <rom> <replay> none <row>` names the NMI and the bytes in a minute.
- A desync with only stack bytes below S different is timing (or a push named wrongly): diff `SOE_HLE_LOG=2` (every row entry, master clock) without
  and with the row; `SNESRECOMP_CYC_WATCH=<lo>-<hi>` gives the start clock of each I/O instruction in both runs. Marks are
  proven in everscript-vscode first (`<everscript>/tools/c-to-rom/walk-check.mts --explain`). Stack bytes the ROM pushes from a register the walk
  lost (loaded from memory in a C callee) need `SOE_PUSH` in the C (the raycast's `PHX; PHY`, replay 02 key 13800).
- A desync with G1 and walk-check clean is a price: an index the walk lost is priced at the base's region
  (`ADC $97D5,x; TAY; LDA $0000,y` with Y in ROM: WRAM-mirror speed, 8 clocks a run of `$90:9561`). `SOE_LOAD` at the
  ALU instruction names A after it. To find the call, match the native and all-interpreted `SNESRECOMP_CYC_WATCH` streams
  by PC and look where the clock offset changes for good (`clock-trace.mts` stops at the first hook, such as the RNG).
