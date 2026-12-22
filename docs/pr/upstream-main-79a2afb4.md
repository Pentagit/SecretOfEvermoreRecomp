# Todo: Moving to snesrecomp main (79a2afb4, then #450)

**Done 2026-12-22:** #450 is on main; this repo runs on plain main `7ef57e08` with an empty patch, in sync
([../snesrecomp-bugs/progress.md](../snesrecomp-bugs/progress.md)). NMI 38 was not the framework: a bound C routine's DMA started too
late ([../snesrecomp-bugs/aot-io-dma-grant.md](../snesrecomp-bugs/aot-io-dma-grant.md)). A and C are in our glue, B is fixed on main.
Everything below is history.

**Goal (owner, 2026-12-14):** the recomp on current upstream snesrecomp syncs with MesenCE on every replay, every memory
at every NMI, **with an empty `framework/snesrecomp.patch`**. Whatever still needs a framework change is listed below as a
problem for upstream.

## State 2026-12-14: on hold until #450 is merged

Upstream main is `5307c635`. mstan's integration PR [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450)
(branch `integration/pr-review-20261213`, head `205e36c1`, open, mergeable) merges #401 and #405 as they were
(`3d2aaafd`, `527158ca`) together with nine other PRs, and lists #281 and #283 as superseded. The owner holds the move until
#450 is on main; then pin that main commit and run the sweep below again.

Measured on `205e36c1` with this port's glue (branch `hold/pr-450` of this repo) and an **empty** patch: replay 01 parts
from MesenCE at **NMI 38** (WRAM, VRAM, CGRAM, sound; OAM, ARAM and S-DSP from 320). At NMI 38 MesenCE has cleared VRAM
and set the scroll shadows (`$010E-$0118`), the recomp has not yet, and the stack (`$1FF0-$1FFB`) holds another
interrupted address: the game runs a step late, an interrupt or DMA timing difference, not a wrong byte. Against MesenCE's
kept hashes (`tests/recorded/local/final/01.crc`), 47 s.

**Problems that still need the framework** (three commits of ours, none in #401 as merged; local snesrecomp branch
`round3/after-450` = `205e36c1` + them, each applies cleanly):

| # | Commit | Problem | Without it |
|---|---|---|---|
| A | `75d9c687` (was `661f0409`, PR 13) | `SNESRECOMP_APU_REFERENCE=mesen` switches the SPC port edges and reset to MesenCE's, but the master clock rate stays bsnes' 21,477,272 (MesenCE: 21,477,270) | replay 01 WRAM and sound from NMI 320 |
| B | `9734f0e3` (was `d77689ad`) | the beam driver takes a general DMA's own clocks off the `$420B` write, but not the DRAM refresh stalls inside the transfer (`snes_refresh_charge`), so the NMI or H/V IRQ comes one instruction early ([nmi-recognition.md](../imperfections/nmi-recognition.md)) | `04-complete-run` WRAM at NMI 6,894; probably also the NMI 38 above (not yet proven) |
| C | `0055299f` (was `b61ac142`) | the raster journal replays register writes per whole line, so `$2100` bit 7 (display off) mid-line still draws the rest of that line ([picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)) | picture only, `04-complete-run` NMI 26,463 |

**Settled in glue** (no framework change needed; on `hold/pr-450`): `SNESRECOMP_APU_REFERENCE=mesen` set by `main.c`,
per-clock S-DSP forced on `dsp.c`/`dsp_clock.c` by CMakeLists (upstream forces the sample mixer in every native build: worth
raising as a per-title choice, but not a blocker), the joypad re-latch in `soe_compare_pad`, the `ppu2Mdr` and
`snes_regOpenBus` detection, the picture capture in turbo, the 08 state's field parity, recomp-ui pinned at `1374f4f`.

**When #450 is merged:**
1. Check main for A, B and C (upstream may have fixed them on its own); rebase `round3/after-450` onto main.
2. Pin main on `hold/pr-450` (`framework_pins.txt`, submodule), patch empty, regen, build; replay 01 against
   `tests/recorded/local/final/01.crc`. If it parts, bracket the first key; expected at NMI 38 (B?) or 320 (A).
3. Build with A, B and C as the patch and sweep every replay (01-08, 01-4m, 02-boy, `04-complete-run`) against the kept
   hashes. Open one upstream PR for A+B+C (needs the owner's OK to push), or ask mstan to fold them in.
4. Merge `hold/pr-450` into develop.

Legend: `[ ]` open, `[~]` started, `[x]` done.

---

## What broke, and why

Measured on main 79a2afb4 + #401 + #405 against MesenCE 2.2.1 (`compare.mts mesen recomp --verbose`, all regions).
It is not the C bindings: replay 01 parted at the same NMI with `SOE_HLE_ONLY=none` and with `--interpreted`.

| # | Symptom | Cause (upstream) | Fix |
|---|---|---|---|
| 1 | Replay 01 WRAM from NMI 4 (stack $1FF2: the NMI pushed $858F instead of $8592 in the `wait_for_nmi` spin); sound from NMI 1 | 14dadb65: the SPC700 meets the CPU at bsnes' port edges and starts at cycle 0; MesenCE's edges and 3-cycle reset only with `SNESRECOMP_APU_REFERENCE=mesen` | glue: `src/main.c` sets `SNESRECOMP_APU_REFERENCE=mesen` unless set |
| 2 | With 1: WRAM and sound from NMI 320 | c665594c: master clock rate 21,477,272 (bsnes) instead of MesenCE's 21,477,270, in both reference modes | framework: snesrecomp branch `round3/apu-mesen-clock` 161acf91 (on 79a2afb4, not pushed): the rate follows the switch; `tests/apu_master_rate_test.c` |
| 3 | With 1 and 2: S-DSP from NMI 1, ARAM from 366, WRAM from 1492 | Our PR 10 option `SNESRECOMP_HLE_DSP_MIX` was reverted in the burndown: `cmake/SnesBuildProfile.cmake` forces `SNESRECOMP_DSP_MIX_IMPL=NATIVE` in every hle build, and `tests/test_hle_dsp_mix_option.py` now asserts that | glue: `CMakeLists.txt` rewrites `SNESRECOMP_DSP_NATIVE_MIX=0` on `dsp.c`/`dsp_clock.c` after `include(runner.cmake)` (option `SOE_PER_CLOCK_DSP`, default ON) |
| 4 | Replay 02 WRAM at NMI 19,635 (`JOYPAD1_HELD+1` $80 vs $00: B one field late, in the flight) | a6e374b1: `$4218-$421B` return the automatic read's latch, and `RtlRunFrame` latches the host's (empty) pads again each host frame. Where line 225's read ran before the harness set the field's pad (NMI taken late, H 924, after a DMA), the latch stayed empty | glue: `soe_compare_pad` (src/game_rtl.c) calls `joypad_input_updated(g_snes)` after `joypad_set_pad`. Replay 02 identical to its end (23,756) with it, parts at 19,635 without ([auto-joypad-read.md](../imperfections/auto-joypad-read.md)) |
| 5 | Build: `recomp_launcher_set_game_version` undeclared | main's launcher needs a newer recomp-ui | pin recomp-ui to its master 1374f4f |
| 6 | Replay 04 (MesenCE state + reset): RNG seeds $0133-$013A at key 1 | 1dd84d2a renamed our `ppu2OpenBus` (#403) to `ppu1Mdr`/`ppu2Mdr`; the glue's CMake test for `ppu2OpenBus` missed, so the state's open bus was no longer loaded | glue: CMakeLists.txt detects `ppu2Mdr` (`SOE_HAVE_PPU_MDR`, `SOE_FW_PPU2_OPEN_BUS`); `soe_mesen_state.c` loads `ppu1OpenBus`/`ppu2OpenBus` ([mmo-reset-start.md](../imperfections/mmo-reset-start.md)) |
| 7 | Replay 05 WRAM at key 5,209 (`$1FEC` $80 vs $00; 03 at 38,661 looked the same) | Not the framework (in sync with `SOE_HLE_ONLY=none` and `--interpreted`): the bound C of `format_32bit_integer_to_decimal_ascii` set DB for its `PLB` but not N and Z, which the callee's `PHP` pushes ([bugs-and-todos.md](../bugs-and-todos.md)) | everscript-vscode 0.550.2 (`soe_nz8` after the DB); copied into src/bound-c |

With 1, 2, 3 and 5: replay 01 identical to MesenCE at every NMI in WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP and sound (9,000
keys; 2026-12-09). `ctest`: 8 of 9 passed (01 and 02 recorded, 01 widescreen, reset, save state, units).

## Open

- [x] 4: replay 02 identical to its end with the re-latch; 05 parted for another reason (7).
- [x] 04: cause 6; identical for 3,000 NMIs with the glue fix (full run: see the sweep below).
- [x] 06, 07: identical (final sweep below). 08: parted at NMI 26 (WRAM $1FE1) on every build; fixed 2026-12-10 (field parity of the loaded state).
- [ ] `replay_02_widescreen` (ctest) hung: timed out after 5,150 s, while plain 02 takes 34 s. Check whether it hangs on
      the old build too.
- [x] Pin (2026-12-09): `framework_pins.txt` + submodule at 79a2afb4 (`lib/` pins unchanged), recomp-ui 1374f4f, `framework/snesrecomp.patch` = #401 + #405 + `round3/apu-mesen-clock` (`git diff 79a2afb4 5d9a0612` of the combined branch `round2/develop2`; applies to a clean 79a2afb4).
- [x] `SNESRECOMP_HLE_DSP_MIX` removed from CMakeLists.txt.
- [x] Upstream: #401 was never updated; it went into #450 as `3d2aaafd` (without A, B, C; see the state above). Plan before (2026-12-09): fold `161acf91` into #401. Not yet built: the recomp against main + #401 alone (without #405; its CMake only detects #405's switch). Then raise 3 with upstream: a title compared with a cycle-accurate emulator needs the per-clock S-DSP with native code; the glue override is a stopgap.
- [x] Imperfections updated (auto-joypad-read.md, mmo-reset-start.md), lesson in bugs-and-todos.md, PR doc [../pr/13-apu-mesen-clock.md](13-apu-mesen-clock.md).
- [ ] Audit the other bound C that sets DB from a `PLB` and then calls without N/Z (cause 7's class; static scan, unproven): 8C/8CCE99, 8F/8FB434, 8FB1AC, 8FAAD3, 8FAA82, 8FB38E, 8FB2DE, 8FB31E, 90/90CD5C, 90894E, 91/91BB95, 9198EE (two places). A replay proves one only when it reaches it.
- [ ] Then: comment on #401 and #405, continue the C binding work ([readable-c.md](../todo/readable-c.md)).

## Final sweep (2026-12-10, on ef3bb309 + #401 + #405 + A, B, C): identical

Upstream moved on to main `ef3bb309`; the five commits rebased unchanged (snesrecomp `round2/final-ef3bb309` `e58a2fd7`),
`framework_pins.txt` and `framework/snesrecomp.patch` follow. Three faults of ours were left, none in the framework:
03 at NMI 69,701 ([auto-joypad-read.md](../imperfections/auto-joypad-read.md)), 08 from NMI 26
([mesen-state.md](../imperfections/mesen-state.md)), the picture
([picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)). With them fixed, every key to each movie's
end, against MesenCE's hashes in `tests/recorded/local/final/*.crc` (WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP, sound, picture
with `--fade`), SRAM against a live MesenCE:

| Replay | Keys | Result |
|---|---|---|
| 01 / 02 / 03 | 9,000 / 23,756 / 75,966 | identical |
| 04, 05, 06, 07, 08 (local) | 25,923 / 8,434 / 4,683 / 4,446 / 2,715 | identical |
| 01-4m, 02-boy (local evsmv) | 14,424 / 17,948 | identical |

The result files of this sweep were not kept (scratch); `04-complete-run` (311,006 keys) was started but its result never
recorded: before B and C it parted at NMI 6,894 (WRAM) and 26,463 (picture). The framework in this sweep was 7 commits on
`ef3bb309`: #401 x2, A, #405 x2, B, C (local branch `round3/final-ef3bb309`).

## First sweep (2026-12-09, superseded)

Build: main `af3c3453` + snesrecomp `round2/final` (= #401 + PR 13 + #405, five commits) + this glue (`rc-r2/build-final`
in session 995272251750's scratch). `compare.mts mesen recomp --regions wram,vram,cgram,oam,aram,dsp,sound,picture --fade
--verbose --keep-going`, every key to the movie's end; MesenCE's hashes kept in `tests/recorded/local/final/*.crc`
(stride 1, these 8 regions).

| Replay | Keys | Memories | Picture |
|---|---|---|---|
| 01 | 9,000 | all identical | differs (see below) |
| 02 | 23,756 | all identical | differs |
| 03 intro to Thraxx | 75,966 | all identical except WRAM at 69,701 (the pad bit known since f970cbfb) | differs |
| 04, 05, 06, 07 (local) | 25,923 / 8,434 / 4,683 / 4,446 | all identical | differs |
| 01-4m, 02-boy (local evsmv) | 14,424 / 17,948 | all identical | differs |
| 08 (local, Mode 7 state) | 2,715 | WRAM from 26, ARAM 71, S-DSP 75, CGRAM 1689 | differs |

ctest (without widescreen): 7 of 7 passed. snesrecomp ROM-free tests: see 09-native-region-paced.md.

**Picture: not comparable on main any more.** The picture hash differs between two runs of the same binary (01, from
key 71; also with `SNESRECOMP_RENDER_WORKERS=1`), so `CmpPicture`'s read of `ppu->renderBuffer` at the NMI meets a
buffer that is not final. The 11d58148 build was identical to MesenCE in picture (01, 200 keys). Not from the PRs: the
same with `--interpreted`, with and without `--fade`, with the glue's CGRAM fix off and with upstream's sprite commits
(8ef9bb10, b452a5e2) reverted. Next: find where main 79a2afb4 finishes a field's picture and hash it there.
- [x] Picture capture on main (2026-12-10: turbo skips drawing, above).
- [x] Glue: main's open-bus rule has no switch any more; CMakeLists.txt detects it by `snes_regOpenBus` (SOE_FW_HVBJOY_OPEN_BUS).
  The CGRAM write rule is gone upstream (5180ba20), so `soe_ppu_fixes.c` keeps doing it (CGRAM identical; it writes past
  the raster journal, harmless while the picture cannot be compared).
- Trap: `compare.mts --frames N` is not capped at the movie's end: a run with `--frames 400000` plays on for hours.

## Where the work is (2026-12-09)

Uncommitted, in a scratch worktree of this repo on develop 0f7c02c (session 995272251750); the glue diff is below so it
survives the scratch folder. The framework branch is a local branch of `../snesrecomp`.

Traps met on the way: replays run against `everscript-vscode/out/rom.sfc` disappeared when `out/` was cleaned (use any
copy of the US ROM); the disk filled up during builds (a build needs ~1.5 GB); a stopped sweep left a MesenCE process
running that slowed every later run; zsh does not split `$VAR` lists (run such loops under bash).

<details><summary>Glue diff (CMakeLists.txt, src/main.c, src/game_rtl.c)</summary>

```diff
diff --git a/CMakeLists.txt b/CMakeLists.txt
index 06f6176..c0d82ae 100644
--- a/CMakeLists.txt
+++ b/CMakeLists.txt
@@ -38,10 +38,24 @@ set(SNESRECOMP_ENABLE_MODS ON CACHE BOOL
 # Frameless entry into compiled resume: this game's frame driver stops the CPU often (refresh, vblank edges), so
 # without it most of the field loop runs interpreted.
 set(SNESRECOMP_AOT_FRAMELESS ON CACHE BOOL "Enter compiled resume variants where no frame was recorded")
-# The per-clock S-DSP in the native build: the sound driver reads ENDX and audio RAM back, and the sample-level mixer
-# parts replay 01 from MesenCE at NMI 1 (S-DSP), 366 (ARAM) and 1492 (WRAM).
-set(SNESRECOMP_HLE_DSP_MIX LLE CACHE STRING "DSP voice mixing of the hle and qa-stop builds (NATIVE or LLE)")
 include(${SNESRECOMP_ROOT}/runner/runner.cmake)
+# The per-clock S-DSP in the native build: the sound driver reads ENDX and audio RAM back, and the sample-level mixer
+# parts replay 01 from MesenCE at NMI 1 (S-DSP), 366 (ARAM) and 1492 (WRAM). snesrecomp's build profile forces the
+# sample-level mixer in every native build (SNESRECOMP_DSP_MIX_IMPL, no per-title choice since main 79a2afb4), so the
+# two S-DSP sources get the per-clock model here, where runner.cmake set the choice.
+option(SOE_PER_CLOCK_DSP "Run the per-clock S-DSP in the native build (MesenCE parity)" ON)
+if(SOE_PER_CLOCK_DSP)
+    foreach(_soe_dsp_source dsp.c dsp_clock.c)
+        set(_soe_dsp_file "${SNESRECOMP_ROOT}/runner/src/snes/${_soe_dsp_source}")
+        get_source_file_property(_soe_dsp_defs "${_soe_dsp_file}" COMPILE_DEFINITIONS)
+        if(NOT _soe_dsp_defs MATCHES "SNESRECOMP_DSP_NATIVE_MIX=")
+            message(FATAL_ERROR "runner.cmake no longer sets SNESRECOMP_DSP_NATIVE_MIX on ${_soe_dsp_source}")
+        endif()
+        list(TRANSFORM _soe_dsp_defs REPLACE "^SNESRECOMP_DSP_NATIVE_MIX=.*$" "SNESRECOMP_DSP_NATIVE_MIX=0")
+        set_source_files_properties("${_soe_dsp_file}" PROPERTIES COMPILE_DEFINITIONS "${_soe_dsp_defs}")
+    endforeach()
+    message(STATUS "Secret of Evermore: per-clock S-DSP in the native build")
+endif()
 
 add_executable(SecretOfEvermoreSNESRecomp
     ${SNESRECOMP_RUNNER_SOURCES}
diff --git a/src/game_rtl.c b/src/game_rtl.c
index 286275f..59d5c8f 100644
--- a/src/game_rtl.c
+++ b/src/game_rtl.c
@@ -132,6 +132,10 @@ void soe_compare_pad(uint64_t beam) {
     for (int i = 0; i < 12; i++) if (pad & (0x8000u >> i)) input |= (uint16_t)(1u << i);
     g_snes->input1_currentState = input;
     joypad_set_pad(0, input);
+    /* $4218-$421B return what the field's automatic read latched (snesrecomp main a6e374b1), not the live pad. An NMI
+     * taken after that read (a DMA at the vblank's start holds the CPU past it: replay 02's flight, NMI 19,635) set
+     * this field's pad too late for the latch: latch it again, as the runner does for the host's pads. */
+    joypad_input_updated(g_snes);
 }
 
 static void load_start(const char *variable, uint8_t *to, size_t size) {
diff --git a/src/main.c b/src/main.c
index 9079c5e..374d1ba 100644
--- a/src/main.c
+++ b/src/main.c
@@ -92,5 +92,16 @@ int main(int argc, char **argv)
 {
     /* Frameless entry into compiled resume is a framework build option now (SNESRECOMP_AOT_FRAMELESS, set in
      * CMakeLists.txt). */
+    /* The SPC700 meets the CPU at MesenCE's port edges, with its 3-cycle reset and master clock rate, not bsnes' (the
+     * framework's default since main 79a2afb4): with bsnes' the sound differs from MesenCE from NMI 1 of replay 01 and
+     * WRAM from NMI 4. Read on the APU's first reset, so set before the host starts; an explicit value (an A/B run)
+     * wins. */
+    if (!getenv("SNESRECOMP_APU_REFERENCE")) {
+#ifdef _WIN32
+        _putenv_s("SNESRECOMP_APU_REFERENCE", "mesen");
+#else
+        setenv("SNESRECOMP_APU_REFERENCE", "mesen", 0);
+#endif
+    }
     return snesrecomp_desktop_main(&kGameHost, argc, argv);
 }
```

</details>
