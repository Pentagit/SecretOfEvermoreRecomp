# CGRAM Writes During Rendering

**Status:** fixed for DMA in our glue (`src/soe_ppu_fixes.c`: `cgram_dma_slot`), with colour 0 as the target (Limits). Every
replay's CGRAM and picture are identical to MesenCE with it (2026-12-10).

## What MesenCE does
`SnesPpu::Write` `$2122`: outside vblank, forced blank and H-blank (`CanAccessCgram`: H<88, H>=1096), a write goes to the colour
the PPU is reading at that moment (`InternalCgramAddress`), not to the CGRAM address. The address counts on either way. It also
drops bit 7 of the high byte.

## What snesrecomp does
Every write goes to the CGRAM address, and it keeps bit 7.

## Effect
At key 2991 of replay i05 a fade's DMA of 240 zero colours runs into visible lines 25-28, brightness 1. 349 of its 480 bytes fall
outside the window on MesenCE, all with colour 0 as the PPU's colour. Ours cleared all of them: 276 bytes differed from key 2992 to
3065, until the game wrote the palette again.

## Fix
`snes_set_master_clock_charge_hook` runs before every slot of a `$420B` transfer (`charge_dma`, `cgram_dma_slot`). The first
byte lands 24 clocks after the 8-clock alignment, then 8 each, 40 more at a refresh point (measured: of 16, 20, 24, 28 only
24 is exact). Before a colour whose second byte lands outside the window, the glue writes `$2121 = 0`, and after it `$2121` =
the next address. A slot always follows the last byte (the transfer's tail), so the address is right when the CPU goes on.

Until 2026-12-10 the glue put CGRAM right after the slice instead. The framework's raster journal, which draws the picture
later, had then already recorded the colours at the CPU's address: `04-complete-run`, NMI 26,463, the last field of a fade,
drew lines 12-15 with a black palette while CGRAM was equal. Through `$2121` the journal holds the redirect too.

Upstream had a partial rule for this and took it out (`5180ba20`: writes stay on the CPU's address until the PPU's address is
modelled), so it stays in the glue.

Bit 7 of the high byte: the framework drops it (`SNESRECOMP_CGRAM_15BIT`).

Since main `dc473ae0` a DMA starts at the CPU's next bus cycle, and the framework keeps that clock (`dmaGrantClock`). The glue
takes it from there (`dma_start_clock`); its own 30-clock lead on top put the bytes late, and replays i05 (key 2,992) and i08 (1,689)
parted in CGRAM until 2026-12-22.

## Limits
- The colour the PPU reads needs the pixel, which a per-line renderer does not have. Colour 0 is what all 349 writes measured
  did, with layers on main and sub screen; a scene with another colour there would differ in that one colour.
- CPU writes to `$2122` during rendering are not covered: none were seen in the keys measured (2985-3070, 3148-3151).
- A transfer that starts with a colour's second byte cannot go through `$2121` (it resets the byte latch): CGRAM is right then,
  the picture of that one colour not. None has been met.
