# The Automatic Joypad Read's Busy Window

**Status:** fixed in snesrecomp by PR 6 ([../pr/06-frame-driver.md](../pr/06-frame-driver.md)): `$4212` bit 0 at the access in `snes.c`, `SNESRECOMP_HVBJOY_EXACT`, 2026-11-11; our glue no longer does it. Earlier: fixed in our frame driver (`src/soe_frame_driver.c`, `auto_joypad_begin`), 2026-10-30; the rule
corrected with PR 1 (2026-10-31, below).

## What hardware does (MesenCE)
`InternalRegisters::SetAutoJoypadReadClock` runs when a field ends (V=225). The read starts at the first multiple
of 256 master clocks at least 130 clocks later, and `$4212` bit 0 stays set for 4224 clocks from there.
`ProcessAutoJoypad` evaluates the bit at the read's clock. That clock is 2 clocks into the access cycle, which for
`BIT $4212` (absolute, 3 fetches at 6) is 20 clocks after the instruction starts.

## What the recomp did
snesrecomp's beam sets a 4224-clock timer at V=225 H=0 (`snes.c`, `snes_advance_beam`). That is 130–385 clocks
earlier than MesenCE, depending on the master clock modulo 256. The interpreter also reads a register at the
instruction's start clock, because it adds the instruction's clocks after running it. The game's NMI handler waits
for the read to finish at `$80:8473` (`LDA #1 / BIT $4212 / BNE`), 42 clocks a pass, so the wait ended up to 9
passes early. In fields where the field-length alignment had moved H off 0, the timer was not set at all.

## Fix
Once the beam has crossed V=225, the driver sets `g_snes->autoJoyTimer` so that it runs out at MesenCE's end,
minus the 20-clock read lead. The NMI path syncs the beam first, so the timer is right before the handler runs.
Simplification: from V=225 to the 256-clock start point the bit already reads as set. The game only polls it
later in the handler.

## Evidence
MesenCE `$4212` read callbacks in frames 200 and 245 of `i01-no-inputs-4m.evsmv`: bit 0 reads 1 up to 34 clocks
before the computed end and 0 at 8 clocks after it. The one-frame trace diff (MesenCE exec callbacks against
`SNESRECOMP_CYC_WATCH`) matched the handler instruction for instruction in both frames after the fix.

## Correction (2026-10-31, with PR 1)
The rule above was measured on two frames and is wrong in its parts; they cancelled out in most frames. MesenCE's
`internalRegisters.autoReadClockStart`, read at every NMI from 2 to 330 of `i01-no-inputs-4m.evsmv`:
- every start is 128 past a multiple of 256 (not on the multiple), at least 3 clocks after MesenCE's line 225 began;
- `$4212` bit 0 reads busy for 4352 clocks (17 × 256) from there, as the interpreter samples it (start clock, 20-clock
  lead), not 4224;
- MesenCE's line 225 starts at `field_end(k)`. In the fields whose short line our driver takes at V=225, the beam's
  line 225 starts 4 clocks earlier (short-scanline.md), and that parity decided the borderline frames.

The old rule (multiple of 256, ≥ 130 clocks, 4224) ended the window at the same clock whenever the 128-clock grid
offset went one way, and 256 clocks early when it went the other: frame 108, where the NMI handler's wait at
`$80:8473` left one pass early. With the corrected rule every NMI from 2 to 319 has MesenCE's clock and interrupted
address (all interpreted).

## A frame that starts past line 0 (2026-11-04)
A DMA that runs through all of vblank starts the next host frame on line 29 (NMI 3065 of replay i05). The driver counted back to
line 225 only from lines above it, took line 29 for line 225 and held the bit about 90,000 clocks too long. It now counts across the wrap.


## Since main 79a2afb4: `$4218-$421B` from the latch (2026-12-09)
Upstream a6e374b1 returns the automatic read's latch from `$4218-$421B`, not the live pad, and `RtlRunFrame` publishes the
host's pads at each host frame's start and latches them again (`joypad_input_updated`). In a compare the host has no pads, so
that latch is empty. The harness sets the replay's pad for the field at the frame's start and as the NMI is taken
(`soe_compare_pad`). When line 225's read had already run before that (replay 02, NMI 19,635: a DMA at the vblank's start
took the NMI late, H 924), the field latched the host's empty pad and the game saw B one field late. `soe_compare_pad` now
latches again after setting the pad, as the runner does with the host's. Replay 02 is identical to MesenCE to its end with it.

Left: MesenCE keeps the previous field's latch until the read starts and then shifts the new bits in over 4,352 clocks; the
recomp's latch shows the new field's pad from the frame's start. A read of `$4218` between the vblank's start and the end
of the read would differ. The NMI handler waits for `$4212` bit 0 at `$80:8473` (above); whether every read of the pad
comes after that wait is not checked, but replays 01-08 show no such difference.

## A read that did not run keeps the old latch (2026-12-10)
The re-latch above ran at every NMI, also in a field whose automatic read never ran. Replay 03, NMI 69,701: after a load
the game writes `$4200 = $81` on line 240, past the field's decision on line 225, and the NMI follows 118 clocks later. MesenCE
logs the handler reading `$4219 = $09`, the latch of the field before the load, though the pad had changed to `$08`; ours
latched `$08`. Now `soe_compare_pad` puts back the latch the last host frame left (the runner overwrites it with the
host's empty pads at each host frame) and takes the field's pad only when that field's read has run: its decision clock
has passed and `$4200` bit 0 was on before it (`AutoReadRan` in `src/game_rtl.c`). 69,701 was the last key of 03 that differed.
