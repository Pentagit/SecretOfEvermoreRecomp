# The Game Runtime Layer (Game RTL): Architecture and Glue Code

In static recompilation projects powered by [snesrecomp](https://github.com/RetroPortingToolKit/snesrecomp),
the game-specific glue code is formally designated as the **Game Runtime Layer (Game RTL)**.

This document explains what the Game RTL is, why it is necessary, how Secret of Evermore's
Game RTL is structured, how the desktop host hooks work, and how licensing isolation is maintained.

---

## 1. Architectural Taxonomy

A static recompilation project consists of four distinct architectural tiers:

```text
 ┌────────────────────────────────────────────────────────┐
 │            1. Recompiled Game Code (gen/)              │
 │  • Generated native C functions from 65816 assembly   │
 │  • Operates on CpuState *cpu context                   │
 └───────────────────────────▲────────────────────────────┘
                             │ invokes & executes
 ┌───────────────────────────┴────────────────────────────┐
 │         2. Game Runtime Layer (Game RTL)               │
 │  • game_rtl.c / game_rtl.h                             │
 │  • Bridges the framework runner to game-specific logic │
 │  • Frame pacing, interrupts, lifecycle, session resets │
 └───────────────────────────▲────────────────────────────┘
                             │ coordinates
 ┌───────────────────────────┴────────────────────────────┐
 │         3. Recomp Runner / Runtime (runner/)           │
 │  • Virtual SNES hardware platform                      │
 │  • PPU rasterizer, APU/SPC700 emulator, DMA, memory bus│
 └───────────────────────────▲────────────────────────────┘
                             │ embedded inside
 ┌───────────────────────────┴────────────────────────────┐
 │         4. Desktop Host Frontend (desktop/)            │
 │  • SDL window, audio buffer streaming, joypad polling  │
 │  • config.ini parsing, key bindings, script automation │
 └────────────────────────────────────────────────────────┘
```

The **Game RTL** is the singular bridge connecting the generic SNES hardware runner to the
recompiled Evermore code.

---

## 2. Why the Game RTL is Necessary

When snesrecomp recompiles 65816 assembly, it outputs pure, passive C functions
(e.g., `func_808020_M0X0(CpuState *cpu)`). By themselves, these functions cannot run:

1. **No Entry Caller:** Real SNES cartridges do not have a `main()` function. They execute a Reset
   vector at `$80:8020`.
2. **Infinite Loops:** Evermore's reset handler clears memory, initializes hardware, and jumps
   directly into the engine main loop at `$80:8B66` (`JML $80:8B66`). This loop never returns to
   a caller.
3. **Frame Pacing:** Hardware does not have an OS frame loop. The recompiled game runs continuously;
   the runtime layer must decide when a frame boundary has occurred.
4. **Hardware Interrupt Timing:** Non-Maskable Interrupts (NMI) and IRQs must be dispatched at precise
   scanline intervals (e.g. VBLANK at scanline 225) while auto-joypad registers (`$4218/$4219`) are polled.
5. **Session Management:** Loading a save state, resetting the game, or returning to the title screen
   must reset hardware driver states without terminating the OS process.

The Game RTL satisfies all these requirements.

---

## 3. Secret of Evermore's Game RTL (`src/game_rtl.c`)

`src/game_rtl.c` is our glue, not ROM code: the host hooks (`SoeAfterConfig`, `SoePrepareFrame`, §4), the save-state
chunk (`SEXC`: resume PC, WAI flag, `g_cpu`), the compare harness (`SOE_COMPARE_*`, its header comment lists every
variable) and the session reset.


### 3.1 The Frame Driver (`src/soe_frame_driver.c`)
Secret of Evermore runs on snesrecomp's `beam_frame_driver` with its MesenCE rules on (PR 6, each switch on with the
master-clock APU timeline; [pr/06-frame-driver.md](pr/06-frame-driver.md), evidence in
[imperfections/README.md](imperfections/README.md)). One host frame is one NTSC field, ending where the beam reaches
V=225; NMI is taken at the start of the field.
- **In the framework:** the short line 240 and the reset clock 186; `$4212` bits 0, 6 and 7 at the read's clock; DRAM
  refresh at H=538 (534) of every line, also in front of an APU port access; the 60-clock interrupt sequence; NMI after
  the first instruction with a cycle from V=225+6 (`snes/last_cycle.c`); the late NMI (enabled inside vblank, it fires
  after the next instruction).
- **Ours, through `SnesBeamFrameHooks`:** a replay's input per field and the memory a compare run starts with (field
  start), the sampling hook `soe_frame_driver_nmi_hook` (NMI taken), a MesenCE state's start, also inside its NMI
  handler (field NMI), free time and the PPU fixes (slice end), and the deadlines the C bindings read.

What snesrecomp's PPU and registers lack is next to it in `src/soe_ppu_fixes.c`, applied through the framework's
DMA-charge and write-log hooks: 15-bit CGRAM, the `$213B` and `$4212` open bus, CGRAM and VRAM writes during rendering
(for DMA); it places a DMA's bytes on the beam's lines with the short line (`soe_frame_driver_beam_at`).

The glue adds, around it: the APU anchored at power-on, extended frame timing
(`RtlEnableExtendedFrameTiming`), and the save-state chunk with the driver's resume point.
- **Evermore engine interaction:**
  - Evermore enables NMI by writing `$81` to `$4200` (mirrored in WRAM at `$7E0E6B`).
  - When NMI asserts, the CPU jumps to `$80:823A`.
  - The handler skips VRAM uploads if `$7E0F3A` is non-zero, copies PPU shadow registers
    (`$7E0106..$7E0125`) to the PPU hardware, flushes the CGRAM palette queue, and increments
    the frame counter at `$7E0100`.

### 3.2 Session Reset
When a player loads a save state (F1–F10) or triggers a soft reset (Ctrl+R), `GameSessionReset()`
calls `soe_frame_driver_reset()`, so the new session does not inherit the last one's resume point.

---

## 4. Host Configuration Hook (`SoeAfterConfig`)

In addition to `game_rtl.c`, the desktop runner's entry point `src/main.c` (from the scaffold)
carries one line of ours: `.after_config = SoeAfterConfig` in the host descriptor.

### The Hook Mechanism
In `src/main.c`, the host descriptor names two of our hooks:
```c
.after_config        = SoeAfterConfig,
.prepare_frame       = SoePrepareFrame,
```

`SoeAfterConfig()` runs right after `config.ini` is read. It turns the legacy renderer on
(`g_config.new_renderer = false`, below), extended frame timing (`RtlEnableExtendedFrameTiming`), the APU on the master
clock since power-on (`RtlApuUseMasterClock`, PR #241; `SNESRECOMP_APU_MASTER_CLOCK=0` for A/B runs), and a compare
run's own battery-RAM folder (`SOE_COMPARE_SAVE_ROOT`).

`SoePrepareFrame()` runs before each presented frame: the widescreen, debug-overlay, combat-RNG and HUD mods size the
frame, and the new renderer is switched on only for Mode 7 fields and HUD capture.

### Why This Hook is Critical: BG Mode 4
During the opening sequence, pressing Start navigates to the character-name screen ("Boy / Dog").
Initially, this screen rendered as illegible digital noise in snesrecomp.

Investigation revealed:
1. The game sets up the screen in two steps: first `$2105 = $39` (Mode 1), and two frames later
   `$2105 = $04` (**SNES BG Mode 4**: BG1 8bpp, BG2 2bpp).
2. The stone tablet background is an 8bpp planar image.
3. snesrecomp's default optimized renderer (`NewRenderer`) only implements BG Modes 0–3, sending
   unimplemented modes down its Mode 7 fallback path.
4. snesrecomp's reference renderer (`ppu_legacy.c`) correctly implements all SNES modes, including Mode 4.
5. Forcing `g_config.new_renderer = false` restores pixel-perfect rendering of the character name
   screen while maintaining emulation performance above 400 FPS.

*(Once BG Mode 4 is implemented upstream in `NewRenderer`, this hook can be retired).*

---

## 4a. Names in the Generated C

snesrecomp names the files (`bank8c_part05_v2.c`: bank, a 4 KB slice of entry PCs, the generator's version);
that is fixed in the framework (`recompiler/v2/translation_units.py`), so we do not rename them. What a reader
needs is inside them, and both come from everscript-vscode's ROM and WRAM maps:

- **Function names.** Every `func` seed carries its ROM-map name. The entries snesrecomp finds itself (mirror-bank
  copies, entries into the middle of a routine) get `symbol` lines from the same export: the known name, a bank
  suffix for a copy (`wait_for_nmi_00`), or `<routine>_<pc16>` inside a routine (`lz_copy_loop_9a76`).
  `symbol` adds no roots. The export reads the entries from the last generation's `src/gen/program_manifest.json`,
  so one export and import after a generation names them. 2026-11-03: address-only names (`bank_8C_9A76`) went from
  4,532 of 5,510 to 15; with names mapped back, all 315 bank files are identical (one exception:
  [bugs-and-todos.md](bugs-and-todos.md) §3.6).
- **Comments.** `tools/regen.sh` runs `tools/annotate.mts`: before each function the
  routine and its note, before each instruction the instruction as the Asar export writes it, with the WRAM
  addresses it touched and their names:
  `/* evs: $80:883F  dec.w $0343  ; [$7E0343 joypad_repeat_timer, $7E0344] */`. Only comment lines are added.
  The table is made by everscript-vscode's export from the user's ROM; `tools/import.mts` copies it to
  `imported/annotations.tsv`, which git ignores. A name missing here is a gap in the maps: fix it in
  everscript-vscode's knowledge entries, then rerun `npm run recomp` there and the import here.

## 4b. Routines Bound to Reconstructed C

everscript-vscode's `reconstructed-c/` documents routines as C (G1-rated against the ROM there). A routine runs as that
C here when `recomp/seed-exclusions.txt` has an `hle <pc24> <function> <reason>` line: the export writes `hle_func`, and
`src/soe_bindings.c` adapts the machine to the C. CMake compiles the imported copy in `src/bound-c/`
(`SOE_RECONSTRUCTED_C`, default; point it at everscript-vscode's `reconstructed-c` to try C before importing). The C
itself is never edited for the recomp. Most bindings are generated (below, "Generic bindings"); the procedure is the
`c-bindings` skill.

A binding must not be told apart from the ROM routine, so the helper runs the C only when it can prove that:
- **Nothing observable inside it.** The C runs in one step, so the routine must end before the slice's deadline
  (`soe_frame_driver_deadline()`), or cross only a DRAM refresh stop: the frame driver charges refreshes after
  the slice from the points it crossed, which a WRAM-only routine cannot tell apart. A C that does I/O or calls ROM
  code pays the refreshes crossed so far first (`soe_frame_driver_settle_refresh()` in `io_begin` and `call_rom`): a
  DMA aligns to the absolute clock and a callee's I/O would otherwise run early by the refreshes not yet charged
  (`load_up_to_7_tile_families_from_map_palette`, 2026-12-07: four refreshes behind, one DMA alignment off for good).
  The deadline check counts the refreshes a run will cross in (40 clocks per 1,324 of the bound). Then it must still end before
  the next stop that is not a refresh (`soe_frame_driver_hard_deadline()`: the field end, a watched step, an
  interrupt run's end), with no IRQ possible (the driver takes IRQs between slices), and before the next HDMA halt
  (`soe_frame_driver_hdma_stop()`, the framework's `snes_next_beam_stall`): such a halt falls between two bus cycles of the instruction
  it comes in, and only the interpreter has those. The helper's first instruction keeps to the same rule. Otherwise the ROM bytes run:
  the helper does the first instruction and yields at the second, a compiled root (`body=` on the `hle` line,
  since `hle_func` replaces the entry in every mirror). A deadline already reached at the entry stops there, and
  the interpreter then runs that one first instruction: no compiled code exists at a bound entry.
  When only DRAM refresh stops lie behind that deadline, the first instruction (registers and WRAM only) still runs
  and the yield lands at `body`. Before any yield the helper gives its recomp-stack slot the frame a generated
  prologue records (the call's or the tail transfer's), so compiled resume continues the callers compiled
  ([research/bound-c-on-main.md](research/bound-c-on-main.md); `SOE_HLE_FRAMES=0`, `SOE_HLE_FIRST_ACROSS=0` turn it off).
- **Same cycles.** It charges what bus-exact code charges on the path taken: 6 master clocks per CPU cycle, each
  code fetch and data access at its speed. The path is worked out before the C runs.
- **Same state.** Registers, flags, S (the RTL's pop) and the open bus (the RTL's last read) as the asm leaves them.
  The C touches WRAM and ROM directly, whose access times inside the routine cannot be seen, and I/O only through
  `soe_io_*`, timed at the asm's own instruction (below). Host `ROM8/ROM16` read through the bus as the ROM build does:
  a system bank below `$2000` is the WRAM mirror.

**Costs from marks.** New bindings need no cost code. The C marks its basic blocks with `SOE_AT(pc)`, a no-op in the ROM build, and
`src/soe_cost.c` walks the ROM's bytes between two marks, adding up what bus-exact code charges. A branch counts as taken when its
target is the next mark, so a mark stands at each target the C takes, and on the fall-through of a branch when a later branch has
the same target. `run_checked` holds the marks' cost against the hand-written cost of the older bindings on every call (it agreed on
all 1,923,901 calls of replay 01). The walk also writes the return addresses a `JSL` leaves below S, which the replays hash.
`SOE_COST_TRACE=1` prints the marks and each walked instruction with its cost.
Registers the walk follows: entry values, immediates, transfers, pulls, returned calls. A load from memory makes its register
unknown but leaves a guess (the value there after the C's block), taken only for an indexed operand whose base says nothing, a
system bank's low half (`LDA $8E000D,x`, X a ROM template pointer: FastROM, not the WRAM mirror of the base). A call from C may
stand at a `JSR (abs,x)` (the C names the entry); `soe_stp` hands over at the asm's BRK, COP or STP.

**Routines longer than a slice.** The raycast's C runs a step at a time (`raycast_start`, `raycast_step`). Everything a step carries
over lives in WRAM and on the stack as the asm keeps it, so when the next step might not fit the compiled ROM code takes over at
`$9F43`, between two instructions. Each step is charged at once, and `soe_frame_driver_settle_refresh` pays the refreshes crossed so
far: a walk can run on past many refresh stops, and refreshes left to the end of the slice would hide up to 5,000 clocks from the
deadline check. The driver's refresh count works from the framework's own high-water mark, since the framework has not seen what C
charged. `RAY_STEP_BOUND` is an upper limit on a step, not its cost.

**Loops that wait for the NMI.** `field_spare_time_loop` and `wait_for_nmi` are bound at their loop heads, `$8F:9821` and `$80:858F`, so an `hle` line can stand inside a routine: every edge into that address, compiled branches and task returns too, becomes a tail transfer to the helper. The NMI comes between slices, so C cannot see the frame counter move: the C runs passes while one fits before the next stop, and the compiled code from the second instruction runs the passes around the NMI. With no deadline it must not start at all, or it would spin for ever. The tasks of the spare-time loop usually end in their first few instructions, so those heads are C as well; the rest of a task goes on from an instruction inside it, because the first instruction of a compiled routine has no resume case and would run interpreted.

**Generic bindings.** Most routines need no helper of their own: one name in `recomp/bindings.txt`. everscript-vscode's
`npm run recomp` writes a bindings manifest (`tools/c-to-rom/manifest.mts`: per `SOE_BIND` its entry, body, RTS or RTL, entry
widths from the CDL, whether its asm or callees have DB-relative operands, a bound, and blockers); `tools/import.mts` copies it to
`src/bound-c/bindings.json` and runs `tools/bindings.mts`, which writes the `SOE_LEAVES` rows (`src/soe_leaves.inc`), the C files to
compile (`src/soe_leaves.cmake`) and the `hle <pc24> HleLeaf_<name> body=<pc24>` lines (a generated block of
`seed-exclusions.txt`). It refuses a routine with a blocker (missing `SOE_AT` marks, I/O not through `soe_io_*`, 8-bit X at the
entry) or one that loops without a `bound=` in `bindings.txt`. The bound is the routine's instructions × 10 cycles × 8 clocks,
callees included except those the C runs as ROM code (`soe_call_*`, checked again after each call); a loop's is measured
(`SOE_HLE_MEASURE=1`, a probe that ignores the deadline, then the stats' "longest N clocks") and set by hand with a margin.
"Longest" is the C's longest stretch on the master clock between its entry, its calls and its return, I/O and DMA included
(before 2026-12-07 it counted only the walk after the last I/O or call, `soe_cost_take` restarts it: bounds of I/O rows were
up to 80x too small). `SOE_HLE_BOUND=<name>=<clocks>,…` overrides a bound for one run (diagnosing a parked row without a build).
`bound=999999` binds a routine that never fits a slice, safe until measured.

The C runs at the row's A width, 16-bit X, binary mode, D in low WRAM, DB `$7E`/`$7F` when the row says so (`wdb`), a
system bank when it reaches I/O or an unmapped address through DB (`sdb`), and when its bound fits. everscript-vscode's
manifest sets `wdb` only for operands DB could move into `$2000-$7FFF`: `abs,X`/`abs,Y` on a base below `$2000` are left to
`soe_bus`, which stops loudly should an index get there, and code behind a callee's own `PHB; PHK; PLB` or a `soe_call_*`
does not count. A drafted C follows DB in every operand (`any_db`: `ABS*`, `soe_db_read8` ... for a register) and runs under any DB; the
menus use `$80`. A routine that begins with `REP #$30` runs at any entry widths (`any_mx`, `SOE_ANY_WIDTHS`: the interrupt handlers). `y_ptr_span` (an `abs,Y` pointer nothing changes) admits a system-bank DB when Y + span ≤ `$2000`;
`db_risky` names what keeps a row gated. A row whose C declares `SOE_DB_GATE(name)` (listed in `SOE_DB_GATES`) is admitted under any other DB its gate accepts from the entry registers; `soe_bus` serves WRAM, ROM and save RAM (`$20-$3F/$A0-$BF:$6000-$7FFF`). Otherwise the helper yields at the entry and the ROM code runs (interpreted from the
entry: no generic `first` yet). With `SOE_HLE_LOG=1` a run that leaves at a call says why: "callee yielded" (the slice's
deadline, often a refresh stop the C crossed, came inside the ROM callee) or "no time after a call". Behind a call and at a loop
head the C goes on past DRAM refreshes (`goes_on`: paid, then only the next stop that is not a refresh counts). The ROM code takes
over in the bank the walk stands in, which is not the row's when the C runs another bank's C.
At the RTL the helper puts back the S the routine was entered with (a call leaves `cpu->S` where the C's pushes put it) and
aborts when the walk's S disagrees. It returns `RECOMP_RETURN_NORMAL` to its host caller only when the frame the RTL/RTS
pops is that call's: a `JSL`/`JSR` to this routine stands before the return address, or the frame is the entry frame of the
compiled routine that jumped here (`return_paired`). Otherwise the return is non-local (`ai_keep_going` drops its own JSR frame
and jumps to `entity_anim_set_walk`, whose RTL returns from `ai_wander`); generated code resolves that against the live frames,
which needs to know whether the helper was entered by a tail (its framework wrapper drops that), so the C runs to the RTL and
the ROM's own RTL takes the return (`leave_by_rom_return`, counted as "left to the ROM"). A C that moves S (`soe_tcs`: the
asm's `TCS` onto a saved stack, `sub_8EAD67`) returns the same way. A loop longer than a frame is bound per pass: `SOE_AT_LOOP(pc, r)` at the loop head (soe.h) charges the walk so far, and when the row's bound no longer fits before the deadline the helper hands the ROM the loop head with the C's registers (`soe_at_loop`, "no time at a loop head"); the C there must keep A, X, Y and P exactly as the asm has them at that address (`apu_wait_ready_timeout` at `$81E4`, `spc700_ipl_stream_uploader` at its five APU waits, `window_tilemap_buffer_init` at `$AF45`). `SOE_HLE_STATS` flags a row whose path went past its bound ("PAST ITS BOUND");
A tail runs inside the C that jumped, 24 deep at most (`TAIL_NEST`); past that the scheduler goes on at the target.
`SOE_HLE_LOG=2` logs every row's entry with clock and registers (`[hleall]`), `SOE_HLE_LOG_FROM=<frame>` only from there on: with and
without C (`SOE_HLE_ONLY=none`) the first entry that differs names the culprit.
`SOE_HLE_ONLY=<name>,…` admits only those rows, for bisecting without a rebuild (`tools/compare/bindings-proof.mts bisect`).
The rows and what each proved: [progress-internal.md](progress-internal.md), "Bound C".

**Calls, pushes and I/O in the generic helper.** The walk (`src/soe_cost.c`) knows register values from the entry, immediates,
transfers, pulls and returned calls, so it writes what PHA/PHX/PHY/PHP/PHD leave below S; for a value it cannot know the C says it
(`SOE_PUSH(pc, value)`; a push still unknown is counted, "UNKNOWN PUSH" in the stats). `soe_call_rtl/rts` from the C: the walk goes
to the JSL/JSR, charges the path so far and writes the return frame, the callee runs through `cpu_dispatch_call_pc_pushed` (compiled,
or interpreted until it pops the frame) on the clock, PB is put back (a host-returned paired call leaves it to its caller), and the
walk goes on behind the call, at a mark there without walking (`landed`). When the callee yields at the deadline, or the C's next
part might not fit, the helper leaves the C (`longjmp`) and returns the unwind: the ROM code finishes the routine from behind the
call. That is exact only if the C has done what the asm did before the call. `soe_io_read8/16` and `soe_io_write8/16`: the walk stops
at the asm's instruction for that address, the path before it is charged, and the instruction runs as region-paced compiled code
runs one (`interp_bridge_aot_io_begin`, the paced bus access, `_end`). The walk models every opcode the game's code uses but
`BRK`, `COP`, `RTI`, `WAI`, `STP`, `XCE` and `WDM`; indirect jumps follow the pointer in memory (`JSR (abs,x)` with an unknown X
goes to the next mark), block moves need A, X and Y known. Not covered: a routine whose C has no `SOE_AT` marks (the manifest's
blockers), and C that changes S itself. `SOE_HLE_LOG=1` prints each C run (frame counter: enter, done or left at a call); `SOE_HLE_LOG=2` also every entry of a generic
row, admitted or not, with the master clock and registers: diff a run with `SOE_HLE_ONLY=none` against one with the row to
find the first entry where time parts. The marks themselves are proven in everscript-vscode (`tools/c-to-rom/walk-check.mts`,
gate G1w): the walk replayed over the ROM's path from G1's entry states.

The C is always compiled in (`soe_reference_c` also compiles every other file the manifest names, gate G0, never linked).
`SOE_HLE_STATS=1` counts both paths; `SOE_HLE_MUTATE=<helper's name>` (`1`: all) is the control that shows the sync replays
catch a wrong binding: a hand-written helper corrupts its result, a generic row drops all its C's WRAM writes outside the stack
page and flips A (`tools/compare/bindings-proof.mts mutate`). To pick the next routine: `SOE_BANK_STATS=1
SOE_PC_COUNTS=<file>` writes how often each PC ran (`SOE_PC_COUNTS_INTERP=1`: only the interpreted ones).

The hand-written helpers:

| Routine | C | Proof |
|---|---|---|
| `$80:859B` `random_number_generator` | `reconstructed-c/80/80859B_random_number_generator.c` | [progress-internal.md](progress-internal.md), "Bound C" |
| `$8F:A914` `update_entity_plane` | `reconstructed-c/8F/8FA914_update_entity_plane.c` | same |
| `$90:9DE8` `eval_tile_collision` | `reconstructed-c/90/909DE8_eval_tile_collision.c` | same |
| `$80:9685` `init_entity_pool` | `reconstructed-c/80/809685_init_entity_pool.c` | same |
| `$8F:C773` `entity_sprite_depth` | `reconstructed-c/8F/8FC773_entity_sprite_depth.c` | same |
| `$8F:9F05` `companion_metatile_raycast_line_stepper` | `reconstructed-c/8F/8F9F05_companion_metatile_raycast_line_stepper.c` | same |
| `$8F:9817` `field_spare_time_loop`, bound at `$9821` | `reconstructed-c/8F/8F9817_field_spare_time_loop.c` | same; no G1, it only ends on the NMI |
| `$80:858C` `wait_for_nmi`, bound at `$858F` | `reconstructed-c/80/80858C_wait_for_nmi.c` | same; no G1, it only ends on the NMI |
| `$80:8650` `vram_dma_upload_tile_block` | `reconstructed-c/80/808650_vram_dma_upload_tile_block.c` | same |
| `$90:A1B4` `map_anim_tile_channel_tick_and_vram_stream` | `reconstructed-c/90/90A1B4_map_anim_tile_channel_tick_and_vram_stream.c` | same |
| `$80:960A` `oam_depth_sorted_sprite_insert_node` | `reconstructed-c/80/80960A_oam_depth_sorted_sprite_insert_node.c` | same |
| `$8F:C6C5` `sprite_sorting_canopy_occlusion_and_render_depth` | `reconstructed-c/8F/8FC6C5_sprite_sorting_canopy_occlusion_and_render_depth.c` | same |
| `$8F:AA51` `direction_index_from_signed_byte_pair` | `reconstructed-c/8F/8FAA51_direction_index_from_signed_byte_pair.c` | same |
| `$8F:A723` `companion_waypoint_history_poll` | `reconstructed-c/8F/8FA723_companion_waypoint_history_poll.c` | same |
| `$8E:E5FC` `audio_master_volume_fade_tick` | `reconstructed-c/8E/8EE5FC_audio_master_volume_fade_tick.c` | Replay 01 bit-for-bit sync, G1-rated |
| `$8F:A963` `elevation_vector_shear_step` | `reconstructed-c/8F/8FA963_elevation_vector_shear_step.c` | Replay 01 bit-for-bit sync, G1-rated |
| `$8F:A97D` `elevation_manhattan_distance_eval` | `reconstructed-c/8F/8FA97D_elevation_manhattan_distance_eval.c` | Replay 01 bit-for-bit sync, G1-rated |
| `$8F:A999` `elevation_compass_direction_resolve` | `reconstructed-c/8F/8FA999_elevation_compass_direction_resolve.c` | Replay 01 bit-for-bit sync, G1-rated |
| `$90:8124` `anim_start_record` | `reconstructed-c/90/908124_anim_start_record.c` | the helper always runs the ROM code (combat-RNG mod hook); its C never runs |

The generic bindings are the names in `recomp/bindings.txt`; their proof is in progress-internal.md.

---

## 5. Licensing and Structural Separation

| Component | License | Where |
|---|---|---|
| **snesrecomp framework** | PolyForm Noncommercial 1.0.0 | the `snesrecomp/` submodule, pinned in `framework_pins.txt`; never copied |
| **Scaffold files** (`CMakeLists.txt`, `src/main.c`, `src/host_contract.c`, `tools/regen.sh`, CI, packaging) | the scaffold's `LICENSE` | rendered once by snesrecomp's `tools/new_project/setup_project.sh` (the first commit), edited here since |
| **Our glue** (`src/*.c` outside the scaffold, `tools/`) | PolyForm Noncommercial 1.0.0 (`LICENSE`) | this repository |
| **Bound C** (`src/bound-c/`) | everscript-vscode's, imported | written there, copied by `tools/import.mts` |
| **Seeds** (`recomp/*.cfg`, `recomp/seed-exclusions.txt`) | ours, no ROM bytes | written by everscript-vscode's export, imported (`tools/import.mts`) and committed here |
| **Generated C** (`src/gen/`) | derived from the ROM | never committed: `.gitignore`; everyone regenerates from their own ROM |

### Changes to the framework
Never by hand. Our framework changes are one file, `framework/snesrecomp.patch`, applied by `tools/regen.sh`
([framework.md](framework.md)); each goes upstream as a PR ([pr/README.md](pr/README.md)). The frame driver is snesrecomp's
beam driver with its MesenCE rules (PR 6, merged as #284); our glue adds hooks only (§3.1).
