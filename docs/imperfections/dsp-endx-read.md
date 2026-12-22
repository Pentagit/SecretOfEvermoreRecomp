# S-DSP and SPC700 Meeting in Audio RAM a Few Clocks Apart

**Status:** cause found and fixed on the snesrecomp PR branch `round2/dsp-voice-fidelity` (2026-11-30,
[../pr/10-sdsp-sync.md](../pr/10-sdsp-sync.md)). Not fixable from our glue: the timing is inside snesrecomp's SPC700 core
(`spc.c`) and its bus (`apu.c`), which the glue has no hook into. On plain main the differences below stay.

Before 2026-11-30 this file was "ENDX seen a clock early": the ENDX read was the visible symptom, not the cause.

## What happened
At single keys one voice's state differed around the start or end of a sample, and the next key matched again. On some
replays ARAM and the S-DSP registers then differed for a stretch, because the sound driver stores what it reads from ENDX
(`$7C`). WRAM, VRAM, CGRAM, OAM and SRAM never differed.

| Replay (plain main f970cbfb, native) | ARAM | S-DSP registers | `sound` after key 320 |
|---|---|---|---|
| 01 | identical | identical | 2671, 2746, 2786, 2815, 3105 |
| 02 | 81 keys from 18504 | 77 keys from 18503 | many short runs |
| i02 (local) | 5990 | identical | 653, 703, 1019, ... |
| 03 | 50 keys from 1040 | 43 keys from 1039 | 769, 977, 1026, 1038-1055, ... |

At replay 01's key 2671 only voice 4's decoded BRR samples differed; its BRR address, offset, position and envelope matched.
So the voice decoded the same block at the same time, and the bytes it read were different.

## Cause
snesrecomp's SPC700 core runs an opcode whole at its first clock. The S-DSP runs one step per SPC700 clock beside it, and
reads audio RAM on its own steps (BRR samples, the sample directory, the echo buffer) and writes it (echo). Two rules were
missing:

1. **Plain RAM accesses did not meet the S-DSP at their cycle.** Accesses to `$F3` and the timers already ran the S-DSP up to
   the access's own cycle first (`apu_dspTo`). A plain RAM write did not: it landed before the S-DSP clocks of the opcode's
   earlier cycles, so the S-DSP could decode a byte up to an opcode's length of clocks before the S-SMP stored it.
2. **Accesses after an idle cycle were a cycle or two early.** The core has no idle cycles, and a write's cycle was its access
   number. Where the S-SMP idles (or reads twice) before a write, that is early: PUSH (opcode, dummy read, write, idle),
   CALL, PCALL, TCALL, BRK, the dp+X / abs+X/Y / (X) / (X)+ / [dp+X] / [dp]+Y stores, read-modify-writes on dp+X and
   (X),(Y), TSET1, TCLR1, MOV1 m.b,C, and INCW/DECW's low byte.

Rule 1 alone fixed 01 to key 3200 and 02's ARAM and S-DSP registers. 02 then still differed at 19547-19549 (voice 0's
samples): the driver uploads a sample with `MOV [dp]+Y,A` while voice 0 plays, and that store is rule 2.

## How it was found
- `tools/compare/probes/dsp-reads.mts` with `DSP_STEPS=1` prints, for every `$F3` access, the S-DSP step it meets on both
  sides. On replay 01 at key 2670 all 236 accesses met the same step: the `$F3` timing was right.
- `tools/compare/probes/aram-steps.mts` does the same for every SPC700 write to audio RAM. On 01 at key 400 it showed the
  writes that met a step one less than MesenCE's, by opcode and access number: PUSH (`2D`, `4D` c1), CALL (`3F` c3, c4),
  `DEC dp+X` (`9B` c3), `MOV abs+X/Y,A` (`D5`, `D6` c4). After rule 2 all 1003 writes met the same step, and on 02 at keys
  19544-19547 all 4012 (a sample upload: `MOV dp,Y` and `MOV [dp]+Y,A` 2000 times each).
- Both probes need the diagnostic log lines of [../pr/10-sdsp-diagnostics.patch](../pr/10-sdsp-diagnostics.patch) in the
  framework build (not part of the PR). MesenCE's write callback also reports the S-DSP's own echo writes; the probe skips
  those.

## Result
With the branch (native, MesenCE 2.2.1, regions with `sound` = the S-DSP's state): see the table in
[../pr/10-sdsp-sync.md](../pr/10-sdsp-sync.md).

## What is still open
- Nothing known on the S-DSP side. Since 2026-12-01 reads take their hardware cycle as well (one table for reads and
  writes, [../pr/10-sdsp-sync.md](../pr/10-sdsp-sync.md)); before, reads after an idle cycle (for example `MOV A,!abs+X`)
  used the core's access number. No replay showed a difference from that.
