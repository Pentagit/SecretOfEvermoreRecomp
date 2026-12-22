# A MesenCE Movie Starts From a Reset of a Running Console

**Status:** solved again 2026-11-30 with two snesrecomp branches: `i04-newgame-flowers.mmo` identical to MesenCE from key 1 through key 2,000
(below, "Since 2026-11-30"). On plain main it differs from key 1. Before 2026-11-07 it was identical from key 120 only because the
RNG seeds were copied from MesenCE at key 115.

## What happens
With `snes.ramPowerOnState Random` MesenCE stores a save state in the movie. Ours sits at the reset vector (master clock
186) but is not a power-on: `ppu.frameCount` is 50, FastROM is on, DMA channels hold game addresses, SPC timer 0
runs, ARAM and the S-DSP's readable registers are random, and WRAM and SRAM hold data.

## What the recomp takes over
WRAM, SRAM and FastROM (`SOE_COMPARE_WRAM`, `_SRAM`, `_HW`), the whole SPC700 and S-DSP through the state loader,
and the PPU, the DMA channels, the multiplier and the WRAM port (`SOE_COMPARE_MESEN_APU`, `soe_mesen_state_load_reset`), and the
controller's shifted-out state (one automatic read). Not the CPU, the beam or the interrupt state: the state sits at the reset
vector at master clock 186, where a power-on is too.

| Without | Effect |
|---|---|
| the controller's state | `$4016` reads 0 at `$80:848D`, MesenCE's 1: NMI 2 parts, and the NMIs jitter by up to 40 clocks |
| the S-DSP's two register sets apart | MesenCE keeps what `$F3` reads back (random) and what the S-DSP runs on (0) separately. One copy of the random bytes: `ENVX` steps elsewhere, the driver's read at SPC `$09FB` parts at key 412 |
| any S-DSP clock offset instead of the state | offsets from the state's step: to 620 or 776, or to 4370 with the opposite error at key 1130: no single offset is right |
| ARAM, S-DSP registers | the gap from NMI 319 to 320 is 55 fields, not 75 |
| FastROM | NMI 1 is 362 clocks late |

## Trap
The state sits between two SPC700 opcodes (`spc.opStep` 0): the next one starts a cycle later here, or NMI 320 parts by 310,050 clocks.

## Since 2026-11-30: the whole state at the start
Is this copying? No. The movie's own start state is part of the replay: MesenCE starts from it, so the recomp must start from the
same machine. Nothing is copied after the first instruction, nothing is masked, every key counts. Replays i05-i07 do the same with a
mid-game state (`SOE_COMPARE_MESEN_STATE`, [mesen-state.md](mesen-state.md)).

Without the RNG copy (gone 2026-11-07) the seeds `$0133-$013A` differed at key 1, and every key after. The reset code mixes PPU
reads into them at `$80:81A0`: `$2137`, `$2138`, `$213C`, `$213D`, `$2180`, `$2139`, `$213B`. A reset keeps the PPU's latches.
In this movie's state the counters' flip-flops are on their second read and PPU2's open bus is `$18`, so MesenCE reads
`$213C` = `$19` and `$213D` = `$18`. The recomp read `$01` and `$00`: it started the PPU from power-on, and snesrecomp reads
PPU2's undriven bits as 0. Worked through by hand from the recomp's reads (`SNESRECOMP_PPU_READ_LOG=1`): with `$19` and `$18` the
seed word is MesenCE's `$BA09`.

Three changes, all needed:

| Change | Where | Without it |
|---|---|---|
| The state's PPU registers and latches, DMA channels, multiplier and WRAM port at the start (`soe_mesen_state_load_reset`) | glue | the seeds differ at key 1 |
| PPU2's undriven bits read its open bus, and the state's open bus loaded into it | snesrecomp `round2/register-fidelity` ([../pr/11-register-fidelity.md](../pr/11-register-fidelity.md)); glue loads `ppu.ppu2OpenBus` when the framework has it (`SOE_HAVE_PPU2_OPEN_BUS`). Upstream merged it (#403) and then renamed it (1dd84d2a): since main `79a2afb4` both chips' latches are `ppu1Mdr`/`ppu2Mdr`, always on, and the glue loads `ppu1OpenBus`/`ppu2OpenBus` into them (`SOE_HAVE_PPU_MDR`). Without that, 04 parted at key 1 again on the new main (2026-12-09) | the seeds differ at key 1 |
| `$4212` bit 0 stays 0 in a field whose automatic read was turned on after the read began | snesrecomp `round2/register-fidelity` ([../pr/11-register-fidelity.md](../pr/11-register-fidelity.md)) | NMI 1's handler waits one pass too many at `$80:8473`: NMIs 2-4 come 12, 22, 32 clocks early, the stack byte `$1FF2` differs at key 2 |

The third one: with FastROM on from the start (a reset of a running console), the game turns NMI and the automatic read on
during line 226 of the first field. MesenCE decides 128 clocks after the read's start whether it runs (it does not); snesrecomp
only looked at the bit as it is now. The power-on replays turn it on in another field and never met it.

## Left
`SOE_MMO_FRESH=1` still powers both sides on with the movie's WRAM and SRAM, for a lockstep run that is not the recording.
In a field with no automatic read MesenCE's `$4218` keeps the last read's bits; snesrecomp with two pads answers `$4218` from
the pad as it is (`joypad.c` keeps that for existing ports; `round2/register-fidelity` moves only the latch and the serial shift
counters to the read's decision). Not met: no button is held in that field.
