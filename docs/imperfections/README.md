# Imperfections: Where the Recomp Differed from MesenCE

Each file is one way the recomp differed from MesenCE 2.2.1, the reference ([../reference-emulators.md](../reference-emulators.md)):
what it is, how it was measured, and how it was fixed or what would fix it. A fix is in one of two places: our glue
(`src/`; the frame-driver rules that were ours went upstream with PR 6, #284, merged 2026-11-21), or snesrecomp itself, through our
pull requests ([../pr/README.md](../pr/README.md)); what main still lacks: [../snesrecomp-bugs/](../snesrecomp-bugs/progress.md). With all of them, the committed replays match MesenCE at every NMI
([../testing.md](../testing.md)).

Ordered as found. "Fixed in PR n" means in the framework patch, as pull request n of [../pr/README.md](../pr/README.md).

| Imperfection | Where | Effect | Status |
|---|---|---|---|
| [late-nmi.md](late-nmi.md) | snesrecomp frame driver | NMI enabled inside vblank never delivered: the NMI count one behind from frame 5, again at 6 loads | fixed in our frame driver; upstream since PR 6 (#284, merged) |
| [sampling-point.md](sampling-point.md) | the comparison | a frame's end is a different moment on the two sides | solved: both sample at NMI entry |
| [short-scanline.md](short-scanline.md) | snesrecomp beam | no 1360-clock line 240 every other field (+2 clocks a field); CPU started at clock 0, not 186; fields a long DMA crosses kept 357,368 clocks (the attract seed at NMI 11986) | fixed in our frame driver (alignment at any H since 2026-10-30, after each slice since 2026-11-03); upstream since PR 6 (#284, merged) |
| [apu-time-in-long-frames.md](apu-time-in-long-frames.md) | snesrecomp APU timing | SPC700 got no time before the first port write: the boot upload waited 46,700 clocks | fixed in our glue |
| [interrupt-cost.md](interrupt-cost.md) | snesrecomp frame driver | the 8-cycle interrupt sequence uncharged: handlers 60 clocks early | fixed in our frame driver; upstream since PR 6 (#284, merged) |
| [dram-refresh.md](dram-refresh.md) | snesrecomp runtime | refresh 0.09 % short and at no fixed beam position | fixed in our frame driver; upstream since PR 6 (#284, merged) |
| [spc-clock-rate.md](spc-clock-rate.md) | snesrecomp APU constant | SPC700 0.16 % fast; later 9.3e-8 off (bsnes' rate) | the first upstream since PR 6; the second in our glue ([../snesrecomp-bugs/apu-clock-rate.md](../snesrecomp-bugs/apu-clock-rate.md)) |
| [auto-joypad-read.md](auto-joypad-read.md) | snesrecomp beam | `$4212` bit 0 busy from V=225, not from MesenCE's 256-clock point: the NMI handler's wait up to 9 passes short | fixed in our frame driver; upstream since PR 6 (#284, merged) |
| [nmi-recognition.md](nmi-recognition.md) | snesrecomp frame driver | NMI taken after the first instruction past V=225, not after the first with a cycle from V=225+6 | fixed in our frame driver; upstream since PR 6 (#284, merged); a DMA's refresh stalls (one instruction early at NMI 6,894 of `04-complete-run`) fixed in PR 9 (#401) |
| [apu-port-handshake.md](apu-port-handshake.md) | snesrecomp SPC700 model | SPC instructions do their port accesses on their first cycle: 55 % of sound-port handshakes take one poll pass more or fewer | fixed in PR 1 |
| [dma-overhead.md](dma-overhead.md) | snesrecomp DMA | start/end alignment 2–8 clocks off per DMA; an empty `$420B` write costs 12 | fixed in PR 1 (rule measured) |
| [refresh-before-access.md](refresh-before-access.md) | our frame driver | a refresh stall inside an instruction came after its port access | fixed in our frame driver; upstream since PR 6 (#284, merged) |
| [port-word-writes.md](port-word-writes.md) | snesrecomp port writes | a 16-bit port write lands both bytes at once, high first | fixed in PR 1 (per-byte clocks, queue in time order) |
| [dsp-timing.md](dsp-timing.md) | snesrecomp S-DSP | per-sample DSP: key-on, ENDX and envelope steps off; directory reads not at their clock | fixed in PR 1 (per-clock S-DSP, timer phase) |
| [compiled-cycle-charges.md](compiled-cycle-charges.md) | snesrecomp recompiler | compiled code billed at code speed, charged before its accesses, deadline per block: native exact only to NMI 1 | fixed in our patch (PR 3, obsolete); upstream: `--instruction-blocks --region-paced` (#250/#251) |
| [hv-counter-latch.md](hv-counter-latch.md) | snesrecomp PPU | `$2137` latched always, reset the `$213C/$213D` flip-flops, read 0; `$2138`/`$213B` during rendering read the CPU's address | fixed in PR 1 ([#241](https://github.com/RetroPortingToolKit/snesrecomp/pull/241), merged; latch) and PR 2 ([#278](https://github.com/RetroPortingToolKit/snesrecomp/pull/278), merged `80f6adfb`; reads during rendering) |
| [host-frames-and-fields.md](host-frames-and-fields.md) | snesrecomp frame driver, our compare glue | a long DMA packs several fields into one host frame: replay input lands late; from field 89,342 every pad a field early | solved for replays: input goes by field, counted with the mean field length (2026-12-10) |
| [mesen-state.md](mesen-state.md) | the comparison | a MesenCE save state as the start of a run, taken over whole | works: a local replay from a state identical to its end |
| [mmo-reset-start.md](mmo-reset-start.md) | the comparison | a MesenCE movie's start is a reset of a running console | fixed in PR 11 (#403, open: PPU2 open bus, late auto-read enable); on plain main it differs from key 1 |
| [cgram-read-open-bus.md](cgram-read-open-bus.md) | snesrecomp PPU | `$213B` high byte's bit 7 is 0, not the PPU2 open bus | fixed for DMA reads in our glue (`src/soe_ppu_fixes.c`) |
| [vblank-flag-at-access.md](vblank-flag-at-access.md) | snesrecomp registers | `$4212` bit 7 read at the instruction's start, bits 1-5 read 0 | fixed in our frame driver (bit 7) and `src/soe_ppu_fixes.c` (bits 1-5) |
| [vram-writes-during-rendering.md](vram-writes-during-rendering.md) | snesrecomp PPU | VRAM writes outside vblank are stored, not dropped | fixed for DMA in our glue (`src/soe_ppu_fixes.c`) |
| [fade-rounding.md](fade-rounding.md) | snesrecomp PPU | below full brightness a pixel differs by one 5-bit step: snesrecomp rounds (bsnes), MesenCE truncates | explained: MesenCE's rule (`--fade`, PR 5, [#281](https://github.com/RetroPortingToolKit/snesrecomp/pull/281), changes requested) removes every brightness difference; on `4175d146` 140 (01) and 58 (02) pictures still differed for another reason, fixed 2026-12-05 (PR 12) |
| [dsp-endx-read.md](dsp-endx-read.md) | snesrecomp S-DSP | an SPC700 read sees a voice's ENDX bit a clock early: single keys of `sound`, once of ARAM | open |
| [dsp-brr-offset-reset.md](dsp-brr-offset-reset.md) | snesrecomp S-DSP | a voice's BRR offset starts at 0, not 1, until its first key-on | fixed in our glue (power-on value); framework fix in PR 10 (#402, open) |
| [mesen-rom-mirror.md](mesen-rom-mirror.md) | MesenCE | its 4th MB is one file page over and over | copied in compare runs only |
| [cgram-writes-during-rendering.md](cgram-writes-during-rendering.md) | snesrecomp PPU | CGRAM writes during rendering go to the CGRAM address, not the colour being read | fixed for DMA in our glue (`src/soe_ppu_fixes.c`), colour 0 as measured; through `$2121` since 2026-12-10, so the picture has it too |
| [picture-with-equal-memory.md](picture-with-equal-memory.md) | snesrecomp raster journal | with `--fade`, 140 (01) and 58 (02) pictures differ while every RAM is equal: objects dark, a door tile change a frame late | fixed in PR 12 (16-bit VRAM stores through the byte path); since 2026-12-10 compare runs draw every field (turbo skips drawing); a line blanked part way fixed in PR 9 (#401) |
| [sprite-limits-in-compare.md](sprite-limits-in-compare.md) | our compare runs | snesrecomp's default `NoSpriteLimits = 1` drew a sliver the PPU drops (replay i07, 3 NMIs) | fixed in our glue (compare runs keep the limits) |

## Open risk (not measured as a difference)
The seed export flags 208 pushed-address returns (`# pushed-address return ...` in `recomp/bank*.cfg`). A
compiled routine that such a return lands in breaks, as the script scheduler `$8C:CFFD` did
([../bugs-and-todos.md](../bugs-and-todos.md) §2); only that one is excluded so far, `$8F:9817` is suspected.

## How to measure
[../testing.md](../testing.md) runs the replays against MesenCE. To find where two runs part, clock by clock: the probes in
[../../tools/compare/README.md](../../tools/compare/README.md) (each NMI's clock and interrupted address, one frame
instruction by instruction, the sound-port handshakes).
