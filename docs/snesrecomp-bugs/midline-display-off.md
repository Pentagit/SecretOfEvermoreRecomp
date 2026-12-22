# Turning the Display Off Mid-Line Still Draws the Whole Line

**Kind:** bug, picture only. **Where:** `runner/src/snes/ppu.c`, the raster journal.

**What main does:** replays register writes by whole lines, so a line during which the CPU sets `$2100` bit 7 is drawn to
its end. **What MesenCE does:** stops at the pixel the write reached: a write at V=15, H=640 leaves pixels 0-139.

**Evidence:** the last field of a fade, `04-complete-run` NMI 26,463; memory equal. Re-measured on main `7ef57e08`
(2026-12-22): without our rule (`SOE_MESEN_RULES=r`) the picture parts at that NMI.

**Our glue:** `src/soe_mesen_rules.c`, `note_blank` and `soe_mesen_rules_picture_drawn`: notes the pixel and darkens the
rest of the line after the field is drawn. The HD Mode 7 picture keeps the whole line.

**Proposal:** the journal entry keeps the pixel. Local snesrecomp branch `round4/mesen-parity`, `38f87034`, with
`tests/ppu/ppu_midline_blank_test.c`. **Glue goes when** main has it (harmless twice).
