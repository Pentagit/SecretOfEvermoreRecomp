# Progress on the Local Replays

[progress.md](progress.md) reports only replays anyone can reproduce: MesenCE movies recorded from power-on with zeroed RAM, input
and settings alone, committed in `tools/compare/replays/`. This file reports the others. They start from a save state or carry
battery RAM, so they hold memory from the ROM and stay out of git (`tools/compare/replays/local/`); nobody but their owner can run
them, and no public claim or upstream PR rests on them. They matter anyway: played by hand from mid-game, they reached code the
committed replays never do, and most fixes of 2026-11-04 came from them (below).

| Replay | Starts from | Why it cannot be committed |
|---|---|---|
| `i01-no-inputs-4m.evsmv` | power-on, everscript-vscode's movie format | none; superseded by the committed `01-no-inputs-1-loop.mmo` |
| `i02-newgame-boy-available.evsmv` | power-on with a save file | battery RAM (`# sram:`) |
| `i04-newgame-flowers.mmo` | a reset of a running console | a save state |
| `i05-flowers-from-state.mmo`, `i06-flowers-raptors.mmo`, `i07-alchemy-boy-dog-from-state.mmo` (2026-11-10: items from the practice cheats in the state, much alchemy cast by the Boy and by the Dog) | a mid-game save state | a save state |
| `i08-mode7-from-state.mmo` (2026-12-03: 2,714 polls, ~45 s, for basic Mode 7 experiments) | a mid-game save state (with battery RAM) | a save state and battery RAM |
| `i03-complete-run-7h.evsmv` | power-on, 7 hours | does not stay in sync with MesenCE: never a parity or native-share test. Not the committed `03-intro-to-thrax-dies-at-magmar.mmo` |

Measured 2026-11-04/05 unless a section says otherwise; the native share, speed and bound C sections are the measurements behind
[progress.md](progress.md) as well.

## The replays

**04 is the first recording made in MesenCE and the first with short presses.** It starts from a save state at the
reset vector, a reset of a running console with random power-on memory. The recomp takes over WRAM, SRAM, FastROM, the whole
SPC700 and S-DSP and the state of the controller ([imperfections/mmo-reset-start.md](imperfections/mmo-reset-start.md)), and then
every NMI has MesenCE's clock.

**05 starts from a MesenCE save state mid-game, taken over whole** (`src/soe_mesen_state.c`,
[imperfections/mesen-state.md](imperfections/mesen-state.md)). Every key counts from 1. 06 starts the same way.

All are WRAM-identical native and all-interpreted at every key. What the two recordings found, and 01 and 02 never reached:
the D flag on interrupts (bugs-and-todos.md §2), a frame that starts past line 0 after a long DMA
([imperfections/auto-joypad-read.md](imperfections/auto-joypad-read.md)), `$4212` at the access and its open bus
([imperfections/vblank-flag-at-access.md](imperfections/vblank-flag-at-access.md)), `$213B` bit 7
([imperfections/cgram-read-open-bus.md](imperfections/cgram-read-open-bus.md)), CGRAM and VRAM writes during rendering
([imperfections/cgram-writes-during-rendering.md](imperfections/cgram-writes-during-rendering.md),
[imperfections/vram-writes-during-rendering.md](imperfections/vram-writes-during-rendering.md)) and MesenCE's own ROM mirror
([imperfections/mesen-rom-mirror.md](imperfections/mesen-rom-mirror.md)).

Then, frames before 120 were not compared: the RNG was copied in from MesenCE at 115 (dropped on 2026-11-07: nothing needs
it any more). Native and interpreted runs of one
build have every NMI on the same master clock and WRAM identical at every key from 1 on, both replays to their end
(`tools/compare/probes/native-vs-interp.mts`).

## Picture and sound

Every RAM, the picture and the S-DSP at every key, MesenCE against the recomp (`node tools/compare/full.mts`, measured
2026-11-04). The number is the keys that differ. The native and all-interpreted builds (`--interpreted`) give the same counts in every
column, at the same keys; the last column is the native build with `--fade`.

| Replay | Keys | WRAM, VRAM, CGRAM, OAM, SRAM | ARAM | S-DSP registers | S-DSP state | Picture | Picture, fades by MesenCE's rule |
|---|---|---|---|---|---|---|---|
| `i01-no-inputs-4m` | 14,305 | **0** | **0** | **0** | 211 | 638 | **0** |
| `i02-newgame-boy-available` | 17,829 | **0** | 1 | **0** | 236 | 501 | **0** |
| `i04-newgame-flowers.mmo` | 25,804 | **0** | **0** | 1 | 2 | 1,708 | **0** |
| `i05-flowers-from-state.mmo` | 8,434 | **0** | **0** | **0** | **0** | 1,446 | 1 |
| `i06-flowers-raptors.mmo` | 4,683 | **0** | **0** | **0** | **0** | 112 | **0** |
| `i07-alchemy-boy-dog-from-state.mmo` (2026-11-10) | 4,446 | **0** | **0** | **0** | 3 (10, 71, 105: voice 6 sample buffer) | not measured | 3 (4283, 4290, 4291; open) |

What the differences are:
- **Picture:** rounding below full brightness, up to 8 of 255 ([fade-rounding.md](imperfections/fade-rounding.md)). The one key
  left is a brightness write during a frame (same file).
- **S-DSP state, keys 120-320 of 01 and 02 (201 keys each):** a voice's BRR offset before its first key-on, harmless
  ([dsp-brr-offset-reset.md](imperfections/dsp-brr-offset-reset.md)).
- **The other 48 keys of S-DSP state, the ARAM key and the S-DSP register key:** single keys around a voice's start or end, the
  next key matching again ([dsp-endx-read.md](imperfections/dsp-endx-read.md)). Open.

The S-DSP state holds the output samples, voices, envelopes, BRR buffers and echo, once per key: MesenCE's Lua gives no sample
stream, so the audio itself is not compared, and how the open keys sound is not measured. The checks were tested by
breaking them: no sprites fails the picture alone, the per-sample S-DSP fails ARAM, the S-DSP and then WRAM
(`tools/compare/README.md`).

## Native share

How much of a replay runs without the interpreter: instructions per tier over the whole run (snesrecomp
`SNESRECOMP_TIER_STATS=1`, glue `SOE_HLE_STATS=1`; `tools/compare/probes/run-stats.mts --stats`, measured
2026-11-04 on the current build, without the RNG copy). The goal is 100 %.

Instructions run as C count in no tier, so the total is an all-interpreted run's (`--mode interp`, the same path); C is what
the native build's tiers leave of it. Calls is the share of calls to the bound routines that took the C path; a raycast that hands over to compiled code between steps counts as ROM here, though its steps so far ran as C.

| Replay | Total | Compiled | Interpreted | As C | Native (compiled + C) | C | Calls in C |
|---|---|---|---|---|---|---|---|
| `i01-no-inputs-4m` | 210,107,833 | 96,938,309 | 292,169 | 112,877,355 | **99.86 %** | 53.72 % | 99.7 % |
| `i02-newgame-boy-available` | 260,809,086 | 164,353,139 | 116,319 | 96,339,628 | **99.96 %** | 36.94 % | 94.6 % |
| `i04-newgame-flowers.mmo` | 376,947,079 | 254,073,258 | 159,107 | 122,714,714 | **99.96 %** | 32.55 % | 94.5 % |
| `i05-flowers-from-state.mmo` | 126,651,642 | 106,857,320 | 35,227 | 19,759,095 | **99.97 %** | 15.60 % | 94.6 % |
| `i06-flowers-raptors.mmo` | 68,341,150 | 61,436,488 | 16,501 | 6,888,161 | **99.98 %** | 10.08 % | 95.1 % |

History, 2026-11-03, before the C bindings, on 01 and 02: resume 16.3 and 21.7 %, exclusions 72.3 and 62.6 %, NMI compiled 97.2
and 96.7 %, traps 99.56 and 99.75 %, seed widths and tables 99.97 and 99.99 %.

5,642 routine variants: 5,568 compiled, 74 interpreter-only. The last step needed no framework
change: the seeds had given `$8C:EA43` an exit width the CDL never saw at a call site, and one jump table 98
garbage entries (`docs/bugs-and-todos.md`, "408 interpreter-only variants"); `I_NMI` is compiled.

**Compiled resume** (PR 4, generated with `SNESRECOMP_AOT_RESUME=1`, which our `tools/regen.sh`
sets). Before it, each CPU slice (it ends at every line's refresh point) left the code it stopped in to the
interpreter, and that code and its callers stayed interpreted until the next call bounced. Now every instruction of a
compiled variant is also an entry (a switch in its prologue, `g_aot_resume_table` in `dispatch_v2.c`), and the
scheduler goes back into compiled code two ways:
- **Suspended frames.** An exit from compiled code to the scheduler (the deadline, a transfer out of a variant's CFG,
  a deadline inside an interpreted callee) records each compiled frame it abandons: the S it continues at, its entry
  S and return frame. When the run reaches a record's S, the frame goes on compiled at the instruction it is at, and
  its RTS/RTL returns to the scheduler as a bounced call's does.
- **No frame known** (code reached by a jump, the reset code's main loop): compiled code is entered as a frame one
  below the current S, so its first return above that hands back to the scheduler at the popped address.

Which tier runs an instruction does not change the run, because bus-exact code keeps the interpreter's timing. Making
it so took four fixes in snesrecomp (`docs/bugs-and-todos.md` §2): the beam synced when compiled code returns to the
scheduler and before it reads PPU, joypad and `$42xx` registers; a word's second byte charged at its own address; the
operand's last byte on the data bus before an access (open bus, which `$2137` reads); resume off under the
interpreter levers (`SNESRECOMP_LLE_BOUNCE=0`, the target file). Variants with an RTI get no resume entries.
`SNESRECOMP_AOT_RESUME=0` at run time turns resume off, `=2` keeps only suspended frames.

What still runs interpreted (0.07-0.08 %):
- **First instructions of bound routines** (about 82,000 on 01, 144,000 on 02): calls that reach a bound entry at a
  deadline; no compiled code exists there (Bound C below).
- **Single steps around the NMI** (about 30,000 instructions per replay, scattered over whatever runs at NMI time:
  `$8C:C9DC`-`$8C:CBD3` in `load_a_16_16_map_graphic_through_3_id` during lag frames, `$8F:9821`). Not a missing
  variant: the resume entries exist for the live widths (M1X0) and calls arrive at compiled M0X0 entries. While a
  late NMI is possible the frame driver stops after every instruction: 1,001,871 single-step slices on 01 and
  1,353,505 on 02 (about 70 per frame; glue `SOE_BANK_STATS=1`), nearly all of which run compiled. About 3 % run
  interpreted, most likely where the compiled prologue yields at once to the one-clock deadline and the scheduler
  makes the step itself (not traced inside snesrecomp; on reading the code this looks wrong, since the scheduler stops
  at the same check, so the cause is open). 0.01 % of all instructions; the steps themselves are
  needed for MesenCE's NMI timing ([imperfections/late-nmi.md](imperfections/late-nmi.md)).
- **Interpreter-only variants** (74, 11 in the banks the game runs): the menu and alchemy dispatchers
  `$8E:9EBE`-`$8E:AD3D` call handlers through `jsr (abs,x)` that never return normally (the CDL knows: the seeds
  carry "never returned normally" comments), and snesrecomp's `noreturn_jsr` / `terminal_jsr` only take a direct
  `JSR`; `$91:B7FA` / `$91:BB72` dispatch through an array of 16-byte records (`jsr ($AE33,x)`), which the
  `idx:X` form cannot describe. Neither runs in the two replays.
- Code the CDL library never recorded.

## Speed

Emulated frames per second, uncapped (the scripted run does not wait for vsync), headless, Apple Silicon, to the
end of each replay (`tools/compare/probes/run-stats.mts --mode <mode>`; 60.1 frames/s is real
time). Measured 2026-11-03 on the build above; 04 and 05 on 2026-11-04.

| Replay | Native | Native, no compiled resume | All interpreted |
|---|---|---|---|
| `i01-no-inputs-4m` | **500** (8.3x) | 304 (5.1x) | 280 (4.7x) |
| `i02-newgame-boy-available` | **390** (6.5x) | 259 (4.3x) | 234 (3.9x) |
| `i04-newgame-flowers.mmo` | **382** (6.4x), with the C bindings | not measured | not measured |
| `i05-flowers-from-state.mmo` | **368** (6.1x), with the C bindings | not measured | not measured |
| `i06-flowers-raptors.mmo` | **409** (6.8x), with the C bindings | not measured | not measured |

Where the time goes (macOS `sample`, 10 s of the native run on 01, the main thread): about half in the PPU's
per-pixel renderer (`ppu_resolve_pixel`, `ppu_draw_whole_line_legacy`; our glue keeps the legacy renderer for BG
mode 4, bugs-and-todos.md §3.1), the per-clock S-DSP 5-8 % (`SNESRECOMP_DSP_PER_CLOCK=0`, not MesenCE-exact, runs 524 instead of
500), the compiled code and the interpreter a few percent each. One `getenv` on every interpreter entry
(`_interp_run_core`, `SNESRECOMP_WLOG_STATE`) costs about 1 %. Compiled code is therefore not what limits speed:
the renderer is. Every mode is several times faster than real time.

## Banks that run

Instructions per bank over both replays (glue `SOE_BANK_STATS=1`, `run-stats.mts --stats`): all in `$80` and
`$8C`-`$91`, except one per NMI in `$00` (the native NMI vector's `JML` stub) and the reset's first five. The
copies snesrecomp compiles for the other mirrors (`$0x`, `$1x`, `$4x`, `$5x`, `$Cx`, `$Dx`: 233 of the 317 files in
`src/gen`) never ran (bugs-and-todos.md §3.7).

| Replay | `$80` | `$8C` | `$8D` | `$8E` | `$8F` | `$90` | `$91` |
|---|---|---|---|---|---|---|---|
| 01 | 20.6 % | 10.1 % | 0.04 % | 0.40 % | 53.1 % | 14.8 % | 1.03 % |
| 02 | 15.8 % | 7.1 % | 0.01 % | 0.36 % | 57.2 % | 18.5 % | 1.13 % |
| 04 | 24.6 % | 9.4 % | 0.03 % | 0.51 % | 55.1 % | 9.2 % | 1.13 % |

## Bound C

Routines that run as everscript-vscode's reconstructed C instead of compiled ROM code ([game-rtl.md](game-rtl.md)
§4b). A binding counts as proven when replay 01 stays WRAM-identical to MesenCE at every key with it, its C
path ran often, and a corrupted C path (`SOE_HLE_MUTATE=1`) is caught.

| Routine | 01: C / ROM bytes | 02: C / ROM bytes | Sync with MesenCE | Control |
|---|---|---|---|---|
| `$80:859B` `random_number_generator` | 34,242 / 1,580 | 65,224 / 2,936 | to 14424 and 17948 | caught at key 360 |
| `$8F:A914` `update_entity_plane` | 836,249 / 36,210 | 1,334,680 / 57,748 | to 14424 and 17948 | caught at key 577 |
| `$90:9DE8` `eval_tile_collision` | 1,043,298 / 45,971 | 1,990,217 / 87,636 | to 14424 and 17948 | caught at key 363 |
| `$80:9685` `init_entity_pool` | 11,790 / 504 | 16,428 / 720 | to 14424 and 17948 | caught at key 322 |
| `$8F:C773` `entity_sprite_depth` | 44,812 / 1,978 | 62,870 / 2,715 | to 14424 and 17948 | caught at key 363 |
| `$8F:9F05` `companion_metatile_raycast_line_stepper` | 35,835 / 7,905 | 107,402 / 16,156 | to 14424 | caught at key 363 |
| `$8F:9821` `field_spare_time_loop`, a pass | 2,000,829 / 17,752 | not measured | to 14424 | caught at key 363 |
| `$80:858F` `wait_for_nmi`, a pass | 6,729,928 / 5,378 | not measured | to 14424 | caught at NMI 2 |
| `$80:8650` `vram_dma_upload_tile_block` | 55,319 / 807 | not measured | to 14424 | caught at key 362 |
| `$90:A1B4` `map_anim_tile_channel_tick_and_vram_stream` | 11,734 / 553 | not measured | to 14424 | caught at key 364 |
| `$80:960A` `oam_depth_sorted_sprite_insert_node` | 47,953 / 2 | not measured | to 14424 | caught at key 384 |
| `$8F:C6C5` `sprite_sorting_canopy_occlusion_and_render_depth` | 44,903 / 1,887 | not measured | to 14424 | caught at key 363 |
| `$8F:AA51` `direction_index_from_signed_byte_pair` | 123,247 / 5,463 | not measured | to 14424 | caught at key 363 |
| `$8F:A723` `companion_waypoint_history_poll` | 19,788 / 378 | not measured | to 14424 | caught at key 322 |
| `$8E:E5FC` `audio_master_volume_fade_tick` | 6,926 / 283 | not measured | to 8592 (01) and 23756 (02) | not run |
| `$8F:A963` `elevation_vector_shear_step` | 15,991 / 506 | not measured | to 8592 and 23756 | not run |
| `$8F:A97D` `elevation_manhattan_distance_eval` | 12,473 / 425 | not measured | to 8592 and 23756 | not run |
| `$8F:A999` `elevation_compass_direction_resolve` | 7,378 / 237 | not measured | to 8592 and 23756 | not run |
| `$90:8124` `anim_start_record` | 0 / 20,505 | not measured | to 8592 and 23756 | the combat-RNG hook; since 2026-12-24 the generic row behind it runs the C |

Measured 2026-11-03 and, for the last seven rows, 2026-11-04/2026-11-05 (`run-stats.mts --stats`, `compare.mts --backend mesen,recomp --verbose`). `A` is dead after those two, so their control corrupts a WRAM result instead; `init_entity_pool` also leaves the bytes its `PHB` and `PEA` wrote below S, which G1 does not check and the replays do. The C path runs only
when the routine ends before the next stop that is not a DRAM refresh, with no IRQ possible (96 % of calls). The rest
run the ROM bytes compiled from the second instruction (`body=`, [game-rtl.md](game-rtl.md) §4b), which took the RNG's
interpreted instructions from 35,139 to 1,525 on 01. Each call that reaches its entry at a deadline, mostly in
the late-NMI single steps, still interprets that one first instruction. That one instruction per such call is now the largest interpreted item (about 82,000 on 01,
144,000 on 02). Instructions run as C count in neither tier: compiled fell from 209.1 M to 190.0 M on 01.


The rows above are the hand-written helpers; their counts are from the replays of 2026-11-03/05 (i01 to key 14424, i02 to
17948, local), the last five from the committed 01 on 2026-12-05.

### Generic bindings (2026-12-05)

The names in `recomp/bindings.txt`, generated by `tools/bindings.mts` from everscript-vscode 0.499.0's manifest
([game-rtl.md](game-rtl.md) §4b, skill `c-bindings`). All 117 together keep replays 01 and 02 identical to their stored
MesenCE runs (ctest 9/9). Counts from `run-stats.mts --stats` on the committed 01 (8,592 NMIs) and 02 (23,756): runs that
finished in C / calls that ran the ROM bytes (declined, or "left at a call": the callee yielded and the ROM finished the
routine behind it). Control: `tools/compare/bindings-proof.mts mutate` (the C's WRAM writes dropped and A flipped) on 01, and
on 02 for rows whose C never ran on 01. **Proven** = C ran, both replays in sync, mutation caught: 72 of 117. "Declined"
gives the first reason per call (`SOE_HLE_STATS`): DB outside `$7E/$7F` where the row needs it, or the slice's deadline
(a loop parked with `bound=999999` is always declined).

| Routine | 01: C / ROM bytes | 02: C / ROM bytes | Control | Status |
|---|---|---|---|---|
| `$80:857F` `snes_install_dummy_irq_vector` | 27 / 0 | 20 / 0 | caught at key 60 on 01 | proven |
| `$80:8F85` `vram_oam_buffer_dma_commit_on_nmi` | 62 / 7,848 | 37 / 23,090 | NOT caught | bound, unproven; declined: DB 7848 |
| `$8C:9D41` `font_shift_left_4` | 4,279 / 115 | 2,951 / 89 | NOT caught | bound, unproven; declined: deadline 115 |
| `$8C:A4F4` `sub_8CA4F4` | 0 / 33 | 0 / 1 | C never ran | bound, unproven; declined: DB 33 |
| `$8C:D224` `sub_8CD224` | 50 / 0 | 344 / 5 | caught at key 1440 on 01 | proven |
| `$8C:A58A` `sub_8CA58A` | 0 / 412 | 0 / 2,014 | C never ran | bound, unproven; declined: DB 412 |
| `$8C:CE86` `script_queue_thread` | 12 / 1 | 22 / 0 | caught at key 420 on 01 | proven |
| `$8C:CFF4` `wram_word_or_mask_at_x_plus_9` | 22 / 1 | 43 / 0 | caught at key 2700 on 01 | proven |
| `$8C:D291` `sub_8CD291` | 24 / 0 | 37 / 0 | caught at key 2580 on 01 | proven |
| `$8C:D79D` `script_op_17_write_word_immediate` | 4 / 0 | 1 / 0 | caught at key 2580 on 01 | proven |
| `$8C:D781` `sub_8CD781` | 13 / 0 | 8 / 1 | caught at key 420 on 01 | proven |
| `$8C:DC10` `script_op_27_fade_out` | 18 / 0 | 9 / 1 | caught at key 2460 on 01 | proven |
| `$8C:E73A` `sub_8CE73A` | 18 / 0 | 0 / 0 | caught at key 2580 on 01 | proven |
| `$8F:9D86` `sub_8F9D86` | 366 / 5 | 485 / 5 | caught at key 3360 on 01 | proven |
| `$8F:9D1A` `sub_8F9D1A` | 730 / 2 | 369 / 2 | caught at key 3360 on 01 | proven |
| `$8F:AA05` `calc_8way_direction_from_coordinate_deltas` | 2 / 0 | 25 / 11 | caught at key 3960 on 01 | proven |
| `$8F:AF0E` `collision_step_success_commit` | 328 / 6 | 1,681 / 18 | caught at key 3900 on 01 | proven |
| `$8F:C0D3` `dispatch_hit_reaction_and_knockback` | 3 / 0 | 5 / 0 | caught at key 2700 on 01 | proven |
| `$8F:D82F` `ai_companion_evaluate_target_candidate` | 1,068 / 149 | 1,957 / 264 | caught at key 3960 on 01 | proven |
| `$90:817B` `anim_record_init_from_script_ref` | 61 / 5 | 61 / 5 | caught at key 360 on 01 | proven |
| `$8F:A9B1` `elevation_dominant_axis_direction` | 11,572 / 579 | 61,202 / 3,151 | caught at key 420 on 01 | proven |
| `$90:8418` `anim_op_sprite` | 2,729 / 121 | 18,578 / 864 | caught at key 420 on 01 | proven |
| `$90:8485` `anim_op_mode` | 253 / 11 | 1,869 / 80 | caught at key 2580 on 01 | proven |
| `$90:877D` `anim_op_loop` | 1,577 / 83 | 14,858 / 666 | caught at key 420 on 01 | proven |
| `$90:85A8` `animation_script_read_two_offset_words` | 138 / 7 | 0 / 0 | caught at key 2580 on 01 | proven |
| `$90:8376` `animation_script_store_high_pc_byte` | 90 / 0 | 344 / 102 | caught at key 2700 on 01 | proven |
| `$90:842F` `anim_op_sprite2` | 886 / 41 | 1,858 / 77 | caught at key 420 on 01 | proven |
| `$90:D342` `sub_90D342` | 58 / 2 | 89 / 1 | NOT caught | bound, unproven; declined: deadline 2 |
| `$90:DE7B` `sub_90DE7B` | 612 / 12 | 1,278 / 19 | caught at key 1500 on 01 | proven |
| `$90:DD26` `sub_90DD26` | 602 / 22 | 1,264 / 32 | caught at key 1500 on 01 | proven |
| `$8C:9DE7` `dialogue_window_init_line_wrap_table` | 4 / 0 | 2 / 0 | caught at key 360 on 01 | proven |
| `$90:CE20` `oam_dynamic_sprite_palette_slot_release` | 21 / 3 | 19 / 1 | caught at key 360 on 01 | proven |
| `$90:D68F` `projectile_cluster_sync_master_id` | 0 / 2 | 0 / 4 | C never ran | bound, unproven; declined: DB 2 |
| `$91:CC15` `alchemy_inventory_slots_clear` | 0 / 4 | 0 / 2 | C never ran | bound, unproven; declined: DB 4 |
| `$8C:E00D` `script_op_43_teleport` | -272 / 8 (272 left at a call) | -1,359 / 70 (1,359 left at a call) | C never ran | bound, unproven; declined: deadline 8 |
| `$8C:DFCF` `activate_background_tile_animation` | -6 / 0 (6 left at a call) | 0 / 0 | C never ran | bound, unproven |
| `$8C:EC8E` `script_entity_operand` | -5 / 8 (55 left at a call) | 74 / 9 (103 left at a call) | caught at key 1500 on 01 | proven |
| `$8F:A933` `spawn_eval_tile_plane_elevation` | 12 / 2 (44 left at a call) | 4 / 4 (38 left at a call) | caught at key 5700 on 01 | proven |
| `$8F:AB6E` `calc_8way_direction_with_random_jitter` | -2 / 0 (2 left at a call) | -29 / 7 (29 left at a call) | C never ran | bound, unproven; declined: deadline 7 |
| `$8F:B28D` `dog_forage_random_timer_reset` | 0 / 0 (2 left at a call) | -220 / 59 (881 left at a call) | caught at key 360 on 01 | proven |
| `$8F:B3D4` `party_member_entity_state_reset` | 1 / 1 (6 left at a call) | 1 / 3 (3 left at a call) | caught at key 2520 on 01 | proven |
| `$8F:AB92` `companion_idle_sniff_and_scratch_random_dice_roll` | 129 / 2 (3 left at a call) | 1,992 / 90 (33 left at a call) | caught at key 3900 on 01 | proven |
| `$8F:B1AC` `combat_hitbox_tables_and_collision_init` | 0 / 4 | 0 / 2 | C never ran | bound, unproven; declined: DB 4 |
| `$8F:C514` `entity_go_to_sleep` | -13 / 2 (16 left at a call) | -10 / 2 (13 left at a call) | caught at key 1680 on 01 | proven |
| `$8F:C067` `physical_damage_into_pending_0x76` | -3 / 0 (3 left at a call) | -1 / 0 (1 left at a call) | C never ran | bound, unproven |
| `$8F:C0A5` `entity_hp_add_clamped` | -4 / 0 (4 left at a call) | 0 / 0 | C never ran | bound, unproven |
| `$8F:D787` `ai_companion_pick_target` | -261 / 11 (287 left at a call) | -578 / 18 (640 left at a call) | caught at key 3960 on 01 | proven |
| `$90:86A9` `animation_step_direction_if_flag_2000` | 14,795 / 668 (753 left at a call) | 60,837 / 2,466 (7 left at a call) | NOT caught | bound, unproven; declined: deadline 668 |
| `$90:A6EF` `cuttable_grass_drain_pending_swaps` | 0 / 7,209 | 0 / 22,078 | C never ran | bound; no longer declined on DB; cutting grass (2026-12-22): 1,405 in C, equal to the ROM code at 55 points, not checked against MesenCE |
| `$90:D55F` `palette_family_reload_queue_process` | 0 / 7,209 | 0 / 22,590 | C never ran | bound, unproven; declined: DB 7209 |
| `$91:98EE` `alchemy_all_slots_frame_tick` | 0 / 7,209 | 0 / 22,078 | C never ran | bound, unproven; declined: DB 7209 |
| `$8F:A463` `sub_8FA463` | 15,860 / 640 | 109,024 / 4,023 | caught at key 420 on 01 | proven |
| `$8F:A468` `sub_8FA468` | 284 / 15 | 3,285 / 130 | caught at key 2580 on 01 | proven |
| `$8F:A471` `sub_8FA471` | 2,963 / 113 | 15,068 / 598 | caught at key 2580 on 01 | proven |
| `$8F:A476` `sub_8FA476` | 1,891 / 70 | 114,701 / 4,441 | caught at key 2580 on 01 | proven |
| `$8F:A47F` `sub_8FA47F` | 1,546 / 238 | 10,923 / 2,555 | caught at key 3960 on 01 | proven |
| `$80:8597` `joypad_acknowledge_or_clear_buttons` | 1 / 0 | 123 / 3 | NOT caught | bound, unproven; declined: deadline 3 |
| `$80:8838` `joypad_button_typematic_repeat` | 0 / 0 | 94 / 0 | caught at key 720 on 02 | proven |
| `$80:8FEE` `oam_finalize_and_blank_unused` | 0 / 7,209 | 0 / 22,688 | C never ran | bound, unproven; declined: DB 7209 |
| `$80:AE78` `face_cardinal` | 18 / 0 | 8 / 0 | caught at key 2700 on 01 | proven |
| `$8C:82DC` `sub_8C82DC` | -32 / 2 (33 left at a call) | -82 / 4 (103 left at a call) | caught at key 4320 on 01 | proven |
| `$8C:831D` `apu_send_sfx_command` | -2 / 0 (2 left at a call) | -2 / 0 (3 left at a call) | caught at key 23220 on 02 | proven |
| `$8C:9D46` `font_shift_left_5` | 4,261 / 123 | 2,930 / 80 | NOT caught | bound, unproven; declined: deadline 123 |
| `$8C:9D4C` `font_shift_left_6` | 4,243 / 151 | 2,923 / 74 | NOT caught | bound, unproven; declined: deadline 151 |
| `$8C:CE2A` `script_spawn_room_enter_script` | 0 / 4 | 0 / 2 | C never ran | bound, unproven; declined: DB 4 |
| `$8C:D76B` `script_op_1b_write_tile_pair` | 5 / 2 | 41 / 2 | caught at key 420 on 01 | proven |
| `$8C:D7CC` `script_op_19_1d_write_temp_word` | -13 / 0 (31 left at a call) | -268 / 13 (275 left at a call) | caught at key 1500 on 01 | proven |
| `$8C:D7D4` `sub_8CD7D4` | -31 / 3 (62 left at a call) | -2,273 / 28 (2,313 left at a call) | caught at key 420 on 01 | proven |
| `$8C:D7DB` `sub_8CD7DB` | -1,463 / 19 (1,528 left at a call) | -111 / 0 (114 left at a call) | caught at key 1500 on 01 | proven |
| `$8C:D807` `sub_8CD807` | -1 / 0 (11 left at a call) | -10 / 0 (15 left at a call) | caught at key 2940 on 01 | proven |
| `$8C:D83E` `script_op_0c_set_flag` | -7 / 4 (27 left at a call) | -11 / 5 (20 left at a call) | caught at key 420 on 01 | proven |
| `$8C:DA0A` `script_op_51_text` | -14 / 0 (14 left at a call) | -32 / 2 (32 left at a call) | C never ran | bound, unproven; declined: deadline 2 |
| `$8C:DB67` `script_op_freeze_entity` | -6 / 0 (6 left at a call) | -3 / 0 (3 left at a call) | C never ran | bound, unproven |
| `$8C:DC74` `script_op_59_music_fade_out` | -2 / 0 (2 left at a call) | -7 / 0 (10 left at a call) | caught at key 10560 on 02 | proven |
| `$8C:DD33` `release_entity_reference` | -2 / 0 (2 left at a call) | -3 / 0 (3 left at a call) | C never ran | bound, unproven |
| `$8C:DD4B` `script_op_3d_attach_talk_script` | -8 / 1 (13 left at a call) | 1 / 0 | caught at key 3300 on 01 | proven |
| `$8C:DDCB` `script_op_5c_set_object_state` | -162 / 5 (162 left at a call) | -49 / 2 (49 left at a call) | C never ran | bound, unproven; declined: deadline 5 |
| `$8C:DEDF` `script_op_74_face_0` | -1 / 0 (2 left at a call) | -4 / 3 (8 left at a call) | caught at key 4740 on 01 | proven |
| `$8C:DEE9` `script_op_77_face_4` | -2 / 0 (2 left at a call) | -3 / 1 (13 left at a call) | caught at key 11580 on 02 | proven |
| `$8C:DEF5` `script_op_75_face_8` | -1 / 0 (1 left at a call) | -3 / 1 (14 left at a call) | caught at key 7560 on 02 | proven |
| `$8C:DF01` `script_op_76_face_12` | 2 / 0 | -1 / 1 (5 left at a call) | caught at key 2880 on 01 | proven |
| `$8C:E08E` `write_word_to_expression_address` | -40 / 1 (40 left at a call) | 0 / 0 | C never ran | bound, unproven; declined: deadline 1 |
| `$8C:E14F` `sub_8CE14F` | -10 / 1 (10 left at a call) | -52 / 0 (52 left at a call) | C never ran | bound, unproven; declined: deadline 1 |
| `$8C:E27B` `script_op_86_music_volume` | -66 / 1 (66 left at a call) | -1 / 0 (1 left at a call) | C never ran | bound, unproven; declined: deadline 1 |
| `$8C:E420` `add_entity_hp` | -4 / 0 (4 left at a call) | 0 / 0 | C never ran | bound, unproven |
| `$8C:E6CF` `script_op_9a_font` | -13 / 1 (13 left at a call) | 0 / 0 | C never ran | bound, unproven; declined: deadline 1 |
| `$8C:E81B` `configure_projectile_motion` | -605 / 19 (605 left at a call) | -1,245 / 51 (1,245 left at a call) | C never ran | bound, unproven; declined: deadline 19 |
| `$8D:A07F` `ring_menu_load_icon_palette_attributes` | 4 / 0 | 2 / 0 | caught at key 360 on 01 | proven |
| `$8D:B478` `sram_compute_checksum` | 0 / 8 | 0 / 4 | C never ran | bound, unproven; declined: DB 8 |
| `$8D:C905` `sram_verify_all_save_slots` | 0 / 2 | 0 / 1 | C never ran | bound, unproven; declined: DB 2 |
| `$8F:8710` `field_hud_weapon_stamina_gauge_vram_dma_upload` | 0 / 6 | 0 / 4 | C never ran | bound, unproven; declined: DB 6 |
| `$8F:9916` `waypoint_node_release` | 39 / 2 | 46 / 4 | caught at key 2700 on 01 | proven |
| `$8F:B094` `projectile_spawn_master` | -38 / 4 (38 left at a call) | -39 / 0 (39 left at a call) | C never ran | bound, unproven; declined: deadline 4 |
| `$8F:B458` `character_spawn_stream_vram` | -14 / 0 (14 left at a call) | -20 / 0 (20 left at a call) | C never ran | bound, unproven |
| `$8F:C17F` `combat_attacker_attribution_bind` | 2 / 1 | 5 / 0 | caught at key 2700 on 01 | proven |
| `$8F:DC34` `companion_dog_sniff_and_forage_timer_tick` | 0 / 7,209 | 0 / 22,078 | C never ran | bound, unproven; declined: deadline 7209 |
| `$8F:DF14` `sound_or_event_queue_init` | 11 / 0 | 6 / 1 | caught at key 360 on 01 | proven |
| `$90:835A` `animation_script_write_frame_duration` | 0 / 0 | 123 / 5 | caught at key 900 on 02 | proven |
| `$90:836C` `animation_script_store_scaled_duration` | 2,490 / 90 | 8,243 / 446 | caught at key 420 on 01 | proven |
| `$90:8453` `anim_op_reset` | 1,859 / 83 | 15,242 / 645 | caught at key 420 on 01 | proven |
| `$90:8495` `anim_op_clear_stamina` | 15 / 1 | 11 / 0 | caught at key 2760 on 01 | proven |
| `$90:885A` `animation_script_bind_palette_resource` | -9 / 3 (37 left at a call) | -38 / 7 (123 left at a call) | caught at key 1680 on 01 | proven |
| `$90:8BBE` `animation_script_loop_counter_branch` | 0 / 0 | 29 / 1 | caught at key 12540 on 02 | proven |
| `$90:9A81` `screen_shake_init_light_profile` | 0 / 9 | 0 / 5 | C never ran | bound, unproven; declined: DB 9 |
| `$90:9A98` `screen_shake_sync_window_coordinates` | 6,938 / 290 | 15,623 / 660 | caught at key 420 on 01 | proven |
| `$90:9B3B` `screen_shake_init_medium_profile` | 0 / 2 | 0 / 2 | C never ran | bound, unproven; declined: DB 2 |
| `$90:CBB3` `reload_families_when_a_script_changes_map_palett` | 0 / 7,209 | 0 / 22,078 | C never ran | bound, unproven; declined: DB 7209 |
| `$90:CC1A` `tile_family_animation_reset_and_init` | 0 / 11 | 0 / 7 | C never ran | bound, unproven; declined: DB 11 |
| `$90:CD5C` `entity_alloc_and_assign_sprite_palette` | 19 / 8 (42 left at a call) | 55 / 21 (84 left at a call) | caught at key 2580 on 01 | proven |
| `$90:CF3A` `load_sprite_palette` | -72 / 0 (72 left at a call) | -61 / 2 (61 left at a call) | C never ran | bound, unproven; declined: deadline 2 |
| `$90:D6C4` `projectile_cluster_set_profile_zero` | 2 / 0 | 4 / 0 | caught at key 2820 on 01 | proven |
| `$90:D6D2` `projectile_cluster_set_profile_half_max` | 2 / 0 | 3 / 1 | caught at key 2760 on 01 | proven |
| `$90:D6E3` `projectile_cluster_set_rate_negative_16` | 2 / 0 | 4 / 0 | caught at key 2760 on 01 | proven |
| `$90:D7CB` `alchemy_projectile_slot_array_clear` | 11 / 0 | 7 / 0 | caught at key 3240 on 01 | proven |
| `$90:DC21` `projectile_entity_slot_link_init` | 11 / 0 | 5 / 2 | caught at key 360 on 01 | proven |
| `$91:9795` `alchemy_all_slots_clear` | 0 / 11 | 0 / 7 | C never ran | bound, unproven; declined: DB 11 |
| `$91:BB95` `entities_active_list_dirty_refresh` | 0 / 7,209 | 0 / 22,078 | C never ran | bound, unproven; declined: DB 7209 |

Found and fixed while binding them (2026-12-05, [bugs-and-todos.md](bugs-and-todos.md) §2): host `ROM16` on a WRAM mirror
(`physical_damage_into_pending_0x76`), `TDC` as 0 and DB-relative reads as bank `$7E`
(`companion_idle_sniff_and_scratch_random_dice_roll`), S low at the RTL after a push and a call (the helper), unknown pushes
(`sub_8CD7DB`, the companion routine: `SOE_PUSH`), N and Z after a final `PLB` (`load_sprite_palette`), and the cost walk
charging indexed operands at their base address (an `LDA $0002,y` into ROM charged as WRAM). Parked:
`companion_dog_sniff_and_forage_timer_tick` (one dead stack byte at `$1FDD` from NMI 1711 with its measured bound).
Refused by the generator through a C dependency or `STP`: `companion_waypoint_raycast_probe`,
`entity_linked_list_validate_entity`, `entity_freeze_immobilize`, `sub_9087DF`, `sub_909A58`, `sprite_tile_vram_dma_enqueue`.

### All 321 manifest rows (2026-12-06): every row bound, 248 run as C, replays in sync

everscript-vscode 0.502.1's manifest: 321 rows, no blocker. All of them are bound: 19 by a hand-written helper, the
other **302 generic rows** in `recomp/bindings.txt` (`tools/bindings.mts` refuses a name that has a hand `hle` line).
With all of them on: **ctest 9/9** (01 and 02, plain and widescreen), **replay 01 in sync with MesenCE itself** (8592
keys), no row past its bound (`run-stats.mts --stats` on 01 and 02). Mutation controls (`bindings-proof.mts mutate`)
were not run for the new rows: they are "bound, in sync, unproven".

Which rows ran their C on 01 or 02 (`SOE_HLE_STATS`; a C run counts both "in C" and "across a refresh stop"):

| | Rows | |
|---|---|---|
| C ran | 248 | 200 before this pass |
| parked, to diagnose (`bound=999999`, the note names the key) | 12 | each breaks 01 or 02 when admitted: `companion_dog_sniff_and_forage_timer_tick`, `spc700_ipl_stream_uploader` (01: 360), `apu_wait_ready_timeout` (420), `memory_block_copy_indirect_words` (1740), `load_up_to_7_tile_families_from_map_palette` (2520), `entity_collision_check` (2880), `entity_linked_list_validate_entity` (3240), `sub_8FAB0B` (3300), `calc_visible_tilemap_bounds_from_scroll` (3900), `dialogue_window_arrow_cursor_draw` (6360); 02: `room_tilemap_camera_scroll_seam_update` (840), `companion_waypoint_raycast_probe` (13800) |
| parked, not measurable here | 26 | loops that 01/02 never run to the end in C: always declined by the DB gate or left to the ROM at a call, or never entered |
| declined by the DB gate on every entry | 12 | `wdb` rows the game enters with DB `$80`: `cuttable_grass_drain_pending_swaps`, `palette_family_reload_queue_process`, `cgram_animated_palette_timer_tick_and_step`, `sprite_tile_vram_dma_enqueue`, `sub_8CA58A`, `sub_909A58`, ... (their C would need to follow `r->db` through every operand) |
| never entered on 01 or 02 | 4 | `sub_90D342`, `apu_send_sfx_command`, `sub_8EAD67`, `mode7_flight_sprite_render` |

Bounds: 41 parked loops got `bound=` from `SOE_HLE_MEASURE` (1.5 x the longest path on 01 + 02, the run count in the
note); three rows ran past their bound in the exact replays and were raised (`oam_finalize_and_blank_unused`: measure
mode saw 2898 clocks, the exact run 7944). Seven rows lost the DB gate through everscript-vscode's new manifest rule
(a routine that sets its own DB at the entry and gives it back only before its return: `ownDb`).

Fixed on the way (bugs-and-todos.md §2, 2026-12-06): four gaps of the cost walk (`soe_cost.c`) and C faults in eight
routines (everscript-vscode 0.502.1). Open: the measure probe (`SOE_HLE_MEASURE=1`, all rows) runs replay 01 into
data at `$90:BB80` (`interp_cap`) after key ~7600; it takes rows from both halves of the parked set, no single row
alone; the exact replays never do it.

Next: diagnose the 12 parked rows (`SOE_HLE_ONLY=<row>`, compare against MesenCE for the bytes, `SOE_HLE_LOG=1`), a
replay that reaches the 26 unmeasured ones (shops, menus, saves, Mode 7), `bindings-proof.mts mutate` on 01 and 02.

### Local replays (2026-12-08): four wrong rows fixed, 290 of 302 run as C

Replays 01 and 02 reach no ring menu, alchemy or raptor fight. The local recordings `i05-flowers-from-state`,
`i06-flowers-raptors` and `i07-alchemy-boy-dog-from-state` (`tools/compare/replays/local/`, not committed) got MesenCE
references (`compare.mts mesen --record tests/recorded/local/<name>.crc`, CRCs only, not committed), so
`bindings-proof.mts bisect --replay local/<name>` works on them. With no generic row each is identical to MesenCE to its
end; with all rows four broke them (bugs-and-todos.md §2): `sub_8EAD67`, `alchemy_all_slots_frame_tick`,
`combat_attacker_attribution_bind`, `entity_anim_set_walk`. After the fixes (everscript-vscode 0.530.0 and the glue's
`return_paired`): **i05, i06 and i07 identical to MesenCE with all 302 rows**, ctest 9/9, native 99.87 % on 01, 99.88 % on 02.
`i08-mode7-from-state` differs at key 60 with no binding at all: no proof there.

Rows whose C ran (`SOE_HLE_STATS`, a run left to the ROM at a call or at a non-local return included): **290 of 302**
over 01, 02, i05, i06 and i07 (288 on 01 + 02). `sub_8EAD67` ran 19 times on i07, `mode7_flight_sprite_render` on i05-i07.
The 12 that never do:

| Why | Rows |
|---|---|
| DB gate: SRAM reads under DB `$30`, a ring buffer under DB `$8E` | `sram_compute_checksum`, `sub_8DB481` (9,780 entries), `sram_verify_all_save_slots`, `sub_9099CE` (289) |
| parked (`bound=999999`) | `spc700_ipl_stream_uploader`, `apu_wait_ready_timeout` (01: 360 and 420; the latter's carry fixed in 0.530.0, not re-tried), `sub_80B151`, `format_32bit_integer_to_decimal_ascii` (entered on 05-07: measure saw 238 clocks) |
| longer than a frame between calls | `window_tilemap_buffer_init` (407,660 clocks of DMA loop before its first call) |
| never entered on any replay | `sub_90D342`, `sub_8E9B16`, `anim_select_attack_tier3` (once on `04-complete-run`, which leaves the route) |

### Every recorded routine in C (2026-12-24): 1,128 generic rows

Branch `c-bindings` here and in everscript-vscode (its `docs/recomp/c-strategy.md` §2: the count, and why most of this C is generated). Each of the
1,448 routines the game was recorded running is bound or a piece of a bound one, but for the first five instructions of `reset_handler`, which run in
emulation mode. The routines behind a mod's helper (sleep, aggro, spawn, the field tick, the run step, the start of an animation) run as C too while
the mod has nothing to say (`hook` in `recomp/bindings.txt`); with the widescreen mode's "whole room alive" on, the field tick and the spawner stay ROM code.

Measured on the small pack (`-DSOE_INTERPRETER_ONLY=ON`), every row on:

| Replay | Compared with | Result |
|---|---|---|
| 01, 02 (recorded, widescreen) | MesenCE's stored values, every 60th NMI | in sync to the end (8,592 and 23,756) |
| 03 (75,966 NMIs, to Magmar) | this build with every generic row off (`SOE_HLE_ONLY=none`), every 60th NMI | in sync, 1,267 keys |
| 04 (311,007 NMIs) | the same | in sync, 5,184 keys |

**Against MesenCE's own records, merged into `develop` (2026-12-25), every key, the picture with `--fade`:**

| Build | Replay | Memories | Result |
|---|---|---|---|
| small | 03 | WRAM, VRAM, CGRAM, OAM, picture, ARAM, S-DSP, sound | in sync, 75,966 keys |
| small | 04 | the same and SRAM | in sync, 311,006 keys |
| small | i05, i06, i07, i08 | as 03 | in sync, 8,434, 4,683, 4,446 and 2,715 keys |
| native, seeds imported and regenerated | i07 (alchemy), i08 (Mode 7) | as 03 | in sync to the end |
| native | 01, 02 recorded and interpreted | WRAM, VRAM, CGRAM, OAM, every 60th NMI | in sync to the end |

03 and 04 did not run on the native build.

**Each row by itself** (`tools/compare/probes/bind-check.mts`, [testing.md](testing.md)): the C against the ROM's code from up to 12 entry states and 7
random variants of each, registers, WRAM, video memory and master clock.

| | Equal | Of | What differs |
|---|---:|---:|---|
| States as recorded (714 rows from their own, the others from similar routines') | 10,021 | 10,036 | ten where the C did not come back in the check's time (music uploads that talk to the sound CPU, the reset), five where a borrowed state sends a script or a menu handler into garbage |
| Random variants | 63,159 | 63,294 | garbage pointers: a decompressor that writes over its own input, a script that pops an empty stack |
| Master clock of the equal ones | 73,115 | 73,174 | random variants whose pointer runs from one memory region into the next, or whose HDMA starts inside the routine |

No row differs in a state recorded for it, the music rows' missing returns apart. 34 rows could not be compared: they wait for the sound CPU, never return (main loop, room loop), or no
borrowed state gets them through.

**On the replays:** 707 of the 1,128 rows ran as C on 01-04. 15 were entered there and never got the time before a stop: `field_hud_weapon_stamina_gauge_vram_dma_upload`, `apu_command_handshake`, `sub_8FC7C4`, `vram_high_byte_dma_stream_ch5`, `vram_dma_channel_5_upload_16kb`, `entity_move_step_west`, `enable_nmi_and_enter_frame_loop`, `vram_dma_upload_tile_plane_0`, `fade_audio_and_video_to_black_sync`, `upload_sound_driver_mirror_cc8000`, `target_list_builders`, `dialogue_glyph_decode_and_width_lookup`, `ring_menu_equip_item_and_confirm`, `palette_steal_slot_4_free_entities`, `alchemy_effect_spawn_child_particle`.
406 rows no replay enters on its own (many run inside another row's C); the check has compared 386 of them. **Neither run nor compared:**
20 rows: `mode7_flight_waypoint_path_step`, `upload_sound_driver_mirror_cc8000`, `pause_menu_window_init`, `sub_8CC16C`, `script_read_call_arguments`, `script_op_af_call_with_args`, `script_op_b0_call_global_with_args`, `script_op_b3_call_back_far_with_args`, `script_op_b4_start_thread_with_args`, `load_saved_game`, `save_menu_load_game_select_loop`, `shop_item_sale_price_and_balance_refresh`, `shop_ingredient_purchase_price_and_balance_refresh`, `entity_animation_sprite_direction_and_offset_init`, `animation_script_read_hitbox_offsets`, `alchemy_vfx_particle_orbital_motion_tick`, `spell_projectile_oam_sprite_render`, `indirect_action_vector_dispatch_with_lock`, `indirect_action_vector_dispatch_and_free`, `collision_tilemap_spatial_raycast_and_barrier_test`.

"Ran as C" is not "ran to its end in C": a row that calls ROM code or another row hands over when the slice ends inside the call, and the ROM code
finishes it. `per_frame_field_tick` starts as C in 95 % of the frames and never ends as C, because the frame's NMI comes inside it. A mutation run per row is not done.

### Two batches on real states, and the four parked rows (2026-12-24): 416 generic rows

Branch `c-bindings` here and in everscript-vscode (from 0.611.1). 83 new routines and the four rows parked on 2026-12-23. All measured on
the small pack (`-DSOE_INTERPRETER_ONLY=ON`, `out/build-small`), all 416 rows on, no row parked:

| Replay | Compared with | Result |
|---|---|---|
| 01, 02 (recorded, widescreen) | MesenCE's stored values, every 60th NMI | in sync to the end (8,592 and 23,756) |
| 03 (75,966 NMIs, to Magmar) | this build with every generic row off (`SOE_HLE_ONLY=none`), every 60th NMI | in sync, 1,267 keys |
| 04 (311,007 NMIs, the South Jungle) | the same | in sync, 5,184 keys |

The run without the C is not MesenCE. It equals MesenCE's stored values on 01; for 03 and 04 the proof is "C = ROM code here", and MesenCE's
own comparison of this build is still to be run (no MesenCE on that machine).

**Each routine:** G1 on its real entry states (up to 48; rare routines have 1 to 7; captured from 01, 02 and 04, `capture-states.mts`) and on
random ones, and walk-check, all pass; `freeze_dog` has no state on any replay. **Never entered as C:** the eight new rows with a dash in every column, and
`sub_90D342`, `sub_8E9B16`, `anim_select_attack_tier3`, `sub_9099CE`, `sub_909A58`, `sub_90D31E`, `spell_projectile_boundary_reflection_physics`,
`hdma_vertical_scanline_table_interpolate`. `multiply_angle_components_8bit` and `unfreeze_characters` run inside their callers' C now.

Counts: runs that finished in C, in brackets those that left at a call. Mutation: on 02. A dash there: no run finished in C on 02, so
only 03 and 04 show the row, where no mutation was run.

| Row | Entry | 01 | 02 | 03 | 04 | Mutation |
|---|---|---:|---:|---:|---:|---|
| `trig_sine_fixed_point_scale` | `$80:AD28` | – | 38 | 24 | 36 | key 19740 |
| `mode7_camera_altitude_matrix_parameters_set` | `$80:C308` | – | – | – | – | – |
| `mode7_camera_altitude_zoom_perspective_calc` | `$80:C35E` | – | 512 | 509 | 511 | key 19740 |
| `calc_quadratic_attenuation_from_timer` | `$80:C3E2` | – | 511 | 508 | 510 | key 19740 |
| `apu_fade_volume_step_from_scene_timer` | `$80:C40A` | – | 0 (+512) | 0 (+509) | 0 (+511) | – |
| `ppu_fade_brightness_step_from_scene_timer` | `$80:C450` | – | 512 | 509 | 511 | key 19740 |
| `camera_accumulate_fractional_subpixel_scroll` | `$80:C48D` | – | 1,020 | 1,017 | 1,019 | key 19740 |
| `camera_scroll_velocity_friction_damp` | `$80:CE72` | – | 502 | 498 | 96 | not caught |
| `mode7_camera_matrix_projection_update` | `$80:CFA9` | – | 491 | 493 | 492 | key 19860 |
| `hide_window_frame_sprites` | `$80:D763` | – | 497 | 497 | 496 | not caught |
| `calc_screen_rotation_sin_cos` | `$80:DAA6` | – | 17 | 18 | 16 | not caught |
| `calc_rotated_velocity_vector` | `$80:DACC` | – | 17 | 18 | 16 | not caught |
| `mode7_flight_speed_inertia_friction_step` | `$80:DB36` | – | – | – | – | – |
| `sign_extend_camera_delta_vector` | `$80:DB8D` | – | – | – | – | – |
| `apply_rotated_camera_translation_step` | `$80:DB04` | – | 17 | 18 | 16 | not caught |
| `camera_rotated_pan_step` | `$80:DA9A` | – | 496 | 492 | 496 | not caught |
| `mode7_flight_speed_and_altitude_throttle_update` | `$80:DBB3` | – | 509 | 497 | 503 | key 19740 |
| `fade_brightness_step_towards_target` | `$80:DE96` | – | 487 | 495 | 495 | key 19740 |
| `mode7_flight_compass_needle_smooth_tracking_step` | `$80:DEC4` | – | 500 | 497 | 499 | key 19740 |
| `dialogue_text_dte_mte_decoder` | `$8C:CD84` | – | 42 | 33 | 37 | key 900 |
| `method_0x03_lzss_window` | `$8C:98C9` | 5 (+23) | 4 (+16) | 5 (+21) | 82 (+24) | key 3240 |
| `string_length_count_null_terminated` | `$80:B15A` | – | 1 | 13 | 65 | not caught |
| `ppu_reset_bg3_scroll_and_shadows` | `$80:BE09` | – | 1 | 1 | 1 | key 19560 |
| `cgram_palette_dma_upload_512_bytes` | `$80:C17F` | – | 1 | 1 | 1 | not caught |
| `mode7_aircraft_banking_roll_matrix_calc` | `$80:D8AA` | – | 494 | 498 | 494 | key 19800 |
| `vram_high_byte_dma_stream_ch5` | `$80:DD1C` | – | – | – | – | – |
| `vram_dma_channel_5_upload_16kb` | `$80:DD47` | – | 1 | 1 | 1 | – |
| `scene_transition_enqueue_vram_tile_block` | `$80:E0D9` | – | 1 | 1 | 1 | key 19560 |
| `count_quest_progress_flags` | `$8C:C3F8` | – | – | 11 | 400 | – |
| `sum_collected_chest_flags_tally` | `$8C:C41B` | – | – | 12 | 398 | – |
| `cutscene_script_enqueue` | `$8C:C521` | – | 2 | 1 | 3 | key 17400 |
| `script_thread_wake_busy_bits` | `$8C:D04A` | 1,156 (+22) | 1,467 (+40) | 1,432 (+40) | 1,666 (+45) | not caught |
| `script_thread_wake_camera_still` | `$8C:D065` | – | 761 (+22) | 762 (+23) | 756 (+23) | key 420 |
| `script_thread_wake_bytes_match` | `$8C:D086` | 0 (+1) | 12 (+1) | 12 (+1) | 12 (+1) | not caught |
| `script_op_ad_write_temp_tile_pair` | `$8C:D752` | – | 6 | 6 | 6 | key 6720 |
| `script_op_0d_set_temp_flag` | `$8C:D82E` | – | 0 (+10) | 0 (+10) | 0 (+9) | – |
| `unfreeze_boy` | `$8C:DAC5` | – | 2 (+1) | 2 | 3 (+1) | key 16920 |
| `unfreeze_boy_and_dog` | `$8C:DACF` | – | 0 (+1) | 0 (+1) | 0 (+3) | – |
| `freeze_boy` | `$8C:DB1B` | – | 2 (+1) | 1 (+1) | 3 (+1) | not caught |
| `freeze_dog` | `$8C:DB20` | – | – | – | – | – |
| `script_op_58_music_fade_in` | `$8C:DC87` | – | 0 (+11) | 0 (+11) | 0 (+12) | – |
| `ring_menu_draw_title_header_marker` | `$8D:A099` | – | – | 637 (+1) | 13,566 (+2) | – |
| `ring_menu_draw_cursor_arrow_prompt` | `$8D:A0B6` | – | – | 637 (+1) | 13,561 (+4) | – |
| `alchemy_target_cursor_draw` | `$8D:B1B5` | – | – | 14,197 (+3) | 9,856 (+11) | – |
| `calc_equipped_armor_defense` | `$8E:99D2` | – | – | 11 | 398 | – |
| `ring_alchemy_build` | `$8E:9B3A` | – | – | 12 | 401 | – |
| `combat_kill_milestone_event_trigger` | `$8F:97C0` | – | – | – | 8 | – |
| `entity_add_pending_damage_or_status_proc` | `$8F:C143` | – | – | – | 7 | – |
| `entity_move_sub_velocity_f46` | `$8F:C379` | – | 3 | 55 | 175 | key 17340 |
| `entity_move_add_velocity_f46` | `$8F:C387` | – | – | 29 | 314 | – |
| `entity_move_step_north` | `$8F:C3BA` | – | 2 | 1 | 2 | key 17340 |
| `entity_move_step_east` | `$8F:C3C9` | – | – | – | 13 | – |
| `entity_move_step_south` | `$8F:C3D8` | – | – | – | 253 | – |
| `entity_move_step_west` | `$8F:C3E7` | – | – | – | – | – |
| `spell_hit_target_bounding_box_test` | `$8F:C84C` | – | – | – | 158 | – |
| `anim_record_draw_sprite_to_oam_fast` | `$90:81C0` | – | 1,206 (+6) | 31,308 (+41) | 224,866 (+126) | key 19740 |
| `animation_script_inc_duration_if_elevation` | `$90:86C3` | – | 16 | 166 | 107 | not caught |
| `animation_script_write_record_word` | `$90:8B00` | – | 2 | 2 | 2 | key 12540 |
| `animation_script_clear_two_record_words` | `$90:8B6C` | – | 2 | 2 | 15 | key 17940 |
| `animation_script_branch_if_entity_active` | `$90:8C09` | – | 3 | 30 | 34 | key 14100 |
| `animation_script_rotate_flag_into_zero` | `$90:8C75` | – | – | – | 1 | – |
| `camera_center_and_clamp` | `$90:94AB` | 0 (+18) | 0 (+16) | 0 (+15) | 0 (+18) | – |
| `screen_shake_start` | `$90:9897` | – | 1 | 1 | 1 | key 13200 |
| `entities_sync_palette_slots_and_refresh_chr` | `$90:CC69` | – | – | 10 | 406 | – |
| `entities_apply_menu_dimming_palette` | `$90:CCB5` | – | – | 12 | 399 | – |
| `palette_staging_buffer_flags_clear_direct` | `$90:CCEC` | – | – | 61 | 103 | – |
| `entity_apply_palette_slot` | `$90:CDDC` | – | – | – | 0 (+5) | – |
| `palette_slot_assign_to_entity` | `$90:CE15` | – | – | – | 1 | – |
| `palette_cache_bind_slot_6` | `$90:CE78` | – | 1 (+1) | 1 (+1) | 2 (+3) | key 18180 |
| `entity_restore_stolen_palette_slot_4` | `$90:CED6` | – | – | – | 2 | – |
| `dim_cgram_palette_buffer_by_half` | `$90:CFF0` | – | – | 12 | 400 | – |
| `projectile_cluster_clear_slot` | `$90:D743` | – | – | – | 4 | – |
| `alchemy_effect_slot_set_timer` | `$91:973E` | – | – | – | – | – |
| `alloc_anim_alchemy_slot` | `$91:9759` | – | – | – | – | – |
| `alchemy_effect_check_entity_flag_100` | `$91:99D8` | – | – | – | 1 | – |
| `alchemy_effect_slot_deactivate` | `$91:9B5C` | – | – | – | 1 | – |
| `alchemy_effect_write_offset_word` | `$91:9C1A` | – | – | – | 2 | – |
| `alchemy_effect_set_flag_1000_targets` | `$91:9E48` | – | – | – | 1 | – |
| `alchemy_effect_clear_flag_1000_targets` | `$91:9EA2` | – | – | – | 1 | – |
| `alchemy_particle_step_or_expire_on_inidisp` | `$91:9F7D` | – | – | – | 60 | – |
| `alchemy_cleanse_party_status_flags` | `$91:AC58` | – | – | – | 1 | – |
| `entity_status_collect_active_proc_bitmask` | `$91:ACBD` | – | – | – | 7 | – |
| `alchemy_vfx_clear_palette_reservation` | `$91:C64A` | – | – | – | 1 | – |
| `effect_sprite_draw` | `$90:D749` | 0 (+153) | 0 (+232) | 4 (+2,596) | 8 (+3,902) | – |
| `dialogue_queue_tick` | `$8C:C436` | 6,871 | 21,148 (+4) | 50,308 (+2) | 183,010 (+5) | key 17400 |
| `raster_irq_timer_poll_countdown` | `$90:A41C` | 6,710 (+182) | 20,993 (+243) | 50,088 (+235) | 183,303 (+246) | not caught |
| `combat_player_charge_attack_gauge_tick` | `$8F:946B` | 4,062 (+13) | 13,452 (+12) | 31,696 (+12) | 148,362 (+17) | not caught |

C share on the small pack: 01 66.17 → 69.89 %, 02 64.32 → 68.25 %, nearly all of it from the loop fix (bugs-and-todos.md §2), not from the new
rows: they are small or run rarely. Hand-overs at a call fell from 110,698 to 65,957 on 01 and from 333,566 to 179,879 on 02.

`companion_follow_step_task` still runs past its bound (138,970; 190,434 clocks on 04): a bound that covers it would almost never fit a
slice. It needs `SOE_AT_LOOP` in its C. `oam_finalize_and_blank_unused` and `entity_shadow_oam_sprite_render` did so on 04 too; their
bounds are now 1.5x the longest path there.

### Field effects, particles, camera cull, tilemap scroll and HDMA (2026-12-23): 329 generic rows

everscript-vscode 0.611.0. Twelve new generic rows bound (`recomp/bindings.txt`), with four parked for later
(`effect_sprite_draw`, `dialogue_queue_tick`, `raster_irq_timer_poll_countdown`, `combat_player_charge_attack_gauge_tick`; bound 2026-12-24, above).
Renamed four existing bindings to match the knowledge base (`play_sound`, `unfreeze_characters`, `freeze_characters`, `ring_close`).

| Row | Entry | Bound | Mutation (01, else 02) |
|---|---|---:|---|
| `particle_emitter_check_priority_and_enqueue` | `$8F:A774` | 10,000 | caught at key 420 (6,181 runs in C on 01; 21,987 on 02) |
| `entity_child_reposition` | `$8F:A7D3` | 20,000 | caught at key 420 (4,046 runs in C on 01; 5,239 on 02) |
| `field_ambient_animation_and_screen_effects_tick` | `$8F:9535` | 45,000 | caught at key 2760 on 01 (6,846 runs; key 17580 on 02, 21,140 runs) |
| `room_tilemap_bg1_h_scroll_matrix_stream` | `$90:9BA7` | 3,200 | not on 01; caught at key 900 on 02 (207 runs in C) |
| `hblank_scanline_window_bounds_type_a` | `$90:9B75` | 4,080 | not on 01; caught at key 840 on 02 (5,604 runs in C) |
| `multiply_angle_components_8bit` | `$80:ACF5` | 2,000 | not on 01; caught at key 19740 on 02 (1,957 runs in C) |
| `script_thread_wake_timer` | `$8C:D037` | 10,000 | not caught (3,311 runs in C on 01; 9,186 on 02) |
| `camera_frustum_cull_test` | `$90:9545` | 1,120 | not on 01; not caught on 02 (5,552 runs in C) |
| `map_palette_change_and_cgram_reload_enqueue` | `$90:D481` | 50,000 | not caught (1,396 runs in C on 01; 17,952 on 02) |
| `spell_projectile_boundary_reflection_physics` | `$91:C0BA` | 20,000 | C never ran on 01 or 02 |
| `hdma_vertical_scanline_table_interpolate` | `$91:C3A4` | 40,000 | C never ran on 01 or 02 |
| `entity_set_flag_0800_target_lock` | `$8F:9C15` | 20,000 | C never ran on 01 or 02 |

All 15 ctest targets pass (replays 01 and 02 in sync, plain and widescreen, plus interpreted). Shares: C 65.09 % / native
99.85 % on 01 (126.8 M instructions); C 62.80 % / native 99.83 % on 02 (351.0 M instructions).

### The follower, the camera, the projectiles, the HUD (2026-12-09): 317 rows

everscript-vscode 0.548.0. Ten rows (longest stretch on 01 by `SOE_HLE_MEASURE`, bound x1.5):

| Row | Entry | Bound | Mutation (01, else 02) |
|---|---|---:|---|
| `companion_follow_step_task` | `$8F:9AC6` | 138,970 | C never ran whole (hands over at a ROM call on every run) |
| `companion_neighbor_cell_collision_test` | `$8F:9EC3` | 6,520 | caught at key 420 |
| `entity_screen_tile_projection` | `$90:9561` | 6,100 | caught at key 3600 |
| `projectile_pool_update` | `$90:DE5E` | 1,720 | not on 01; caught at key 12240 on 02 |
| `hud_compass_needle_update` | `$90:98FA` | 46,820 | caught at key 420 |
| `entity_shadow_oam_sprite_render` | `$90:DB9E` | 2,150 | not caught on 01 or 02 (no projectile on screen) |
| `camera_viewport_overworld_scroll_and_clamp` | `$90:9E93` | 4,430 | caught at key 420 |
| `companion_waypoint_prune_and_steer` | `$8F:9C24` | 9,900 | caught at key 3900 |
| `companion_dog_ingredient_dig_find_trigger` | `$8F:DCD0` | 1,910 | caught at key 420 |
| `field_cutscene_dialogue_sound_cleanup` | `$8F:89A3` | 1,360 | not caught on 01 or 02 (the HUD step writes the same values every frame) |

`entity_screen_tile_projection` first desynced 01 at key 3900 (02 at 10740) with G1 and the walk check clean: a timing
drift of 8 clocks a call. `LDA $68; ADC $97D5,x; TAY; LDA $0000,y` reads bank `$90`'s ROM (FastROM), but the walk had
forgotten A at the ADC, so Y was unknown and the read was priced at the base `$90:0000` (the WRAM mirror, 8 clocks a
byte). Found by matching the native and all-interpreted instruction streams by PC and printing where the clock offset
changes for good (the RNG hook and the NMI's refresh blips part the plain `clock-trace.mts`). Fix: `SOE_LOAD` at an ALU
instruction (ORA AND EOR ADC SBC) now names the value A holds after it (src/soe_cost.c), and the C names the four ADCs.
01 and 02 in sync with all ten. C share 61.90 → 75.35 % (01), native 99.91 %.

### The entity pass and the follower (2026-12-08): 307 rows

everscript-vscode 0.544.0. `entity_physics_and_gravity_tick` (`$8F:AFAE`, bound 12,300, `SOE_AT_LOOP` at the entity
loop `$AFDF`), `entity_gravity_and_ground_contact_tick` (`$8F:CC1E`, bound 3,040) and
`companion_breadcrumb_advance_step` (`$8F:9967`, bound 6,900, `SOE_AT_LOOP` at its head: a run was 47,686 clocks before,
4,556 a pass after). `dog_foraging_ingredient_node_spawn_dice_roll` (`$8F:DDBB`) has C but stays the hand hook
`HleSpawner` (widescreen); the entity pass calls it through the ROM so the hook runs. The walk learned the
`JMP ($CBE0,x)` tail (src/soe_cost.c, `soe_cost_call` op `$7C`: the table entry must match the C's target).
`anim_vm_tick` bound 400 → 660 (434 measured on 01). 01 and 02 in sync; mutation caught at key 420 for the
breadcrumb and the tick; the entity pass always hands over at a ROM call ("C never ran" whole). C share 59.77 → 61.90 %
(01).

### The sprite assembler (2026-12-08): 304 rows

`direct_sprite_draw_oam` (`$80:9033`) and `oam_meta_sprite_assembler_with_clipping` (`$80:9040`): one C for both
entries and the six pieces the knowledge base names between `$9033` and `$9478` (box test, clipped and unclipped
chunk loops, both tile caches), everscript-vscode 0.541.0. Bound 3,300 a chunk (`SOE_AT_LOOP` at `$910E` / `$930A`;
longest pass 2,178 clocks on 01), DB gate always true (DB is set to `$7E` before any DB access). The walk needed one
addition: `SOE_LOAD(pc, value)` names a load the C read, so an 8-bit index from memory is known at its page cross
(`LDY $7D51,x; SEP #$30; LDX $96A5,y`; src/soe_cost.c). 01 and 02 in sync with all 304 rows; mutation caught at key
1500 and 420. On 01: 4,872 + 7,119 runs whole in C, 1,888 + 11,602 left to the ROM at an allocator call (the
allocator meets the deadline), 279 declined at a deadline. C share 58.49 → 59.77 % (01), 53.49 → 54.69 % (02).

### Loops bound per pass (2026-12-08): 294 of 302 run as C

`SOE_AT_LOOP(pc, r)` (everscript-vscode 0.532.0, glue `soe_at_loop`) ends a walk segment at a loop head: the bound is
per pass, and when a pass no longer fits the deadline the ROM resumes the loop at that head with the C's registers.
Four rows left the parked list: `apu_wait_ready_timeout` (bound 400 a poll, longest 268),
`spc700_ipl_stream_uploader` (bound 2,310 a wait, longest 1,540; rewritten with the asm's registers at its five APU
waits, everscript-vscode 0.533.0; it failed replay 01 at key 360 when parked), `window_tilemap_buffer_init`
(bound 1,850 a glyph row, longest 1,228; its C rewritten from the asm: the whole `XBA; ORA` factors, the carry into
`$04`, 65,536 rows for a count of 0) and `format_32bit_integer_to_decimal_ascii` (bound 360, longest 238, entered on
i05-i07 only). 01, 02, i05, i06 and i07 identical to MesenCE with all rows. `window_tilemap_buffer_init` runs 154 times on 01.
Left: the 4 DB-gated rows, `sub_80B151` (always a non-paired return) and the 3 never entered.

### DB gates in the C (2026-12-08): 298 of 302 run as C

A row the manifest gates on DB may declare `SOE_DB_GATE(name)` in its C (everscript-vscode 0.534.0): its own check, at
the entry, that its DB-relative accesses stay in WRAM, ROM or save RAM. `tools/bindings.mts` lists those rows in
`SOE_DB_GATES` (soe_leaves.inc); `hle_leaf` asks the gate before declining on DB, and `soe_bus` serves save RAM
(`$20-$3F/$A0-$BF:$6000-$7FFF` over `g_sram`). The four DB-gated rows run: `sram_compute_checksum`, `sub_8DB481`,
`sram_verify_all_save_slots` (bound 1,125 a pass of the checksum loop, `SOE_AT_LOOP` at `$B481`; one verify was 439,374
clocks) and `sub_9099CE` (bound 10,020). `leave_by_rom_return` now ends the segment it charges, so a run that returns
through the ROM's own RTL has its length measured and checked against the bound ("PAST ITS BOUND").
01, 02, i05, i06, i07 identical to MesenCE with all rows. Then `sub_80B151` (strcpy's copy loop, entered at `$B151`;
everscript-vscode 0.536.0: `SOE_AT_LOOP` at `$B150`, bound 200 a character) runs on 07: rows whose C ran,
**299 of 302**. Left: `sub_90D342`, `sub_8E9B16`, `anim_select_attack_tier3`, which no replay enters (a recording
that reaches them is the next step; `04-complete-run` reaches the last once but leaves the route).

## What it took

**In snesrecomp** (branches `spc-access-cycles`, `ppu-render-reads`, `aot-bus-exact` and `aot-resume`, each on the one before;
without them interpreted parts at 319 and native at NMI 1):

| Change | Why | Details |
|---|---|---|
| SPC700 port accesses on their own cycle, APU on the master clock | sound-driver handshakes took one poll more or less | [apu-port-handshake.md](imperfections/apu-port-handshake.md), [port-word-writes.md](imperfections/port-word-writes.md) |
| S-DSP per clock, SPC timers on their cycle | the driver reads ENDX/ENVX in tight loops | [dsp-timing.md](imperfections/dsp-timing.md) |
| DMA start/end alignment | NMI recognition after `$420B` | [dma-overhead.md](imperfections/dma-overhead.md) |
| H/V latch (`$2137`, `$213C/D`) and OAM/CGRAM reads during rendering | the attract demo's RNG seed reads them with the display on | [hv-counter-latch.md](imperfections/hv-counter-latch.md) |
| Bus-exact compiled code (`SNESRECOMP_EXACT_BUS=1`, which our `tools/regen.sh` sets) | compiled code was billed at code speed and checked the deadline once per block | [compiled-cycle-charges.md](imperfections/compiled-cycle-charges.md) |
| Compiled resume (`aot-resume`, `SNESRECOMP_AOT_RESUME=1`) | native share; with it, the beam, word-access and open-bus fixes | above, `docs/bugs-and-todos.md` §2 |
| Compiled RTI goes on at the popped PC under the scheduler; no `$4212` polling tick for bus-exact code | the NMI handler compiled | `docs/bugs-and-todos.md` §2 |

**In our frame driver** (`src/soe_frame_driver.c`): late NMI, NMI recognition, interrupt cost, DRAM refresh at
MesenCE's positions (also inside the NMI handler), the auto-joypad busy window, the short scanline and the beam
alignment after a long DMA ([imperfections/README.md](imperfections/README.md) has one file each).

**Still open:** the snesrecomp changes are not upstream yet ([upstream-access-timing.md](research/upstream-access-timing.md));
native share below 100 % (the list above: interpreter-only variants).

## How to measure

Here, with the recomp built ([testing.md](testing.md)):

```sh
node tools/compare/compare.mts mesen recomp <rom> \
  --replay tools/compare/replays/<replay>.mmo --regions wram --verbose --keep-going
```

That is the native column (`.mmo` or `.evsmv`; `SOE_MMO_FRESH=1` for a movie's lockstep run); the native share is `tools/compare/probes/tier-stats.mts <rom> <replay> <to>`. Headless
with no display or audio device (a locked Mac: the GL swap blocks, CoreAudio fails), run them with
`SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=disk SDL_AUDIO_DISK_OUTPUT_FILE=/dev/null`; the instruction counts are the
same as with real devices. For the interpreted one, run it with the environment from
`tools/compare/probes/interp.mts` (`allInterpretedEnv`). MesenCE's testrunner stops after 100 s of wall time unless
told otherwise; `tools/compare/mesen.mts` passes `--timeout=3600` since 2026-11-03 (earlier measurements of 01 ended
between keys 10,100 and 11,000 for that reason). History and lessons: [replay-sync.md](research/replay-sync.md),
[mesence-parity-lessons.md](research/mesence-parity-lessons.md).
