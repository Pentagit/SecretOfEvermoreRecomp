# Round 2: perfect sync and ~100 % native

Goal (owner, 2026-11-30, restated 2026-12-03): the recomp plays every replay exactly as MesenCE does — **every memory
identical at every NMI** (WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, S-DSP registers and state) — with **~100 % of
instructions native** (compiled, or bound C). On upstream snesrecomp `main` where possible; what main cannot do goes
into as few `round2/*` PR branches as possible. Mode 7 and HD Mode 7 are checked too.

This file is the running log. Newest state first in each table; details stay in the PR docs and imperfection files.

## Rebased onto main `11d58148` (2026-12-05, later)

Upstream main moved 52 commits past `f970cbfb` (to `11d58148`, 2026-12-04). Every PR branch rebased without a conflict;
old tips are kept as `round2-f970/<name>`. What main changed and what each PR needed:

- **Main retired run-time execution switches.** `SNESRECOMP_ENGINE_PATH` (`hle`, `lle`, `qa-stop`) is a build choice and
  forces every device selector; `SNESRECOMP_EXECUTION_MODE`, `SNESRECOMP_FORCE_FLOOR` and `SNESRECOMP_DSP_PER_CLOCK`
  stop the process. The native (`hle`) build now runs the sample-level S-DSP mixer. On replay 01 that build differs from
  MesenCE in S-DSP state and sound from NMI 1, ARAM from 366, WRAM from 1492 (the sound driver reads ENDX and audio RAM
  back). **PR 10** gets a first commit with the CMake option `SNESRECOMP_HLE_DSP_MIX` (NATIVE default, LLE = the
  per-clock S-DSP in the native build) and a configure test; its tests build the per-clock model with
  `-DSNESRECOMP_DSP_NATIVE_MIX=0`, and main's `test_dsp_clock_snapshot.py` (still setting the retired switch) builds both.
- **Main selects compiled resume entries per program.** **PR 09**'s frameless filter is built from the selected program's
  entries and rebuilt when another is selected (test added). Frameless entry is the CMake option
  `SNESRECOMP_AOT_FRAMELESS` instead of an environment variable. A first commit makes main's bridge test link again
  (`cpu_aot_resume_count` stub).
- **PR 11, 12, #281:** unchanged. Main's span renderer and pixel skip only touch drawing; PR 11's write rules act on live
  writes. The combined branch resolves the PR 11/12 overlap as before.
- **Glue:** `CMakeLists.txt` sets both options for this title; `src/main.c` no longer calls `setenv`. Pin and gitlink
  `11d58148`, `framework/snesrecomp.patch` = `git diff --binary main round2/develop`.

Result, combined `round2/develop` `c9535fc5` (main `11d58148` + 09, 10, 11, 12, #281), fresh regen and Release build,
MesenCE 2.2.1, `--full --picture --sound --fade`, every NMI: **01 (8,592), 05 (8,434), 06 (4,683) and 07 (4,446)
identical in every region** (WRAM, VRAM, CGRAM, OAM, SRAM, picture, ARAM, S-DSP, sound). Native share on 01: **99.70 %**
(tier statistic, measure commits cherry-picked onto a throwaway branch). Not re-run: 02 (long), 03, 04.

Tests per branch (macOS, `tests/run_c_tests.sh` section by section with a `cc` wrapper for recomp-mod-core, and pytest):
each branch's own sections and tests pass. Main itself fails 8 sections on this Mac (its bridge, program-module and
content-variant tests miss `cpu_aot_resume_count` / `cpu_select_program_resumes`; recomp-net's lobby; `pkg-config`; two
others) and `test_runner_native_defaults.py`, `test_beam_events.py` (4 link errors): the same on every branch.

## State (2026-12-05)

Round 2 is **finished locally and open upstream** (#401-#405, 2026-12-05). Each PR, and the fix that is not a PR:

| # | Fix | Kind | Branch / commit | In combined build | Pushed | Upstream PR |
|---|---|---|---|---|---|---|
| [09](09-native-region-paced.md) | native share: compiled I/O, jump tables, opt-in frameless entry | snesrecomp PR | `round2/native-region-paced` `0aa8f1c6` | yes | **yes** (fork, 2026-12-05) | [#401](https://github.com/RetroPortingToolKit/snesrecomp/pull/401) open (replaces #283's frameless entry) |
| [10](10-sdsp-sync.md) | S-DSP sync: BRR offset, RAM accesses at their own cycle | snesrecomp PR | `round2/dsp-voice-fidelity` `a9f74adc` | yes | **yes** (fork, 2026-12-05) | [#402](https://github.com/RetroPortingToolKit/snesrecomp/pull/402) open |
| [11](11-register-fidelity.md) | PPU/CPU register rules + late auto-joypad enable | snesrecomp PR | `round2/register-fidelity` `0d83bd0a` | yes | **yes** (fork, 2026-12-05) | [#403](https://github.com/RetroPortingToolKit/snesrecomp/pull/403) open |
| [12](12-vram-word-journal.md) | tiles drawn a frame late: 16-bit `STA $2118` went past the raster journal | snesrecomp PR | `round2/vram-word-journal` `f8e8d0d5` | yes | **yes** (fork, 2026-12-05) | [#404](https://github.com/RetroPortingToolKit/snesrecomp/pull/404) open |
| [05](05-brightness-rule.md) | MesenCE's brightness rule (+ shader fix) | snesrecomp PR | `round2/brightness-rule` `4b194663` | yes | **yes** (fork, 2026-12-05) | [#405](https://github.com/RetroPortingToolKit/snesrecomp/pull/405) open (replaces #281, changes requested there) |
| — | replay i07's 3 frames: compare runs keep the hardware sprite limit | recomp glue, not a PR ([sprite-limits-in-compare.md](../imperfections/sprite-limits-in-compare.md)) | `round2/to-develop` `89565f5` (`CmpInit`, `src/game_rtl.c`) | yes | no | — |

- **Combined framework:** snesrecomp `develop` = `round2/develop` `c9535fc5` (local `develop` moved there 2026-12-05; the fork's `develop` still holds the old stack until pushed) = main `11d58148` + 09, 10, 11, 12, #281 (before the
  rebase: `140e6eea` on `f970cbfb`, kept as `round2-f970/develop`). `framework/snesrecomp.patch` is regenerated from it.
- **Recomp:** `develop` fast-forwarded to `round2/to-develop` `bf4f6da` (2026-12-05): `integrate` + the 2026-12-05 picture
  fixes + pin `11d58148`; the main checkout's submodule is on `11d58148` with the patch. All round-2 scratch branches
  (`integrate`, `round2/to-develop`, `r2glue/*`, `fx/*`, `framework-main`, `pr6-glue`) were merged into `develop` and
  deleted on 2026-12-05, with their worktrees (uncommitted leftovers backed up outside the repository).
- **Result:** see [Result with the picture fixed](#result-with-the-picture-fixed-2026-12-05). Replays 01, 02, i05, i06 and i07
  have every memory and the picture identical at every NMI. ctest passes 8/8.

**Next steps:**

1. ~~Merge `round2/to-develop` into `develop`~~ done 2026-12-05 (fast-forward).
2. ~~Push the five snesrecomp branches to the fork~~ done 2026-12-05.
3. ~~Open 09, 10, 11, 12 and the #281 fix~~ done 2026-12-05: #401-#405; the [tracker](README.md#tracker) has the numbers.
4. After review: close #281 in favour of #405 and #283 in favour of #401 (owner's OK).

## Where things are

| What | Where |
|---|---|
| snesrecomp PR branches (pushed to the fork, open as #401-#405) | `round2/native-region-paced`, `round2/dsp-voice-fidelity`, `round2/register-fidelity`, `round2/vram-word-journal`, `round2/brightness-rule` |
| Combined framework | snesrecomp `round2/develop` `c9535fc5` = `origin/main` `11d58148` + the PR branches |
| Recomp glue | `develop` (the branches `integrate`, `r2glue/*` and `round2/to-develop` it came from were merged and deleted 2026-12-05) |
| PR texts | [README.md](README.md): [09](09-native-region-paced.md) native-region-paced, [10](10-sdsp-sync.md) S-DSP sync, [11](11-register-fidelity.md) register fidelity, [12](12-vram-word-journal.md) VRAM word journal, [05](05-brightness-rule.md) brightness (#281) |

## PR set

| Branch | What | Needed for | State |
|---|---|---|---|
| `round2/native-region-paced` | compiled I/O, (abs,X) jump tables, top-of-stack prologue; opt-in frameless entry | native share (main alone: ~38-42 % compiled, ~70 % with C) | ready: review fixed, tests pass (PR 09) |
| `round2/dsp-voice-fidelity` | BRR offset 1 after reset; SPC700 RAM accesses meet the S-DSP on their own cycle | ARAM, S-DSP registers and state | ready: review fixed, tests pass (PR 10) |
| `round2/register-fidelity` | PPU/CPU register rules (15-bit CGRAM, PPU2/$4212 open bus, DMA beam per byte, CGRAM/VRAM write rules) + late auto-joypad enable | WRAM/VRAM/CGRAM on 04 (reset start) and later | ready: review fixed, tests pass (PR 11) |
| `round2/vram-word-journal` | compiled 16-bit `STA $2118` as two byte writes through `ppu_write` (and so the raster journal) | the picture only (tiles a field late) | ready: test passes (PR 12) |
| `round2/brightness-rule` (#281) | MesenCE's truncating brightness as an option | the picture only (fades) | open upstream, shader fix done |

## Result with the picture fixed (2026-12-05)

Framework: `round2/develop` `140e6eea` (the 2026-12-03 set + PR [12](12-vram-word-journal.md), 16-bit VRAM stores through
the byte path); glue + compare runs keeping the sprite limits ([sprite-limits-in-compare.md](../imperfections/sprite-limits-in-compare.md)).
MesenCE 2.2.1, every NMI, `--full --picture --sound --fade`, native, fresh regen and Release build:

| Replay | NMIs | Every memory (WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, S-DSP registers and state) | Picture |
|---|---|---|---|
| 01-no-inputs-1-loop | 8,592 | **identical at every NMI** | **identical at every NMI** (was 140) |
| 02-new-game-to-flowers | 23,756 | **identical at every NMI** | **identical at every NMI** (was 58) |
| i05-flowers-from-state (local) | 8,434 | **identical** | **identical** (was 18) |
| i06-flowers-raptors (local) | 4,683 | **identical** | **identical** (was 35) |
| i07-alchemy-boy-dog-from-state (local) | 4,446 | **identical** | **identical** (was 3) |

Native share not re-measured (the change only moves 16-bit `$2118` stores from a C shortcut to two register writes).

## Result on the round 2 build (2026-12-03)

Framework: main `f970cbfb` + PRs 09, 10, 11 and #281 (`round2/develop` `1156f02a` = `framework/snesrecomp.patch`); glue
`integrate` incl. the replay-03 harness fix and the CGRAM sub screen fix. MesenCE 2.2.1, every NMI, `--full --picture
--sound --fade`, native. Native = tier statistic (compiled against interpreted; bound-C instructions counted in neither,
`round2/develop` + `SNESRECOMP_TIER_STATS`, never part of a PR).

| Replay | NMIs | WRAM, VRAM, CGRAM, OAM, SRAM | ARAM, S-DSP registers, S-DSP state | Picture (MesenCE's brightness) | Native |
|---|---|---|---|---|---|
| 01-no-inputs-1-loop | 8,592 | **identical at every NMI** | **identical** | 140 NMIs ([picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)) | **99.70 %** |
| 02-new-game-to-flowers | 23,756 | **identical at every NMI** | **identical** | 58 NMIs (same) | not measured (big) |
| i05-flowers-from-state (local) | 8,434 | **identical** (with the CGRAM sub screen fix; without: CGRAM 2,992-3,065) | **identical** | 18 NMIs | **99.76 %** |
| i06-flowers-raptors (local) | 4,683 | **identical** | **identical** | 35 NMIs | **99.70 %** |
| i07-alchemy-boy-dog-from-state (local) | 4,446 | **identical** | **identical** | 3 NMIs | **99.73 %** |

02 was compared before the owner asked to skip big replays (it had finished); i04, `i01-no-inputs-4m`,
`i02-newgame-boy-available` and 03-intro-to-thrax were skipped (owner, 2026-12-03: skip all big replays). 02's split at
17,109 on 2026-12-01 was the harness (runs sharing one executable folder), not the framework: gone with `1840772`.

**Mode 7:** 05's flight (NMIs 2,992-3,657) identical in every memory with the software renderer. **HD Mode 7** (Mode7Scale 4,
OpenGL, cocoa window, `--mods` folder with its own `config.ini`): every memory identical to 3,700; the HD path drew
(`SNES HD GPU available: Apple M4 … affine single + CPU plane`, `[snes-hd] … requested=4x raster=1024x896`); screenshots
in the flight show the ship over the rotated, scaled ground, the room before it normal; two black frames are the fade between
(viewed, then deleted).

**Picture:** the remaining differences are older than round 2 (plain main has the same set on 01) and not PR 11's CGRAM rule
(ablation). Open, outside the memory goal.

## Open work

1. ~~The picture-only differences~~ fixed 2026-12-05 (PR 12 and the compare's sprite limits,
   [picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)).
2. Native share left: 0.24-0.30 %, mostly `MVN`/`MVP` and the first instruction of bound routines (PR 09, "What is left").
3. ~~Owner's OK to push the five snesrecomp branches and open the PRs~~ done 2026-12-05 (#401-#405). The fork's `develop` still holds the old stack (`53406604`); the combined `c9535fc5` is local only (owner's decision).
4. Big replays when wanted (i04, i01, i02, 03-intro-to-thrax).

## PR branches (2026-12-03)

| Branch | Head | Tests (ROM-free, 2026-12-03) | PR text |
|---|---|---|---|
| `round2/native-region-paced` | `728849dd` + `018a4160` (squashed, review fixed) | pytest 58 passed; interp816 89/89, bridge 572/572, frameless 11/11 + 9/9 | [09](09-native-region-paced.md) |
| `round2/dsp-voice-fidelity` | `f19bdb21`, `0165a0f5`, `c60fad58` | pytest 3 passed; both S-DSP C sections PASS; bench no slower than main | [10](10-sdsp-sync.md) (replay 01 row pending) |
| `round2/register-fidelity` | 7 commits, `504cda2d`..`6356dc5c` | pytest 24 passed; register fidelity, beam events, DMA beam PASS | [11](11-register-fidelity.md) |
| `round2/vram-word-journal` | `96d560cf` (2026-12-05) | `vram_word_store_test.c` PASS (fails on main at the replay check) | [12](12-vram-word-journal.md) |
| `round2/brightness-rule` (#281) | `4dada827` | (2026-11-29) GPU test under both rules | [05](05-brightness-rule.md) |

`round2/develop` rebuilt from these four (`1156f02a`, old one `backup/round2-develop-2026-12-01`); recomp
`framework/snesrecomp.patch` regenerated from it (`baee68a`). `integrate` also has the harness fix for replay 03
(`r2glue/harness-03`). On macOS `run_c_tests.sh` stops at the `recomp-net` lobby section on main too (not ours).

## Log

- 2026-12-05: PR 12 prepared (round 2 "PR 4"): pushed to the fork (`f8e8d0d5`, on main `11d58148`);
  `vram_word_store_test.c` (clang `-flto -Wl,-dead_strip`) passes on it, fails on main at the replay check (line 52).
  PR text written as Summary / Evidence / Merge Danger. Not opened.
- 2026-12-05: #281's fix prepared (round 2 "PR 5"): pushed `round2/brightness-rule` to the fork (`4b194663`, on main
  `11d58148`); `ppu_brightness_test` passes on it, the new test does not compile on main. PR text as Summary / Evidence /
  Merge Danger, replacing #281. Not opened.
- 2026-12-05: PR 11 prepared (round 2 "PR 3"): pushed to the fork (`0d83bd0a`, on main `11d58148`); its tests 8 passed
  on it, 7 failed on main; the full `test_beam_events.py` has main's own 4 link failures (frame-driver tests). PR text
  written as Summary / Evidence / Merge Danger. Not opened.
- 2026-12-05: PR 10 prepared: pushed to the fork (`a9f74adc`, on main `11d58148`), pytest 7 passed on it; the two new tests
  fail on main `11d58148` (171 timing failures, BRR offset 0); PR text rewritten as Summary / Evidence / Merge Danger. Not opened.
- 2026-12-05: PR 09 prepared: pushed to the fork (`0aa8f1c6`, on main `11d58148`, still upstream's newest), pytest 58 passed on it; PR text names #283 as replaced. Not opened.
- 2026-12-05: #401-#405 opened (09, 10, 11, 12 and the #281 fix). Recomp: the round-2 scratch branches and worktrees merged into `develop` and deleted.
- 2026-12-05: state of every PR written down ([State](#state-2026-12-05)). Picture fixed earlier the same day: PR 12 and
  the compare's sprite limits.

- 2026-12-03 evening: PRs prepared; final build compared on 01, 02, i05, i06, i07 (above); native measured; Mode 7 and HD Mode 7 checked; CGRAM sub screen fix merged.

- 2026-12-03: resumed. State recovered from the 2026-12-01 session (sweep `out/compare/dev-b`, review findings,
  four interrupted fix agents: native, dsp, register, harness-keys — harness-keys committed `4393b9c`).
