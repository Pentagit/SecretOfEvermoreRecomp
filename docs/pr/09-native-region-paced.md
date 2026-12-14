# 9. Region-paced code that stays native: compiled I/O and frameless resume

**Status:** **open** as [#401](https://github.com/RetroPortingToolKit/snesrecomp/pull/401), replacing #283's frameless entry (opened 2026-12-05: branch `round2/native-region-paced` `0aa8f1c6` on the fork r-bin/snesrecomp; create link: https://github.com/RetroPortingToolKit/snesrecomp/compare/main...r-bin:snesrecomp:round2/native-region-paced?expand=1. Drafted 2026-11-30; review findings of 2026-12-01 fixed 2026-12-03). Kind: **performance only**: no emulated state changes; more of the game runs

**Merged as it was, 2026-12-13/14:** mstan's integration PR [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450)
(head `205e36c1`, open, not on main yet) takes #401 at `3d2aaafd` (the 2026-12-09 rebase, two commits) "as-is". The
update prepared below was never pushed, so the clock rate (PR 13) and the two 2026-12-10 commits are **not** in it: they are
problems A, B and C of [../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md#state-2026-12-14-on-hold-until-450-is-merged)
(local branch `round3/after-450`). The text below is history.

**Final update prepared 2026-12-09 evening (owner: one last PR, everything for MesenCE parity in it; not pushed):**
snesrecomp local branch `round2/final` `245075bf` = main `af3c3453` + #401's two commits + PR 13 (clock rate) + #405's two
commits (`git range-diff`: the same five commits; `framework/snesrecomp.patch` unchanged). The per-clock S-DSP stays in
the glue (owner: upstream reverted that option on purpose). Sweep and tests: [../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md#final-sweep-2026-12-10-identical).
To publish: force-push `round2/final` to the fork's `round2/native-region-paced`, replace #401's title and text with the
ones below, close #405, #283 and #281 as folded in.

**Rebased 2026-12-10** onto main `ef3bb309` (34 commits on, none in the recompiler): the five commits unchanged
(`git range-diff`), local branch `round2/final-ef3bb309` (`e58a2fd7` then); that is the branch to publish, `round2/final` is the old base.
**Two commits added 2026-12-10** after `04-complete-run` (311,006 NMIs) was compared for the first time: `d77689ad` (a DMA's
refresh stalls, [nmi-recognition.md](../imperfections/nmi-recognition.md)) and `b61ac142` (a line blanked part way,
[picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)). The tip to publish is `b61ac142`.
The two replays that parted (03 at 69,701; 08 from 26) and the picture were faults of our glue and harness, not of the
framework: [../imperfections/auto-joypad-read.md](../imperfections/auto-joypad-read.md),
[mesen-state.md](../imperfections/mesen-state.md), [picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md).

**Earlier update 2026-12-09:** the branch rebased onto main `79a2afb4` (`3d2aaafd`, on the fork;
the bridge-test commit is gone, main fixed it), plus PR 13's change ([13-apu-mesen-clock.md](13-apu-mesen-clock.md)) as a
third commit, so that main + #401 builds this port and syncs with MesenCE. Applied uncommitted (`git cherry-pick -n
161acf91`) in the worktree of `round2/native-region-paced`; `tests/apu_master_rate_test.c` passes (bsnes, mesen). To publish:
commit it there (the message of `161acf91`), push to the fork's `round2/native-region-paced`, replace the PR's title and text
with the ones below.
compiled. It replaces PR 8 ([08-compiled-io.md](08-compiled-io.md)) and the frameless part of #283
([04-compiled-resume.md](04-compiled-resume.md)): one branch, because neither reaches the goal alone.

Branch: `round2/native-region-paced` (pushed to the fork 2026-12-05), on upstream main `11d58148`
(2026-12-04; rebased 2026-12-05 from `f970cbfb`, old tips kept as `round2-f970/*`):

| Commit | What |
|---|---|
| ~~`77de8be7`~~ | Test fix for main `11d58148`; dropped in the rebase onto `79a2afb4`, which fixed the test itself |
| `939d147d` | I/O accesses, resolved `(abs,X)` jump tables and a top-of-stack prologue stay compiled (PR 8, reworked after review) |
| `0aa8f1c6` | Frameless entry, opt-in at build time: CMake option `SNESRECOMP_AOT_FRAMELESS` (OFF by default) |
| (new, from `161acf91`) | MesenCE's master clock rate with `SNESRECOMP_APU_REFERENCE=mesen` (PR 13) |

Changes for main `11d58148` (2026-12-05): main now selects compiled resume entries per program
(`cpu_select_program_resumes`), so the frameless filter is built from the selected program's entries and rebuilt when
another program is selected (`known_lle_entry_test` checks it). Main retired run-time execution overrides
(`SNESRECOMP_EXECUTION_MODE`, `SNESRECOMP_FORCE_FLOOR` now stop the process); frameless entry follows that rule and is a
build option instead of an environment variable. Our glue sets it in `CMakeLists.txt`.

Review fixes (2026-12-03): word accesses whose high byte would cross `$xx:FFFF` stay interpreted (the compiled accessors
do not carry into the next bank); the I/O window opens only while a bridge owns the code, else the instruction falls back
as on main (test restored); compiled I/O counts in the bridge's poll heuristics exactly as an interpreted read; `JSR
(abs,X)` keeps its stack guard; tests for the paced tables, the prologue edges, `io_fetch`'s rejections, the window
against the interpreted opcode (`bridge_test.c` `S_IO`) and the frameless decision (`bridge_test.c --frameless`, on and
off, wired into `tests/run_c_tests.sh`). Measured with a local branch `round2/native-region-paced-measure` that adds the tier
statistic (`SNESRECOMP_TIER_STATS`, never part of a PR) and an instruction classifier (below).

## Why plain main interprets 62 % of replay 01

Plain main `f970cbfb`, generated with `--instruction-blocks --region-paced --aot-resume`, replay 01: **38.08 % native**
(24.2 M compiled, 39.3 M interpreted instructions). Each interpreted instruction, classified at the moment the interpreter
runs it (measure branch, `[tier] why`):

| Why it runs interpreted | Plain main | + compiled I/O | + frameless entry |
|---|---|---|---|
| A compiled variant has this PC, but no suspended frame is known at this S | **60.80 %** | 41.45 % | 0 % |
| No compiled variant has this PC for the live m/x | 0.70 % | 0.55 % | 0.20 % (0.35 % before the seed fix below) |
| Handed back in place by compiled code (MMIO guard, unmodeled, pointer) | 0.42 % | 0.11 % | 0.15 % |
| Nested run, emulation mode | 0 % | 0 % | 0 % |
| **Native** | **38.08 %** | **57.88 %** | **99.65 %** |

So the cause is almost entirely the first row. #296's resume continues a frame only when the slice stopped inside it and
the frame was recorded. Everything else stays in the interpreter until the next call bounces back into compiled code:
- the outermost loops: the scheduler enters them unpaired, so they have no frame record;
- a routine whose slice stopped after its frame record was already used or dropped;
- the rest of a routine after an in-place handback: the handback's record holds the handed-back PC, so at the next
  instruction it does not match and is dropped (`if (!r->pc || cpu_dispatch_pc_matches(r->pc, pc_before))`).

The handbacks themselves are few (0.42 %), but each one sends the rest of its routine to the interpreter. That is why
compiled I/O alone gains 20 points. A narrower fix tried on the measure branch (after an in-place handback, keep the
frame's record for the next instruction at the same S) gained only 0.18 points (57.88 % to 58.06 %): most handbacks have
no recorded frame to keep. Frameless entry is what covers them.

**Nothing in the recomp's own inputs fixes this on main.** The interpreter enters compiled code only at a call or at a
recorded frame, so seeds, roots and generator switches cannot move the first row. `generate` has no other switch for it
(`--profile-manifest` adds roots, which are call targets). Seeds can only move the second row, at most 0.70 points; the
one cheap seed fix found (below) moves 0.15. The glue cannot do it either: it could only stop the CPU less often, and
the stops are the hardware's (refresh, vblank edges, IRQ).

## What it changes

1. **Compiled I/O** ([08-compiled-io.md](08-compiled-io.md), unchanged): an instruction that may reach an I/O register
   runs compiled inside the interpreter's bus window; resolved `(abs,X)` jump tables charge their pointer bytes; the
   prologue falls back only when its frame reads reach the I/O window.
2. **Frameless entry** (opt-in): where no suspended frame is known, the scheduler enters the variant that resumes at this
   PC as a frame one below S. Its first RTS/RTL pops above that entry and hands back to the scheduler at the address it
   popped. A 1 MB bitset over the resume table filters the per-instruction lookup; #296's mirror rule decides.

**Opt-in, not default-on behind `--aot-resume`.** Upstream left frameless entry out of #296: in mstan's review of #283
(2026-11-22) a Final Fantasy V check ran 15 % slower with it ([04-compiled-resume.md](04-compiled-resume.md)). Turning it on for every `--aot-resume` project would bring that back for FFV. A run-time
build option keeps #296's behaviour for everyone else; a game whose host stops the CPU often turns it on. Our glue does so
in `CMakeLists.txt` (`SNESRECOMP_AOT_FRAMELESS ON` as a cache default; `-DSNESRECOMP_AOT_FRAMELESS=OFF` turns it off).

## Evidence

Secret of Evermore, Apple M4, `run-stats.mts --stats` (tier statistic: compiled against interpreted instructions, C
counted in neither). Measured 2026-11-30:

| Replay | Plain main | + compiled I/O | + frameless entry | + map anim seed (glue) |
|---|---|---|---|---|
| `01-no-inputs-1-loop` | 38.08 % | 57.88 % | 99.51 % | **99.65 %** |
| `02-new-game-to-flowers` | 34.50 % | 55.51 % | 99.40 % | **99.56 %** |

On plain main the map anim seed changes nothing (38.08 % before and after, the same 24,161,229 compiled instructions):
the routine's body becomes compiled code, but nothing enters it there without frameless entry.

Speed without stats, the same session, the machine shared with other emulators under the heat governor (so only the
ratio means something): replay 01 126 frames/s on plain main + seed vs **157** with this branch + seed (+25 %); replay
02 109 vs 113 (+4 %).

Sync against MesenCE 2.2.1, every NMI, WRAM, VRAM, CGRAM, OAM and SRAM, nothing copied or masked (MesenCE recorded once
per replay with `--record`, later runs against that recording):

| Replay | Build | Native | All-interpreted |
|---|---|---|---|
| 01 (8,592 NMIs) | this branch + frameless on | in sync through 8,592 | in sync through 8,592 |
| 01 (8,592 NMIs) | this branch + frameless on + map anim seed | in sync through 8,592 | in sync through 8,592 |
| 01 (8,592 NMIs) | plain main behaviour (`SNESRECOMP_AOT_FRAMELESS=0`, main's emitter) + map anim seed | in sync through 8,592 | not run |
| 02 (23,756 NMIs) | this branch + frameless on + map anim seed | in sync through 23,756 | not run |

Upstream tests on the branch (2026-12-03): `pytest tests/v2/test_region_pacing.py tests/v2/test_aot_resume.py
tests/v2/test_region_apu_boundary.py tests/v2/test_region_pointers.py` 58 passed; `tests/run_c_tests.sh`: interp816
89/89, interp_bridge 572/572 (incl. `S_IO`), frameless 11/11 (on) and 9/9 (off). On macOS, `run_c_tests.sh` stops on
main too: its sha256 links need recomp-mod-core's include directory plus a stand-in for `rmod_sha256_bytes` (defined in
the C++ `runtime.cpp`), and the lobby section does not build (`recomp-net`: `NET_RT_FLAGS`); neither is from this branch.

## What is left interpreted (replay 01, 0.35 %, 208,687 instructions)

Per PC, with this branch and the map anim seed, classified as above (handed back 90,132; no variant 117,377):

| PC | Instruction | Count | Why | What would fix it | Where |
|---|---|---|---|---|---|
| `$8F:9E70`, `$8F:9E9B`, `$8F:8046` | `MVN`, `MVP` | 68,527 (one per byte) | handed back: region pacing does not model block moves | a paced `MVN`/`MVP` body: 7 cycles per byte, a deadline check per byte (the instruction is interruptible) | framework |
| `$8F:9821` | `LDA abs`, HLE stub of `field_spare_time_loop` | 30,430 | no variant: the glue yields at the stub when the deadline is already reached there, and the stub address is the C binding, not compiled code | resume at an `hle_func` address by calling the binding as a frameless frame (tried in PR 8's time at the stub itself: parted at NMI 362, because some bindings sit inside a routine) | framework + glue |
| `$90:9DE8`, `$8F:A914`, `$8F:AA51`, `$8F:C6C5`, `$80:859B`, `$80:858F`, `$8F:9F05`, `$8F:A963`, `$8F:A97D`, `$8E:E41E`, `$80:9685`, `$90:A1B4`, `$8E:E5FC` | first instruction of a bound routine | about 35,000 | the same: deadline at the entry | the same | framework + glue |
| `$80:84BE`, `$80:84C8` | `JML [$0125]`, `RTI` in the NMI path | 8,591 each | handed back: an indirect long jump through WRAM, and `RTI` | a paced `JML [abs]` (three pointer reads at their speed, then dispatch) and a compiled `RTI` that resumes (#283 had it; #296 left it out) | framework |
| `$8E:E45C`, `$8E:E4B0` | `JSL` | 7,210, 7,209 | no variant: bindings `HleFieldTickFreeBegin/End` pass no `first` handler | a `first` handler that does the `JSL` and unwinds to its target | glue |
| `$8F:DDBB` | `INC abs` | 7,209 | no variant: `HleSpawner` passes no `first` handler | a `first` handler for `INC abs` | glue |
| `$8C:CBAC`-`$8C:CBE1` | `STX $2118` chain, `PLB`, `SEP`, ... | about 38,000 | no variant: a Duff's device entered by `PHA`/`PEA` + `RTS` at `$8C:CB9C`; the export lists its 16 targets as a comment, no root | everscript-vscode's export seeds the chain's start `$8C:CB9D` as a root; frameless entry then resumes each target | seeds (everscript-vscode) |
| `$8E:E543`, `$80:B6AD` | `JSL` | 3,224, 510 | no variant | not looked at | — |

Fixing the framework rows and the glue rows would leave about 0.07 %.

## Reproduce

The commands below run in the SecretOfEvermoreRecomp repository (they need its tools, a Secret of Evermore ROM and
MesenCE); a reviewer without the game uses the ROM-free tests above.

```sh
# framework: the branch, or main + both commits
git -C snesrecomp checkout round2/native-region-paced
bash tools/regen.sh && cmake --build build -j4
SNESRECOMP_TIER_STATS=1 node tools/compare/probes/run-stats.mts <rom> tools/compare/replays/01-no-inputs-1-loop.mmo --stats   # needs the tier-stats commit
# compiled I/O alone: configure with -DSNESRECOMP_AOT_FRAMELESS=OFF, then the same run-stats line
node tools/compare/compare.mts mesen recomp <rom> --replay tools/compare/replays/01-no-inputs-1-loop.mmo --regions wram,vram,cgram,oam,sram --verbose
```

## Doubts

- Measured on one game. FFV's 15 % slowdown with frameless entry is upstream's measurement; not rerun here.
- The I/O window reuses the interpreter's bus functions (see PR 8).
- Frameless frames assume a frame one below S; a routine that leaves such an entry in an unusual way goes back to the
  interpreter at the popped PC.

## PR title

Region-paced code that stays compiled, and the last rules for MesenCE parity

## PR text

````markdown
Rebased onto main `ef3bb309`. This is my last PR for MesenCE parity: it takes #405 in (brightness), the master clock rate
fix, and two faults a complete 86-minute run of the game still showed. One merge leaves main able to match MesenCE.
Supersedes #405, #283 and #281; those can be closed.

## Summary

```text
region-paced code, --aot-resume
  1. I/O accesses        -> compiled, inside the interpreter's bus window (same clocks, same device lead)
     (abs,X) tables      -> compiled, pointer bytes charged
     prologue            -> falls back only when its frame reads reach the I/O window
  2. no frame known      -> SNESRECOMP_AOT_FRAMELESS=ON: enter the variant that resumes at this PC as a frame one
                            below S; its RTS/RTL hands back at the popped address (OFF by default: #296's behaviour)
```

```diff
 SNESRECOMP_APU_REFERENCE=mesen                                     /* 3. common_rtl.c */
-  master clock 21,477,272 (bsnes) in both modes
+  master clock 21,477,270 (MesenCE); bsnes' rate stays the default
 ppu_brightness_level(c, l)                                         /* 4. every renderer + the HD GLSL shader */
-  (2*c*l + 15) / 30
+  g_ppu_brightness_truncate ? c*l/15 : (2*c*l + 15) / 30          /* off by default */
 STA $420B, 2 KB across V=225; REP                                  /* 5. beam_frame_driver.c */
-  NMI after the STA: the transfer's refresh stalls counted as the STA's own clocks
+  NMI after the REP, as without refresh; the H/V IRQ the same
 $2100 = $80 at V=15, H=640                                         /* 6. raster journal */
-  line 15 drawn whole
+  pixels 0-139 drawn, the rest dark
```

1 and 2 are one change (neither reaches the native share alone). 3 and 4 only act when a port asks for MesenCE's rules.
5 and 6 are fixes for beam-owned hosts.

## Evidence

Secret of Evermore against MesenCE 2.2.1: main `ef3bb309` + this PR + the port's glue, all memories (WRAM, VRAM, CGRAM,
OAM, SRAM, ARAM, S-DSP, sound) and the picture (brightness switch on), hashed at **every NMI**, nothing masked. Movies
that begin at a save state start from that state on both sides (their first picture began before it: not compared). The
recomp's ROM mirrors its 4th MB as MesenCE maps it:

| Replay | NMIs | Result |
|---|---|---|
| 01 power-on, attract loop | 9,000 | identical |
| 02 new game to the flowers (Mode 7 flight) | 23,756 | identical |
| 03 intro to Thraxx | 75,966 | identical |
| 7 local movies (reset start, save states, Mode 7, alchemy, raptors) | 78,573 | identical |
@@FULL@@

- **Clock rate (3).** **Before:** replay 01 parts at NMI 320 (WRAM, sound). **After:** identical to 9,000.
- **Native share (1+2)**, measured on main `11d58148` (replay 01 / 02). **Before:** 38.08 % / 34.50 % compiled.
  **After:** 99.51 % / 99.40 %.
- **Brightness (4).** `ppu_brightness_test` ok. On `11d58148` it took the picture of replays 01 and 02 from 289 and 948
  differing frames to none; all pictures above are identical with it.
- **NMI after a DMA (5).** **Before:** the complete run's NMI 6,894 comes 18 clocks early (the pushed address differs).
  **After:** identical. `nmi_after_dma_test` fails without the fix.
- **Mid-line blank (6).** **Before:** the complete run's picture 26,463 (the last field of a fade) has the rest of line 15.
  **After:** identical. `ppu_midline_blank_test` is new. Turning the display on within a line, or dimming it, still acts on
  the whole line; a hi-res surface and an HD capture keep the whole line.
- ROM-free tests on the branch (macOS, clang): every test of `tests/run_c_tests.sh` passes, with local stand-ins for the
  flags and SDL headers it expects from GCC and pkg-config. `pytest tests/v2 tests/test_beam_events.py`: 791 passed, 2
  failed (both link with `--gc-sections`, which macOS `ld` does not have). `ppu_hd_gpu_test` (Apple M4, GL), run before 5
  and 6 were added: 1,044 ROI comparisons pass; `validate_hd_glsl.py` compiles every variant.

## Merge Danger

**Door:** two-way

1 changes emitted code for region-paced projects (same timing, more of it compiled). 2-4 are off unless a port turns them on;
defaults compute what they computed before. 5 and 6 act without a switch: 5 moves an interrupt by one instruction when a DMA
started just before its line, 6 darkens the rest of a line. Snapshots keep
their layout: the pixel of 6 sits in what was padding in a journal entry.

**Blast Radius:** region-paced, beam-owned hosts

Every region-paced project gets new emitted code from 1; every host on the exact beam driver gets 5 and 6. Measured on one
game. Not in this PR: a native build
still mixes the S-DSP per sample, so a port that needs MesenCE's ENDX/ARAM timing must set
`SNESRECOMP_DSP_NATIVE_MIX=0` on `dsp.c`/`dsp_clock.c` itself (this port does, in its CMake).
````
