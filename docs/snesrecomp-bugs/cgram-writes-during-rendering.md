# CGRAM Writes during Rendering Go to the CPU's Address

**Kind:** missing hardware behaviour, documented in the source. **Where:** `runner/src/snes/ppu.c`, `$2122`.

**What main does:** stores at the CGRAM address. A rule of ours was removed (`5180ba20`) because it did not know which
colour the PPU was reading and damaged live palettes in other games. **What MesenCE does:** outside vblank, forced blank
and H-blank the write goes to the colour being read.

**Evidence and glue:** [../imperfections/cgram-writes-during-rendering.md](../imperfections/cgram-writes-during-rendering.md):
`src/soe_ppu_fixes.c` does it for DMA, with colour 0 as the target.

**Proposal:** needs the PPU's palette address per dot. A ticket with the evidence first, not a PR.
