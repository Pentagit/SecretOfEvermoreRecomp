# 12. 16-bit VRAM stores through the byte path

**Status:** **open** as [#404](https://github.com/RetroPortingToolKit/snesrecomp/pull/404) (opened 2026-12-05: branch `round2/vram-word-journal` `f8e8d0d5` on the fork r-bin/snesrecomp;
create link: https://github.com/RetroPortingToolKit/snesrecomp/compare/main...r-bin:snesrecomp:round2/vram-word-journal?expand=1).
One commit on main `11d58148` (still upstream's newest on 2026-12-05; 5 files, +83/-25; rebased 2026-12-05 from `96d560cf`
on `f970cbfb`, unchanged). Kind: **picture** (no memory changes). Merged into `round2/develop` (`c9535fc5`, the one conflict with PR 11 resolved by
dropping the function both touch). On macOS the test's section of `run_c_tests.sh` needs gcc's `-fwhole-program` and
`pkg-config sdl2`, like main's own `RTL_UNIT_FLAGS` tests; built with clang `-flto -Wl,-undefined,dynamic_lookup` it
passes on the branch and fails on main's `common_rtl.c` (`vram[0x1000] == 0xbeef`).

## Which problem on main it fixes

A 16-bit `STA $2118` from compiled code (`WriteRegWord`) wrote the word straight into `ppu->vram` (`WriteVramWord`) and
skipped `ppu_write`, the one place that records into the raster journal. A beam-owned host draws a field by restoring the
field's start and replaying the journal (`snes_beam_frame_driver_draw_ppu_frame`), so it drew such a word one field late.
Live VRAM had it, so every memory compare stayed equal while the picture differed
([picture-with-equal-memory.md](../imperfections/picture-with-equal-memory.md)).

Evermore uploads a few tiles word by word in its NMI handler, after its DMAs. In replay 01, field 1494: the journal had
544 writes each to `$2118`/`$2119`, MesenCE 550; replaying the journal left VRAM words `$012B`-`$014D` (the last upload)
at their old value, and the picture showed the machine the lightning lights still dark. The interpreter never had the
problem: it performs the store as two byte writes through `WriteReg`.

## The change

`WriteRegWord(0x2118, w)` is `WriteReg(0x2118, lo)` then `WriteReg(0x2119, hi)`, the two bus writes the CPU makes and what
the interpreter already does. With that the store also syncs the beam first, applies VMAIN's address remap, and follows
VMAIN's increment mode (the shortcut always advanced one word, as if bit 7 were set). `WriteVramWord` is gone; two comments
in `debug_server.c`/`.h` that named it now say what they mean.

## Measured

Round 2 build (main `f970cbfb` + PRs 09, 10, 11, #281 + this), MesenCE 2.2.1, every NMI, `--full --picture --sound
--fade`, native:

| Replay | NMIs | Pictures differing before | After | Every memory (WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, S-DSP) |
|---|---|---|---|---|
| 01-no-inputs-1-loop | 8,592 | 140 | **0** | identical at every NMI, as before |
| 02-new-game-to-flowers | 23,756 | 58 | **0** | identical at every NMI, as before |
| i05-flowers-from-state (local) | 8,434 | 18 | **0** | identical at every NMI, as before |
| i06-flowers-raptors (local) | 4,683 | 35 | **0** | identical at every NMI, as before |
| i07-alchemy-boy-dog-from-state (local) | 4,446 | 3 | 3 (another cause: our compare ran without sprite limits, [sprite-limits-in-compare.md](../imperfections/sprite-limits-in-compare.md); 0 with that fixed) | identical at every NMI, as before |

## Tests, no ROM needed (snesrecomp root)

`tests/ppu/vram_word_store_test.c` (in `run_c_tests.sh` after the DMA snapshot layouts, same `RTL_UNIT_FLAGS`): two word
stores reach live VRAM; a field's replay from its start reproduces both from the journal alone; the widescreen shadow sees
one write per byte and none from the replay; with VMAIN bit 7 clear the high byte lands in the next word. On main without
the change it fails at the replay check. Built and run on macOS with clang (`-flto -Wl,-dead_strip` in place of GCC's
`-fwhole-program`); `run_c_tests.sh` itself stops earlier on macOS on main (see [09](09-native-region-paced.md)).

## Doubts

- Measured on one game. A game that relied on the old one-word advance with VMAIN bit 7 clear would change; that mode is
  what the hardware does, and the interpreter already did it.
- Two `WriteReg` calls cost two beam syncs instead of none: a word store is rare next to DMA.

## PR title

Send 16-bit VRAM data stores through the byte path

## PR text

````markdown
## Summary

A 16-bit `STA $2118` from compiled code wrote VRAM directly and skipped `ppu_write`, the only place that records into
the raster journal. A beam-owned host draws a field by restoring its start and replaying the journal, so it drew such
words one field late. Live VRAM was right: memory compares stayed equal while the picture differed.

```diff
 WriteRegWord(0x2118, w)
-  WriteVramWord(w)                  # straight into ppu->vram, no journal, no beam sync, always +1 word
+  WriteReg(0x2118, w & 0xff)        # the CPU's two bus writes, as the interpreter does them:
+  WriteReg(0x2119, w >> 8)          #   beam sync, journal, VMAIN remap + increment mode
```

`WriteVramWord` is removed; two comments in `debug_server.c`/`.h` that named it are updated.

## Evidence

ROM-free: `tests/ppu/vram_word_store_test.c` (in `run_c_tests.sh` after the DMA snapshot layouts, same `RTL_UNIT_FLAGS`).
Two word stores reach live VRAM; replaying the field from its start reproduces both from the journal alone; the widescreen
shadow sees one write per byte; with VMAIN bit 7 clear the high byte lands in the next word.

- **Before** (main `11d58148` + this test): `FAIL vram_word_store_test.c:52 p->vram[0x1000] == 0xbeef && p->vram[0x1001] == 0x1234`
  (the replay check: the journal has no record of the stores).
  **After:** `VRAM word store: PASS two byte writes, journaled for the field's replay, VMAIN increment rule`.
- **Secret of Evermore** against MesenCE 2.2.1, every NMI, picture compared: the game uploads a few tiles word by word in
  its NMI handler. Fields whose picture differed, before → after: attract replay 140 → 0 (of 8,592), new game to the
  flowers 58 → 0 (of 23,756), two local replays 18 → 0 and 35 → 0. Every memory (WRAM, VRAM, CGRAM, OAM, SRAM, ARAM,
  S-DSP) identical at every NMI before and after.

## Merge Danger

**Door:** two-way.

One function, no format or interface change; reverting restores the old shortcut.

**Blast Radius:** VRAM uploads.

Compiled 16-bit stores to `$2118` now follow VMAIN: a title with bit 7 clear gets the hardware's behaviour (high byte to
the next word) instead of the old one-word advance; the interpreter already did this. Each word store costs two beam
syncs instead of none, small next to DMA. Measured on one game.
````
