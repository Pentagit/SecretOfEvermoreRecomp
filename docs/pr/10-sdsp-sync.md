# 10. S-DSP state in sync: voice power-on, every SPC700 access on the S-SMP's cycle

**Status:** **open** as [#402](https://github.com/RetroPortingToolKit/snesrecomp/pull/402) (opened 2026-12-05: branch `round2/dsp-voice-fidelity` `a9f74adc` on the fork r-bin/snesrecomp; create link: https://github.com/RetroPortingToolKit/snesrecomp/compare/main...r-bin:snesrecomp:round2/dsp-voice-fidelity?expand=1. Drafted 2026-12-01; tests rechecked 2026-12-05 on the branch: pytest 7 passed; the two new tests fail on main `11d58148`). Four
commits on main `11d58148` (rebased 2026-12-05 from `f970cbfb`, old tip `round2-f970/dsp-voice-fidelity`). Kind: **sync** (the S-DSP side only; WRAM, VRAM, CGRAM, OAM and SRAM were already
identical on main). Renumbered from 09 (09 is [09-native-region-paced.md](09-native-region-paced.md)).

| Commit | What |
|---|---|
| `2e00e275` | Let a native build choose the per-clock S-DSP (CMake `SNESRECOMP_HLE_DSP_MIX`, NATIVE or LLE, default NATIVE) |
| `6f2ad361` | Start each S-DSP voice with BRR offset 1 after reset |
| `a9f280be` | Meet the S-DSP at the access cycle on every SPC700 RAM access |
| `a9f74adc` | Put every SPC700 access on the S-SMP's cycle, reads and writes alike |

**Main `11d58148` changed the ground (2026-12-02, `e4dd8994` "Centralize title builds, native defaults and release
packaging").** The S-DSP model is now a build choice tied to `SNESRECOMP_ENGINE_PATH`: the `hle` build (the native one)
takes the sample-level mixer (`dsp.c`), only the `lle` build (all interpreted) the per-clock S-DSP (`dsp_clock.c`); the
profile forces every device selector, and the old run-time switch `SNESRECOMP_DSP_PER_CLOCK` stops the process. So no
build ran native code with the per-clock S-DSP, and this PR's fixes (all in the per-clock path) reached no native build.
Measured on main `11d58148` + round 2, replay 01: the `hle` build differs from MesenCE in S-DSP state and sound from
NMI 1, ARAM from 366, WRAM from 1492 (the sound driver reads ENDX and audio RAM back); with the per-clock S-DSP every
memory and the picture are identical for 8,592 NMIs. The new first commit adds the one choice a native build needs,
`SNESRECOMP_HLE_DSP_MIX=LLE` (test `tests/test_hle_dsp_mix_option.py`), and moves main's `test_dsp_clock_snapshot.py`,
which still set the retired switch, to one build per model. The other tests build the per-clock model with
`-DSNESRECOMP_DSP_NATIVE_MIX=0` instead of the switch. Our glue sets the option in `CMakeLists.txt`.

The first commit is independent of the other two and can go as its own PR if the reviewer prefers (it is trivial; our glue
already sets the value itself, [../imperfections/dsp-brr-offset-reset.md](../imperfections/dsp-brr-offset-reset.md)).

## Which problem on main it fixes
On plain main, with our glue, MesenCE 2.2.1 and the recomp differ in the S-DSP's state (`compare --sound`), and on some
replays in audio RAM and the S-DSP registers. The CPU side never sees it. Two causes:

1. **BRR offset at power-on** ([../imperfections/dsp-brr-offset-reset.md](../imperfections/dsp-brr-offset-reset.md)):
   every voice holds 0 until its first key-on, a reference S-DSP 1. Keys 1-320 of every replay from power-on.
2. **Audio RAM shared at the wrong clock** ([../imperfections/dsp-endx-read.md](../imperfections/dsp-endx-read.md)): the
   SPC700 core runs an opcode whole at its first clock. Plain RAM accesses did not run the per-clock S-DSP to their cycle
   (only `$F3` and the timers did), and an access after an S-SMP idle cycle took the core's access number, a cycle or two
   early. The S-DSP then decoded BRR bytes the S-SMP had not stored yet. Not fixable from the glue: it is inside `spc.c` and
   `apu.c`.

## PR title

S-DSP: meet SPC700 accesses on their own cycle

## PR text

````markdown
## Summary

The per-clock S-DSP (`dsp_clock.c`) is stepped beside the SPC700 core, which runs an opcode whole at its first clock.
`$F3` and the timers already bring the S-DSP to the access's cycle (`apu_dspTo`); audio RAM, which the S-DSP also reads
(BRR, directory, echo) and writes (echo), did not, and accesses after an S-SMP idle cycle came a cycle or two early.

```diff
 apu_cpuRead / apu_cpuWrite(adr)
+  if dspAtAccess: run the S-DSP to accessCycle      # every access, one place; switches cached in Apu
   ...
 spc_read / spc_write
-  spc_hwCycle(): two read families
+  kAccessCycle / kAccessRow: hardware cycle of every access of every opcode (reads and writes)
 dsp_clockReset
+  each voice: BRR offset 1 (the value key-on sets)
 CMake
+  SNESRECOMP_HLE_DSP_MIX = NATIVE (default) | LLE   # per-clock S-DSP in a native build
```

- Four commits: the build option, the BRR offset, the RAM sync, the access table. The first one stands alone (it can be
  split off): since `e4dd8994` only the `lle` build gets the per-clock S-DSP, so these fixes reached no native build.
  `test_dsp_clock_snapshot.py`, which set the retired `SNESRECOMP_DSP_PER_CLOCK`, now builds one binary per model.
- Where the core's order differed from the S-SMP's it follows it (dp,dp source before the destination operand; dp,#imm
  immediate first; INCW/DECW low byte written before the high one is read), so the table only moves accesses later.
- The cycle is the one every side effect uses: `$F3`, timer (`$F1`, `$FA`-`$FF`) and port (`$F4`-`$F7`) accesses with
  the listed opcodes move too, in every build (access cycles are on by default).

## Evidence

ROM-free, from the repository root:

```sh
pytest tests/test_hle_dsp_mix_option.py tests/test_apu_ram_dsp_timing.py tests/test_dsp_clock_voice.py tests/test_dsp_clock_snapshot.py
```

- **Before** (main `11d58148` with the two new tests): `apu_ram_dsp_timing_test.c` 171 failures (one opcode per table
  row, an S-DSP echo read or write on every cycle of it); `dsp_clock_voice_test.c`: `voice 0: BRR offset 0 after reset, want 1`.
  **After:** 7 passed.
- **Cost** (`tests/audio/apu_native_test.c --bench`, 32,040,000 APU clocks, median of 7 rounds, measured before the
  rebase on `f970cbfb`): scalar 0.727 s -> 0.705 s, native 0.647 s -> 0.612 s. The spread is about ±10 %, so the
  claim is "no slower".
- **Secret of Evermore** against MesenCE 2.2.1, every NMI from power-on, with `SNESRECOMP_HLE_DSP_MIX=LLE`: audio RAM,
  S-DSP registers and state identical on replay 01 (8,592 NMIs, on `11d58148`) and 02 (23,756, before the rebase). On main: S-DSP state differs on keys
  1-320 (BRR offset) and, on 02, audio RAM from 18,504.

## Merge Danger

**Door:** two-way.

**Blast Radius:** APU timing.

The access table moves `$F3`, timer and port accesses later in every build, so a title whose sound driver polls a timer
or port tightly sees them on the hardware cycle instead of the core's. The table comes from the documented cycle order,
not a logic analyser; measured on one game. The per-clock S-DSP stays out of native builds unless a title asks for it.
````

## Evidence on Secret of Evermore
Native unless noted, MesenCE 2.2.1, compared at every NMI (`--verbose`). Reports are kept in this repository's
`out/compare/` (not committed: they name local paths).

| Replay | Build | ARAM | S-DSP registers | `sound` | WRAM, VRAM, CGRAM, OAM, SRAM | Report |
|---|---|---|---|---|---|---|
| 01-no-inputs-1-loop, 8,592 keys | plain main `f970cbfb` + glue | identical | identical | 325 keys: 1-320, 2671, 2746, 2786, 2815, 3105 | identical | `main-native/01-no-inputs-1-loop.md` |
| | round 2 build (this branch + 09, 11, #281) + glue, 2026-12-03 | identical | identical | identical | identical | `final/01-no-inputs-1-loop.md` |
| 02-new-game-to-flowers, 23,756 keys | plain main + glue | 81 keys from 18504 | 77 keys from 18503 | 579 keys from 1 | identical | `main-native/02-new-game-to-flowers.md` |
| | round 2 build (final), 2026-12-03 | identical | identical | identical | identical | `final/02-new-game-to-flowers.md` |
| | combined round-2 build (earlier draft, shared exe folder: a harness fault) | identical to 17124 | identical to 17142 | identical to 17110 | WRAM differs from 17109 | `dev-b/02-new-game-to-flowers.md` |
| i04-newgame-flowers (local), 25,923 keys | plain main + glue | 25,604 keys from 320 | 25,408 from 320 | 25,644 from 3 | WRAM differs from key 1: main cannot run this replay, so it says nothing about the S-DSP | `main-native/i04-newgame-flowers.md` |
| | combined round-2 build (earlier draft) | identical | identical | identical | identical | `dev-b/i04-newgame-flowers.md` |

"Earlier draft" is this branch before the 2026-12-01 review fixes: RAM sync on every access and writes on their hardware
cycle, reads still on the core's access number except the dp,dp and word-read families. Only replay 01 was re-measured
with the final table. Replays i05, i06 and i07 start from a save state and already had ARAM and S-DSP registers identical on
main (`main-native/05-*.md`, `06-*.md`, `07-*.md`; i07 `sound` 3 keys: 10, 71, 105), and were not re-run. Replay 03 was
compared to key 1,700 only with the earlier draft (identical there; on main ARAM from 1040), not kept.

## How to reproduce on Secret of Evermore
1. snesrecomp worktree on `round2/dsp-voice-fidelity`; this repository with the glue; `SNESRECOMP_ROOT=<worktree> bash
   tools/regen.sh`, then build against it.
2. `node tools/compare/compare.mts mesen recomp:build/SecretOfEvermoreSNESRecomp=<rom> --replay
   tools/compare/replays/01-no-inputs-1-loop.mmo --regions aram,dsp,sound --verbose`.
3. To see the S-DSP step each access meets: apply [10-sdsp-diagnostics.patch](10-sdsp-diagnostics.patch) to the framework
   (log lines only, not part of the PR), rebuild, and run `tools/compare/probes/aram-steps.mts` (writes to audio RAM) or
   `DSP_STEPS=1 tools/compare/probes/dsp-reads.mts` (`$F3` accesses) at a key: both print the S-DSP step each access
   meets, MesenCE minus recomp, by opcode.

## Review findings answered (2026-12-01)
- *Reads meet the S-DSP early (dp+X RMW, abs+X/Y, [dp+X], [dp]+Y, vectors, INCW/DECW high byte):* fixed, one table for
  reads and writes.
- *A kCases row per family:* one row per table row with a moved access, plus plain rows; loads in a second table.
- *Per-access cost:* switches cached in `Apu`; bench numbers above.
- *Message must say `$F1`/`$F3`/`$FA`-`$FC` writes move too:* it does, with reads and ports.
- *Only measured on Evermore:* still true; no other port's comparison was run (no reference runs for them here).
- *Diagnostics patch missing:* committed as `10-sdsp-diagnostics.patch`, refreshed for the final code.
- *ROM-free commands first, failures on main:* above.
- *Claims wider than the table:* narrowed to the replays and key ranges in the table; 04's absence explained.
- *Number collides with 09, no README row:* renumbered to 10, row added.
- *C test fails instead of skipping with access cycles off:* skips now. *assert() in the voice test:* explicit checks.
  *Unused `import sys`:* dropped. *Voice test not in `run_c_tests.sh`:* added.
- *Comment cites MesenCE / push comment wrong / `apu_dspTo` comment stale / `$F3` synced twice:* reworded; the push is now
  "a dummy read first"; one sync per access at the top of `apu_cpuRead` / `apu_cpuWrite`.
- *Long PR title joining two changes:* shorter title; the BRR commit can be split off.

## Doubts
- The table comes from the documented cycle order, not from a logic analyser. One row is less certain than the rest:
  `[dp]+Y` with the idle after the pointer (pointer on 2 and 3, data on 5); with the idle before it, the pointer reads would
  be on 3 and 4 and the data access is on 5 either way.
- The core still leaves out TSET1/TCLR1's second read of the operand and the dummy reads of the next opcode byte; neither
  touches state the S-DSP shares unless the operand is `$F3` or a timer counter.
- EI and DI take 3 cycles on the S-SMP and 2 in the core's `cyclesPerOpcode`; they make no access, so this PR leaves it.
- Measured on one game.
