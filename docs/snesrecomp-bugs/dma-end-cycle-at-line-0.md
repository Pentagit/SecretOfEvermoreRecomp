# A DMA Held Back at Line 0 Waits for the Wrong CPU Cycle

**Kind:** bug, 2 clocks, then the whole game's timing. **Where:** `runner/src/snes/snes.c`, the `$420B` write.

**What main does:** a DMA stops the second CPU cycle after its `$420B` write and ends with a wait that completes a whole number
of that cycle's lengths (`snes_dma_halt_clocks`, `preempted`). When the HDMA set-up event at the start of line 0 (H = 12 + the
line's start & 7, also with no HDMA channel on) holds the DMA back one or two cycles, main moves the start by 6 clocks each, but
keeps `preempted` from the second cycle.

**What MesenCE does:** the wait fits the cycle the DMA really stops, the third or fourth (`ProcessPendingTransfers`,
`SyncEndDma`), and a longer cycle passed on the way moves the start by its own length.

**Evidence:** `04-complete-run` NMI 123,412: `STA $420B` at `$80:867C`, line 261, H=1350; the event falls in the second cycle
after the write. The next instruction is `DEC $0F3A`, whose fourth cycle reads WRAM (8 clocks). MesenCE waits 4 clocks at the
end, main 2. The next DMA then starts on another alignment (6 clocks), so the NMI is taken 4 clocks late, and the run parts at
NMI 123,414: the S-DSP's state first, WRAM `$1FEE` (an interrupted address) one NMI later.

**Our glue:** `src/soe_mesen_rules.c`, rule `d`: recognises the delay from the DMA's start, reads the next instruction's
cycles and works the waits out again. Off with `SOE_MESEN_RULES=rb`.

**Proposal:** the bridge's `SnesDmaEdge` gives the speeds of the four cycles after the write instead of two, and the delay
picks the one it stops. **Glue goes when** main has it (it then finds the same numbers: harmless twice).

**Seen beside it, read only, not measured:** HDMA inside a running general DMA costs its work + 8 clocks on MesenCE and the
end wait counts those clocks; main charges work + 18 and works the wait out before. No compared replay has parted there.
