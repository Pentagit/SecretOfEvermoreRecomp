# 11. PPU and CPU register fidelity

**Status:** **open** as [#403](https://github.com/RetroPortingToolKit/snesrecomp/pull/403) (opened 2026-12-05: branch `round2/register-fidelity` `0d83bd0a` on the fork r-bin/snesrecomp;
create link: https://github.com/RetroPortingToolKit/snesrecomp/compare/main...r-bin:snesrecomp:round2/register-fidelity?expand=1). Seven commits on main `11d58148` (still upstream's newest on 2026-12-05; 12 files, +616/-32;
rebased 2026-12-05 from `f970cbfb` without conflicts or changes, old tip `round2-f970/register-fidelity`). Kind: **sync** (CPU-side memories). It replaces the drafts
`round2/ppu-register-fidelity` (six PPU/register rules, review of 2026-12-01) and `round2/auto-joypad-enable` (the old
`round2-auto-joypad-enable.md`): the owner wants few PRs, and every commit is a register rule the hardware documents.

| Commit | Rule | Switch (`=0` turns it off) | Default |
|---|---|---|---|
| `9530fe45` | CGRAM stores 15 bits: bit 7 of a colour's high byte is not kept | `SNESRECOMP_CGRAM_15BIT` | on |
| `815b2df7` | PPU2's undriven bits (`$213B` bit 7 of the high byte, `$213C`/`$213D` high bits 1-7, `$213F` bit 5) read PPU2's open bus | `SNESRECOMP_PPU2_OPEN_BUS` | on |
| `61264cff` | `$4212` bits 1-5 read the CPU's open bus | `SNESRECOMP_HVBJOY_OPEN_BUS` (`=1` opts other hosts in) | on with the master-clock APU timeline only |
| `25dfdcf7` | The PPU sees the beam of each byte of a timed general DMA (start wait + 40-clock DRAM refreshes crossed) | `SNESRECOMP_DMA_BEAM` | master-clock timeline |
| `f0341d52` | A `$2122` write during rendering lands on the colour the PPU fetches (backdrop case only) | `SNESRECOMP_PPU_RENDER_CGRAM_WRITES` | beam hook |
| `e32247f0` | `$2118`/`$2119` writes outside vblank and forced blank are dropped; the address still advances | `SNESRECOMP_PPU_RENDER_VRAM_WRITES` | beam hook |
| `0d83bd0a` | A field's automatic joypad read is decided once, 128 clocks after its start: turned on later, the field has no read and `$4212` bit 0 stays 0 | part of `SNESRECOMP_HVBJOY_EXACT` | master-clock timeline |

Every rule that depends on the beam is gated like PR 6's rules (master-clock APU timeline / `g_ppu_beam_hook`), so
frame-model ports keep today's behaviour; replayed raster writes keep their effect.

## Which problem on main it fixes

- **Replay 04 (reset start):** the game turns NMI and the automatic read on together during line 226 of the first field. On
  main `$4212` bit 0 reads busy in that field, NMI 1's handler waits one more pass at `$80:8473`, NMIs 2-4 come 12, 22, 32
  clocks early and WRAM differs from key 2 (`$1FF2`, the interrupted address on the stack). With `0d83bd0a` it is identical.
- **The PPU rules** were done by our glue from outside, for DMA only (`src/soe_ppu_fixes.c`); a framework that has them does
  them for CPU accesses too, and the glue steps aside (`SOE_FW_*`, detected by `CMakeLists.txt`). Imperfection files:
  [cgram-read-open-bus.md](../imperfections/cgram-read-open-bus.md),
  [cgram-writes-during-rendering.md](../imperfections/cgram-writes-during-rendering.md),
  [vram-writes-during-rendering.md](../imperfections/vram-writes-during-rendering.md),
  [vblank-flag-at-access.md](../imperfections/vblank-flag-at-access.md),
  [mmo-reset-start.md](../imperfections/mmo-reset-start.md).

## Hardware references

fullsnes (CGRAM 15 bits; "PPU2 open bus"; `$4212` bits 1-5 not used; VRAM only in vblank / forced blank; 40-clock DRAM
refresh near H 538) and anomie's `regs.txt` / timing notes (open bus bits, CGRAM access during rendering, automatic read
start at about H 32.5-95.5 of line 225). Two numbers are not given to the clock by any document and were checked against
MesenCE 2.2.1: the automatic read's busy flag rising 128 clocks before the decision with a 4352-clock length (anomie: 4224),
and that a DMA byte exactly at a refresh slot's boundary waits too. The commit messages say so.

## Tests, no ROM needed (snesrecomp root)

```sh
pytest tests/test_beam_events.py -k "register_fidelity or dma_beam_refresh or hvbjoy"   # 8 passed (main: 7 failed)
CC=cc bash tests/run_c_tests.sh   # "register fidelity PASS" (every switch on, then each off), dma_beam_refresh,
                                          # beam events, hvbjoy_refresh
```

The whole `tests/test_beam_events.py` gives 20 passed, 4 failed on the branch and the same 4 failed on main `11d58148`
(2026-12-05, macOS): main's `exact_rules_test.c` and `field_end_test.c` do not link (`snes_beam_frame_driver_*` not in
the test's sources); not this PR's.

`tests/ppu/ppu_register_fidelity_test.c` sets each switch explicitly; `hvbjoy_refresh_test.c` covers the busy flag and the
read on both sides of the decision point, the `$4200` write's clock and its reset on rebase (`SnesInit`, `RtlReset`,
snapshot loads and rollbacks forget `autoJoyEnableClock`); `dma_beam_refresh_test.c` runs a 16-byte DMA across line 10's
refresh point, on and off. On macOS `run_c_tests.sh` also stops on main (sha256 link, `recomp-net` lobby section), see
[09-native-region-paced.md](09-native-region-paced.md).

## Review findings answered (2026-12-01)

- *`$4212` open bus on for every host:* now only with the master-clock timeline, whose code keeps the CPU's open bus per
  access; other hosts opt in.
- *`autoJoyEnableClock` never reset:* `snes_rebase_master_clock` forgets it on init, reset, snapshot load and rollback.
- *Title vs scope of the late-enable rule; `$4218`-`$421F`:* the commit now decides the whole read once (latch, shift
  counters, multitap words, busy flag); with two plain pads `$4218`-`$421F` still answer the live pad, as `joypad.c` keeps it.
- *Auto-joypad is not a PPU rule; separate draft:* folded into this one PR on purpose (owner: few PRs), doc here.
- *Refresh constant fitted to one emulator:* derived from the 8-clock slot grid; the one tie measured on MesenCE is named.
- *No test for the DMA beam; test not forcing its switch; tests not in `run_c_tests.sh`:* added.
- *Only one rule documented; no hardware references; reproduction needs the game:* this file.
- *Nits:* `ppu2OpenBus` stays out of the savestate on purpose (a bus latch the next read refills; in the rollback residue).

## Doubts

- The CGRAM-write rule is partial: with a sub screen layer on it still writes the CPU's address (a TODO in `ppu.c`).
  Replay i05's Mode 7 fade (keys 2,992-3,065) is such a case; our glue covers that DMA itself (branch `r2glue/cgram-sub-screen`,
  unverified as of 2026-12-03).
- Measured on one game.

## PR title

PPU and CPU register fidelity: 15-bit CGRAM, open-bus bits, render-time CGRAM/VRAM writes, DMA beam, late auto-joypad enable

## PR text

````markdown
## Summary

Seven register rules the hardware documents, one commit each, each behind a switch (`=0` turns it off). Rules that
depend on the beam are gated like the existing exact rules (master-clock APU timeline / `g_ppu_beam_hook`), so
frame-model ports keep today's behaviour.

```diff
 ppu_write($2122)
-  cgram[i] = 16-bit value
+  cgram[i] = value & 0x7fff                          # SNESRECOMP_CGRAM_15BIT
+  during rendering: write the colour the PPU fetches  # SNESRECOMP_PPU_RENDER_CGRAM_WRITES (backdrop case)
 ppu_write($2118/$2119)
+  outside vblank and forced blank: drop, still step the address   # SNESRECOMP_PPU_RENDER_VRAM_WRITES
 ppu_read($213B-$213F)
+  undriven bits from PPU2's open bus                 # SNESRECOMP_PPU2_OPEN_BUS
 snes_read($4212)
+  bits 1-5 from the CPU's open bus                   # SNESRECOMP_HVBJOY_OPEN_BUS (master-clock timeline)
 timed general DMA
+  PPU sees each byte's beam: start wait + 40-clock DRAM refreshes crossed   # SNESRECOMP_DMA_BEAM
 auto-joypad read
-  busy whenever $4200 bit 0 is on
+  decided once per field, 128 clocks after it starts; enabled later = no read that field   # SNESRECOMP_HVBJOY_EXACT
+  snes_rebase_master_clock forgets autoJoyEnableClock (init, reset, snapshot load, rollback)
```

References: fullsnes (CGRAM 15 bits, PPU2 open bus, `$4212` unused bits, VRAM only in vblank / forced blank, DRAM refresh
near H 538) and anomie's `regs.txt` / timing notes. Two clock values no document gives were checked against MesenCE 2.2.1
and are named in the commit messages: the auto-joypad busy flag rising 128 clocks before the decision with a 4352-clock
length, and a DMA byte exactly on a refresh slot's boundary waiting too.

## Evidence

ROM-free, from the repository root:

```sh
pytest tests/test_beam_events.py -k "register_fidelity or dma_beam_refresh or hvbjoy"
CC=cc bash tests/run_c_tests.sh        # register fidelity, dma_beam_refresh, beam events, hvbjoy_refresh
```

- **Before** (main `11d58148` with this branch's tests): 7 failed, 1 passed (the DMA test with its switch off).
  `ppu_register_fidelity_test.c`: `cgram[3] == 0x7f34` fails (`0xff34` stored), `$213B` open-bus bit missing;
  `dma_beam_refresh[on]` fails; `hvbjoy_refresh_test.c` does not build (no `autoJoyEnableClock`, no `snes_rebase_master_clock`).
  **After:** 8 passed. The full `test_beam_events.py` has the same 4 failures as main (`exact_rules_test.c`,
  `field_end_test.c` do not link on main: `snes_beam_frame_driver_*` missing from the test's sources).
- **Secret of Evermore** against MesenCE 2.2.1, every NMI: replay 04 (reset start) on main differs in WRAM from key 2 —
  the game enables NMI and the auto-read together on line 226 of the first field, main reports `$4212` busy, NMI 1's
  handler loops once more and NMIs 2-4 come 12/22/32 clocks early. With this branch: identical. Our port's own DMA-only
  versions of the PPU rules are no longer needed.

## Merge Danger

**Door:** two-way.

Every rule has an off switch; the beam-dependent ones only run with the master-clock timeline.

**Blast Radius:** PPU registers.

Titles that read CGRAM back or `$213B`-`$213F`/`$4212` get open-bus bits instead of a stable value, and a title that
writes VRAM during active display now loses those writes (as on hardware). The CGRAM-during-rendering rule is partial
(sub-screen case still writes the CPU's address, TODO in `ppu.c`). Measured on one game.
````
