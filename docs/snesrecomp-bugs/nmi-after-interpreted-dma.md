# The NMI Comes One Instruction Late After an Interpreted DMA

**Kind:** bug, one instruction (28 clocks where it was found), then the whole game's timing. Interpreted code only.
**Where:** the beam frame driver's end of an NMI approach, with `g_snes_dma_charged` (`runner/src/snes/snes.c`).

**What main does:** the driver takes the NMI after the last instruction only if that one's last cycle started late enough. It
takes off the clocks of any DMA charged since the instruction was reported, as those of the instruction's own `$420B` write.
The interpreter reports an instruction before its opcode fetch. A DMA the instruction before asked for is still pending then and
runs in that fetch, so it is charged after the report although it lies before the instruction's last cycle. Taking it off puts
that cycle too early, and one more instruction runs before the NMI. Compiled code reports after the fetch and is right.

**What MesenCE does:** the NMI follows the instruction in whose first cycle the DMA ran, if its last cycle starts at H=6 or later.

**Evidence:** all interpreted, every NMI, against MesenCE's recorded hashes: replay 02 first parts at key 3,221, replay 01 at 3,876
(`STA $420B`, then `REP #$20`). Native runs of both are in sync, which is why the tests never showed it.

**Our glue:** `src/soe_mesen_rules.c`, rule `n`: when a DMA was pending as the last instruction was reported, the charged total goes
back to its value at the report before the driver looks. With it both replays are in sync to their ends, all interpreted. Off
with `SOE_MESEN_RULES=rbd`.

**Proposal:** the interpreter reports after the opcode fetch, or the driver leaves out only a DMA that began after it. **Glue
goes when** main has either.
