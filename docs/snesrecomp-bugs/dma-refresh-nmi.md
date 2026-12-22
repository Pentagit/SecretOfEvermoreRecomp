# An NMI Came One Instruction Early after a DMA (fixed on main)

**Kind:** bug, no longer reproduces on main `7ef57e08` (2026-12-22). No ticket needed. **Where it was:**
`runner/src/beam_frame_driver.c`, `finish_nmi_approach`.

**What it was:** the driver took a general DMA's clocks off the `$420B` write that started it, but not the DRAM refresh stalls
inside the transfer (40 clocks a line), so a write shortly before V=225 looked like one that saw the NMI line. `STA $420B` at
`$90:93FF`, then `REP #$20`: MesenCE takes the NMI after the `REP`. `04-complete-run` parted at NMI 6,894.

**Why it is gone:** since `dc473ae0` a DMA starts at the CPU's next bus cycle, so its clocks are no longer the write's.
Measured: `04-complete-run` in sync past NMI 6,894 with our rule off (to 9,000). The rule was removed from the glue the same day.

**If it comes back:** our old framework fix with its test is the local snesrecomp branch `round4/mesen-parity`, `4a59f98d`.
