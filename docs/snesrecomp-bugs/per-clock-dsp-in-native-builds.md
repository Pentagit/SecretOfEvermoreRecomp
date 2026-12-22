# No Per-Clock S-DSP in a Native Build

**Kind:** option missing. **Where:** `cmake/SnesBuildProfile.cmake`, `SNESRECOMP_DSP_MIX_IMPL`.

**What main does:** forces the sample-level mixer (`NATIVE`) in every native build; the per-clock S-DSP exists only in the
LLE profile. Our option for it (#402) was merged and then reverted on purpose. **What MesenCE does:** per clock. The
sound driver reads ENDX and audio RAM back, so the difference reaches the game.

**Evidence:** on main `79a2afb4` replay 01 parted at NMI 1 (S-DSP), 366 (ARAM) and 1,492 (WRAM) without it.

**Our glue:** `CMakeLists.txt`, `SOE_PER_CLOCK_DSP`: sets `SNESRECOMP_DSP_NATIVE_MIX=0` on `dsp.c` and `dsp_clock.c`. It
stops with an error when `runner.cmake` no longer sets that define.

**Proposal:** a per-title choice. Upstream decided against it once, so ask before writing the PR.
