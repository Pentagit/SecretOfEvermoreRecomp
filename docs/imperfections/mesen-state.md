# Starting From a MesenCE Save State

**Status:** works. Replays i05, i06, i07 and i08 are identical to MesenCE to their ends from states taken mid-game.

## What it is
`SOE_COMPARE_MESEN_STATE=<file>` starts the game from a MesenCE state's field stream (everscript-vscode
`tools/compare/mesen-state.mts` writes it from a `.mmo` or `.mss`; a compare run does it by itself). It does not depend on the
compare harness: a normal launch with the variable set starts there too. Saving a recomp state from such a run is
not tested yet.

`src/soe_mesen_state.c` fills in the CPU, WRAM, SRAM, VRAM, CGRAM, OAM, PPU registers (through `ppu_write`), DMA channels,
internal registers, the SPC700, its timers and the per-clock S-DSP, whose state matches MesenCE's field by field.

## Why it can be exact
- MesenCE saves between frames: at an instruction boundary at line 225, where this driver's host frame starts.
- Clocks stay absolute. MesenCE's master clock is on the driver's field grid (`field_end`, difference 0), and `spc.cycle`
  is on the APU's half-cycle timeline (difference 1).

## Traps found
- The state's next instruction runs before the NMI: the driver runs it as one step, then takes the NMI as usual.
- Or the NMI is already taken: MesenCE leaves its frame loop later in line 225 when an instruction or DMA ran past the
  NMI point (replay 07: H=80, PC `$00:823A`, the handler's first instruction, the frame pushed). The driver took a second
  NMI on top: `$0100` one behind, RNG and scheduler apart from key 1. Now `start_from_mesen_state` sees the PC at the
  NMI vector's target past H=66 (the NMI point + the interrupt sequence) and the first field runs that handler instead,
  not counted as a key: MesenCE's first key is the next NMI (2026-11-10).
- The first NMI comes in the first host frame, before the compare hook had read its settings: it went uncounted.
- The beam starts at H=2, past where snesrecomp runs the automatic joypad read: the handler's `$4016` read took the other
  branch at `$80:848D`. The load runs that read.
- MesenCE's SPC700 steps through an opcode, ours runs it at the first clock: the opcode in progress runs at load
  and its remaining cycles count down. `spc.opStep` is a phase, not a count: in addressing (`$E4`, replay i06) the fetch and
  `spc.opSubStep` cycles have run, the operation is taken as the last cycle (`$F7`, replay i05), and the next opcode starts
  `used - ran + 1` cycles on. An operation of several cycles has not been met (the load warns on stderr when `opSubStep` shows one), and an opcode that had already written when
  the state was taken would write twice.
- A state taken in an odd field (replay i08, the only one of i05-i08): snesrecomp counts the field's parity itself
  (`snes->fieldParity`, power-on: even), and line 240 of an odd field is 4 clocks short. The load did not set it, so the
  short line came one field off: WRAM `$1FE1` (an interrupted address) at key 26, then ARAM, S-DSP and CGRAM. `load_registers`
  now takes `ppu.oddFrame` (2026-12-10); 08 is identical to its end, picture included.

- A state taken with a button held: its first field read no pad. The loader took `controlDevices[0]`, which in a state saved
  by the testrunner is a one-byte device before port 1's pad, and the runner's empty pads replaced the latch. The loader now
  takes the first device with a 16-bit state, and `soe_compare_pad_first` keeps the latch for that field (2026-12-10).
  Such states make a late fault cheap to repeat: `emu.createSavestate()` in the Lua at the NMI handler's first instruction,
  a `.mmo` of that state and the movie's rows from there.

## Open
- Not every state starts exactly. Of 31 checkpoints of `04-complete-run` (2026-12-22) all 17 taken at H=8 or later with
  `spc.opStep` 0 or 1 and `spc.opSubStep` up to 2 did; of the other 14, 8 parted within their first keys: the SPC700 at its
  operation step (`opStep` 3) or late in addressing (`opSubStep` 3), sound first, and two on the idle loop's branch `$80:8592` (NMI
  180,000 and 220,000). A third there, at H=10, showed why: the loader takes the NMI before that branch, MesenCE after it, so the
  interrupted address (WRAM `$1FEE`) differs. `tools/compare/checkpoints.mts` passes all such frames over; MesenCE's own states
  and movies can sit there.
- MesenCE's PPU1/PPU2 open bus and mid-line PPU state are not taken over: nothing has needed them at line 225.
