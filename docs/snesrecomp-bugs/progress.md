# snesrecomp Bugs: Progress

Framework: plain upstream main `7ef57e08` (2026-12-22, includes #450 with our #401 and #405), empty `framework/snesrecomp.patch`.

| Ticket | Kind | Made up in our glue | Fix written | Upstream | Next step |
|---|---|---|---|---|---|
| [apu-clock-rate.md](apu-clock-rate.md) | option | yes, replay 01 needs it from NMI 320 | `39e1014c`, with test | not raised | PR: the rate follows `SNESRECOMP_APU_REFERENCE` |
| [midline-display-off.md](midline-display-off.md) | bug, picture | yes, `04-complete-run` needs it at NMI 26,463 | `38f87034`, with test | not raised | PR |
| [dma-end-cycle-at-line-0.md](dma-end-cycle-at-line-0.md) | bug, timing | yes, `04-complete-run` needs it at NMI 123,412 | no | not raised | PR |
| [nmi-after-interpreted-dma.md](nmi-after-interpreted-dma.md) | bug, timing | yes, interpreted runs need it: 01 at NMI 3,876, 02 at 3,221 | no | not raised | PR |
| [per-clock-dsp-in-native-builds.md](per-clock-dsp-in-native-builds.md) | option | yes, by CMake | no (our #402 option was reverted) | decided against once | ask first |
| [cgram-writes-during-rendering.md](cgram-writes-during-rendering.md) | missing behaviour | for DMA, colour 0 | no | known in their source | issue with the evidence |
| [reset-keeps-cpu-registers.md](reset-keeps-cpu-registers.md) | bug | yes | no | not raised | PR |
| [resume-table-tie-by-name.md](resume-table-tie-by-name.md) | generator | not needed | no | not raised | PR, one line |
| [getenv-per-interpreter-entry.md](getenv-per-interpreter-entry.md) | speed | not needed | no | not raised | PR, one line |
| [hash-key-in-config.md](hash-key-in-config.md) | bug | no | no | not raised | PR |
| [aot-io-dma-grant.md](aot-io-dma-grant.md) | contract | yes, stays | no | not raised | ask first |
| [fetch-toolchain-unzip.md](fetch-toolchain-unzip.md) | CI tooling | yes, in `build.yml` | no | not raised | PR |
| [dma-refresh-nmi.md](dma-refresh-nmi.md) | bug | removed | — | **fixed on main** (`dc473ae0`) | done |

The written fixes are commits of the local snesrecomp branch `round4/mesen-parity` on `7ef57e08`; nothing is pushed.

Fixed upstream, checked in the source on 2026-12-22, no file: an empty `$420B` write charged as a DMA; CGRAM's 16th bit; the
save root cut at 96 bytes (now 256).

## Sync on this framework (2026-12-22)

Plain main `7ef57e08`, our glue, every C binding on, against MesenCE's recorded hashes at every NMI: WRAM, VRAM, CGRAM, OAM, ARAM,
S-DSP, sound and the picture (`--fade`); SRAM too for `04-complete-run`.

| Replay | NMIs | Result |
|---|---|---|
| 01, i02, i04, i05, i06, i07, i08 | 9,000 / 17,948 / 25,923 / 8,434 / 4,683 / 4,446 / 2,715 | identical to the end |
| 02, 03, i01 | 23,756 / 75,966 / 14,424 | identical to the end |
| `04-complete-run` | 311,006 | identical to the end, from power-on in one run (30 min) |

All on one build. The first full run parted at NMI 123,414: [dma-end-cycle-at-line-0.md](dma-end-cycle-at-line-0.md).

`ctest` 10 of 10, both widescreen replays included. Replay 01: native 99.86 %, C 64.87 % (75.35 % on 2026-12-09, on the old framework: more
entries of the C routines are declined because the slice's deadline is too near; why is open).
