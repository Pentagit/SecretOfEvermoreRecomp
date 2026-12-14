# The Picture Differs While Memory Is Equal

**Status:** fixed 2026-12-05 (two causes) and 2026-12-10 (a third, harness only):
- **16-bit VRAM stores missed the raster journal** (framework, [PR 12](../pr/12-vram-word-journal.md)). A beam-owned host
  draws a field by restoring its start and replaying every PPU write of the field. `WriteRegWord($2118)` from compiled code
  wrote the word straight into VRAM, past `ppu_write` and so past the journal: live VRAM was right, the drawn field missed
  the word, and it showed one field late. Evermore uploads a few tiles that way in its NMI handler, after its DMAs. Replay
  01, field 1494: the journal had 544 writes each to `$2118`/`$2119`, MesenCE made 550; replaying it left VRAM words
  `$012B`-`$014D` at their old value (the machine the lightning lights, drawn dark). Found by checking, after each field's
  replay, that the replayed memory equals the snapshot taken when the field ended.
- **Sprite limits lifted in compare runs** (our glue, [sprite-limits-in-compare.md](sprite-limits-in-compare.md)): replay
  07's three frames.

- **The host skips drawing in turbo** (our compare glue, 2026-12-10): since snesrecomp 7ed6caa0 (2026-11-27) a run with
  `turbo on` draws a field only every 1/50 s of wall time, and every compare script starts with `turbo on`. The picture
  hash then read the last field that was drawn, a different one on each run: on main `79a2afb4` and `af3c3453` about two
  thirds of replay 01's pictures "differed", from run to run of one binary too. `GameDrawPpuFrame` (`src/game_rtl.c`) now
  clears `disableRender` when `picture` is compared. Lesson: a hash that differs between two runs of one binary is a
  harness fault; look for wall-clock decisions on its path before any upstream suspect.

- **Two more at one field** (2026-12-10, `04-complete-run`, NMI 26,463: the last field of a fade, the game loading early).
  A palette DMA during rendering reached the raster journal at the CPU's address although the glue put CGRAM right
  ([cgram-writes-during-rendering.md](cgram-writes-during-rendering.md)). And `$2100 = $80` at line 15, H=640: MesenCE
  draws pixels 0-139 of that line, the journal works in whole lines and drew all of it. `raster_note_blank` in `ppu.c`
  (not upstream: problem C of [../todo/upstream-main-79a2afb4.md](../todo/upstream-main-79a2afb4.md), snesrecomp branch `round3/after-450`; test `tests/ppu/ppu_midline_blank_test.c`) keeps the pixel of a write that turns the display off. Turning it on
  or dimming it within a line still acts on the whole line: not seen in the game.

With the first two, the picture is identical at every NMI on 01, 02, 05, 06 and 07, every memory with it. The rest of this file is the
search as it was.

**Found** 2026-11-29. On the pin `4175d146` + `framework/snesrecomp.patch`, some pictures differ from MesenCE even
with MesenCE's brightness rule (`--fade`), although every RAM the PPU draws from is identical at those NMIs. On main `e9c20732`
(2026-11-10), replay 01's picture was identical at every NMI with the rule, and replay 02's was too on 2026-11-07, so this
difference appeared later.

## Measured (2026-11-29)
A clean build of `011db38` (scratch worktree, the pin plus the patch, Release), compared with MesenCE 2.2.1 at every NMI, picture
only, with each brightness rule:

| Replay | NMIs | Differ, snesrecomp's rule | Differ, `--fade` | Of those, equal to MesenCE's picture one NMI earlier |
|---|---|---|---|---|
| 01 | 8,592 | 428 | 140 (NMI 1494-7647, 104 runs, mostly single frames) | 49 |
| 02 | 23,756 | 1,006 | 58 (NMI 5935-22862, 44 runs) | 12 |

Every frame in the `--fade` column also differs without `--fade`. `compare.mts --full --picture` on replay 01 finds WRAM, VRAM,
CGRAM, OAM, SRAM, ARAM and the S-DSP identical at every NMI with both rules. For replay 01 the shared `build/` gives the same counts.

Examples (picture dumps viewed locally, not kept):
- Replay 01, NMI 1494 (attract intro, lightning over the machines): 886 pixels, rows 151-175, columns 165-218. MesenCE draws the
  glowing objects on the right machine; the recomp draws them dark.
- Replay 02, NMI 5935 (a town street, the theatre): 788 pixels, rows 75-111, columns 73-95. MesenCE draws the left door open; the recomp
  still draws it closed. VRAM is equal at that NMI, so the two sides disagree about when the tile change reached the lines being
  drawn.
- Replay 02, NMI 7787: 11 pixels (rows 124-135, columns 113-118); NMI 16168: 388 pixels (rows 93-116, columns 113-142). Not
  looked at.

**2026-12-03, round 2 build** (main `f970cbfb` + PRs 09, 10, 11 and #281, glue `integrate`): unchanged, the same frames
(01: 140 from NMI 1494; 02: 58 from 5935), with every memory identical; 05: 18, 06: 35, 07: 3 (05-07 first keys 346, 70,
4283). Plain main gives the same set on 01. `SNESRECOMP_PPU_RENDER_CGRAM_WRITES=0` changes none of it (01 to 1600: 37 frames
either way), so it is not PR 11's render-time CGRAM rule.

## What it is not
Not the brightness rule ([fade-rounding.md](fade-rounding.md)): the colours differ by much more than a 5-bit step, and they also
differ with the rule switched. Not memory: the compare hashes are equal. PPU registers (`$2100-$2133`) are not hashed, so a register
written at a different beam position, or a renderer change, would both fit.

## Where to look
Picture-side commits between `e9c20732` and `4175d146` (renderer and beam): `d6e7b60d` (#278, reads during rendering), `842f9b7f`,
`7cc6e1a8`, `159fbdf1` (#284 beam rules), `2d23d5e7` and `89b92dbf` (beam-owned HDMA picture memory), `dc60b3e4` (general DMA through
the live HDMA beam; our `src/soe_ppu_fixes.c` was adapted to it on 2026-11-28), `f3f70531`, `a238759b`, `30c5f2bc`, `f9df381b`,
`e5b86f83`, `334a80cc`. Next step: bisect with `--picture --fade` on replay 01 up to NMI 1500. These are candidates only; none has
been tested.

## Reproduce
`node tools/compare/compare.mts mesen recomp --replay tools/compare/replays/01-no-inputs-1-loop.mmo --full --picture --keep-going --fade`
reports the first differing NMI and the region counts. The per-NMI lists above came from a scratch probe over `runMesen` and
`runRecomp` (`tools/compare/mesen.mts`, `recomp.mts`) that hashes the picture at stride 1 and runs the recomp with and without
`fade`.
