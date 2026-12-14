# Todo: Moving to snesrecomp main 79a2afb4

**Goal (owner, 2026-12-09):** the recomp on current upstream main plus our two open PRs (#401, #405) syncs with MesenCE on
every replay again, every memory at every NMI. Then comment on the PRs and continue the C binding work.

Upstream merged PRs 10, 11 and 12 of round 2 (#402 S-DSP, #403 registers, #404 VRAM word) as they were, in its burndown
merge #437 (72cecbd6), together with about 40 timing commits from other contributors, most of them aimed at bsnes.
#401 (region-paced I/O + frameless entry) and #405 (brightness) are rebased onto 79a2afb4 and pushed to the fork
(3d2aaafd, 527158ca). The pin here is still 11d58148 + `framework/snesrecomp.patch`.

## State 2026-12-14: on hold until #450 is merged

Upstream's integration PR [#450](https://github.com/RetroPortingToolKit/snesrecomp/pull/450) (head `205e36c1`, open)
merges #401 and #405 as they were; main (`5307c635`) does not have them yet, so the owner holds the move until #450 is on
main. Goal: an **empty** `framework/snesrecomp.patch`. On `205e36c1` with an empty patch, replay 01 parts from MesenCE at
NMI 38; three framework commits of ours are still needed (A: MesenCE's clock rate under the mesen reference, B: a DMA's
refresh stalls before the NMI, C: `$2100` display-off mid-line; snesrecomp local branch `round3/after-450`). The glue of
the 2026-12-09/10 sweep, the pins and the full problem list are on this repo's local branch `hold/pr-450` (this file
there); merge it into develop once #450 is on main and the sweep passes.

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
| 4 | Replay 02 WRAM at NMI 19,635 (`JOYPAD1_HELD+1` $80 vs $00: B one field late, in the flight); 03 at 38,661 and 05 at 5,209 (stack byte $80 vs $00), probably the same | a6e374b1: `$4218-$421B` return the automatic read's latch, not the live pad. The compare harness sets a field's pad when its NMI is taken; an NMI taken after the read (DMA at the vblank's start) is too late for the latch | glue: `soe_compare_pad` (src/game_rtl.c) calls `joypad_input_updated(g_snes)` after `joypad_set_pad`: replay 02 identical to MesenCE at all 23,756 NMIs, every memory |
| 5 | Build: `recomp_launcher_set_game_version` undeclared | main's launcher needs a newer recomp-ui | pin recomp-ui to its master 1374f4f |

With 1, 2, 3 and 5: replay 01 identical to MesenCE at every NMI in WRAM, VRAM, CGRAM, OAM, ARAM, S-DSP and sound (9,000
keys; 2026-12-09). `ctest`: 8 of 9 passed (01 and 02 recorded, 01 widescreen, reset, save state, units).

## Open

- [x] 4: replay 02 to its end with the re-latch: every memory identical at all 23,756 NMIs (2026-12-09).
- [~] 03 and 05 with the re-latch.
- [ ] 04 (`local/04-newgame-flowers.mmo`, MesenCE state + reset): RNG seeds $0133-$013A differ at NMI 1. Synced on the
      round-2 build (11d58148). Suspects: the reset path of the SPC (14dadb65 changed `apu_reset`), the state loader
      (`src/soe_mesen_state.c`: `load_apu`, `finish_spc_opcode`) against main's APU fields (port clock re-anchoring).
- [ ] 06, 07, 08 (local): not measured on the new base yet (runs cut by a time limit).
- [ ] `replay_02_widescreen` (ctest) hung: timed out after 5,150 s, while plain 02 takes 34 s. Check whether it hangs on
      the old build too.
- [ ] Pin: `framework_pins.txt` + submodule to 79a2afb4, `recomp-net`/`retcomm-rbengine` to its `lib/` commits,
      recomp-ui to 1374f4f, `framework/snesrecomp.patch` = #401 + #405 + `round3/apu-mesen-clock`
      (docs/framework.md, "Moving to a new framework state"); regen; ctest; replay 01 against MesenCE.
- [ ] Remove `SNESRECOMP_HLE_DSP_MIX` from CMakeLists.txt (no longer read upstream) once 3 is in.
- [ ] Upstream: open a PR for `round3/apu-mesen-clock` (needs the owner's OK to push), and raise 3 with upstream: a
      title compared with a cycle-accurate emulator needs the per-clock S-DSP with native code; the glue override is a
      stopgap. Docs: `docs/pr/13-*.md`, the PR tracker.
- [ ] Imperfection files for what stays (docs/imperfections/), lessons in bugs-and-todos.md.
- [ ] Then: comment on #401 and #405, continue the C binding work ([readable-c.md](readable-c.md)).

## Where the work is (2026-12-09)

Uncommitted, in a scratch worktree of this repo on develop 0f7c02c (session 995272251750); the glue diff is below so it
survives the scratch folder. The framework branch is a local branch of `../snesrecomp`.

Traps met on the way: `compare.mts --frames N` runs MesenCE to N even past the movie's end (leave it out for a whole replay); replays run against `everscript-vscode/out/rom.sfc` disappeared when `out/` was cleaned (use any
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
