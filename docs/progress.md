# Progress: Replays Against MesenCE

How much of each committed replay plays exactly as MesenCE 2.2.1 plays it, at every NMI from power-on, every byte, nothing
copied in or masked. Measured 2026-11-07 on `develop` with `framework/snesrecomp.patch`, to the end of each replay; since 2026-11-11
the build generates with upstream's region-paced code plus our resume (PR 4): sync rechecked, native 94.05 % (01) and 92.43 % (02);
since 2026-11-12 I/O accesses and jump tables stay compiled too (PR 8): 99.51 % (01) and 99.40 % (02), both still in sync (these four
figures are the tier statistic, compiled against interpreted, with instructions run as C in neither; the column below counts C as native)
(`node tools/compare/full.mts`, native and `--interpreted`, the picture with `--fade`; `tools/compare/probes/run-stats.mts --stats`). How to reproduce:
[testing.md](testing.md).

**Since 2026-12-22** the build runs on plain upstream snesrecomp with an empty patch; the replays measured there, all in sync:
[snesrecomp-bugs/progress.md](snesrecomp-bugs/progress.md).

## The goals at a glance (2026-12-05)

A rating of how far each goal of [roadmap.md](roadmap.md) is reached, 0 = not started, 10 = done as the roadmap defines
it. It is a judgement from the measurements on this page and the sources named; rate again when a row's evidence changes.

| Goal | Rating | Where it stands | What is missing |
|---|---|---|---|
| **WRAM sync** (identical to MesenCE, clock for clock) | **9/10** | Replays 01 and 02 (and the local i05, i06, i07) identical at every NMI in WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, S-DSP state and the picture (below) | The sample stream is not compared; since 2026-12-22 it holds on plain upstream main with our glue |
| **100 % native** (nothing in the interpreter) | **9/10** | 99.88 % of replay 01 and 99.87 % of 02 compiled or C ([Shares](#shares-most-recent)) | 74 interpreter-only variants, the first instruction of bound routines, block moves; on plain upstream main without our PRs 41.6 % ([research/bound-c-on-main.md](research/bound-c-on-main.md)); PRs 9-12 open as #401-#404 ([pr/README.md](pr/README.md)) |
| **100 % C** (every routine as readable reconstructed C) | **6/10** | Every one of the 1,448 recorded routines is bound to C or a piece of a bound one, but for the first five instructions after power-on; in sync on 01, 02, 03 and 04; each row's C also checked by itself against the ROM's code from recorded and random states ([testing.md](testing.md)); 80.9 % of 01's instructions run as C | **Readable:** 828 of the 1,144 bound routines are generated from the asm, exact and unpolished (everscript-vscode `docs/recomp/c-strategy.md` §2). C hands over to the ROM code when an interrupt comes inside a call; a mutation run per new row; the native build with the new rows ([c-port.md](c-port.md)) |
| **The whole game proven** | **6/10** | `04-complete-run`, 311,006 NMIs (about 86 minutes) from power-on, identical to MesenCE to its end (2026-12-22) | Milestone checks, a full-game recording checked by events, one synced replay per act ([roadmap.md](roadmap.md) §3) |
| **Tests and CI** | **6/10** | Every push to `develop`: the ROM-free tests and the packs of four systems on GitHub ([releasing.md](releasing.md)). Locally `ctest`: tool tests, reset, save state, replays 01 and 02 against stored MesenCE runs | The replays cannot run in CI (no ROM); native against interpreted and the runtime tripwires not yet standing checks ([roadmap.md](roadmap.md) §4) |
| **Upstream** (our framework changes in snesrecomp) | **6/10** | PRs 1, 2, 6 and 7 merged; 3 obsolete; 9, 10, 11, 12 and the PR 5 fix open as #401-#405 (2026-12-05) | Reviews; close #281 and #283 in favour of #405 and #401 |
| **Mods and player features** | **5/10** | Six mods built in (`mods/preloaded/packages/`): widescreen, adaptive HUD, convenience, practice cheats, debug overlay, combat RNG; save states | Rewind, "all mods off equals vanilla" as a test ([roadmap.md](roadmap.md) §10) |
| **Releases** (0.1.0, 2026-12-22) | **8/10** | License, notices, player README, versioned and tagged releases, `release/X.Y.Z` to `main` ([releasing.md](releasing.md)) | A pack played through on Windows, Linux and Intel macOS; signing |

**Overall: 6/10.** The core of a recomp, a native build that plays exactly as the reference emulator, is nearly done
(sync and native share 9/10 each) and proven over a complete run. The third goal, readable C, has only begun (3/10), and 0.1.0 is
the first release (2026-12-22).

## Shares (most recent)

The latest known figures; update this table when a build changes them, and add the old row to the history below.
Every instruction the CPU ran over the whole replay, by how it ran: as reconstructed C (bound routines), compiled, or in
the interpreter. Native = compiled + C. Measured with `node tools/compare/probes/run-stats.mts <rom> <replay> --stats`
(its `shares:` line: compiled and interpreted from the glue's per-bank and interpreted-PC counts, C from the bindings'
walked instructions), with every binding of `recomp/bindings.txt` on.

| Replay | Instructions | C | Compiled | Interpreted | **Native** | Measured |
|---|---|---|---|---|---|---|
| `01-no-inputs-1-loop` | 126.8 M | **65.09 %** | 34.76 % | 0.150 % | **99.85 %** | 2026-12-23, `develop`, 348 bound (12 new generic rows); plain upstream main `7ef57e08` |
| `02-new-game-to-flowers` | 351.0 M | **62.80 %** | 37.04 % | 0.167 % | **99.83 %** | 2026-12-23, `develop`, 348 bound (12 new generic rows) |

With the 1,128 generic rows beside the hand-written helpers (merged 2026-12-25), the native build after a full import and a regen: 01 runs **77.16 %** as C,
22.60 % compiled, 0.246 % interpreted (**99.75 %** native); 02 runs **73.89 %** as C, 25.87 % compiled, 0.240 % interpreted (**99.76 %** native). The small
pack, which has no compiled code, runs 80.91 % of 01 and 77.57 % of 02 as C (2026-12-24).

Routines: all **1,448** recorded running are bound to C or part of a bound routine, but for five instructions of `reset_handler`; **707** of the 1,128 generic rows ran
as C on 01, 02, 03 or 04, **1,094** were compared with the ROM's code by themselves. **132** are proven the old way (**9.1 %**: C ran, both replays in sync, mutation
caught); the new rows have no mutation run. Per routine in [progress-internal.md](progress-internal.md), "Bound C".

The C share flatters: most of it is the two NMI waits (`wait_for_nmi`, `field_spare_time_loop`), loops that spin until the
NMI ([research/bound-c-on-main.md](research/bound-c-on-main.md)). Without them it is not measured yet (metric M2 of
[c-port.md](c-port.md) §8).

History (replay 01):

| Date | C | Native | Bound / proven | What changed |
|---|---|---|---|---|
| 2026-12-24 | 80.91 % (small pack) | not measured | 1,128 rows / 132 | every recorded routine: 712 new rows, most of the C generated by everscript-vscode's `draft.mts`; the menus' rows under DB `$80`; the interrupt handlers; the routines behind the mods' hooks |
| 2026-12-24 | 69.89 % (small pack) | not measured | 435 / 132 | 83 routines in two batches (the scripted Mode 7 flight, text and LZSS decoders, menus, script VM, effects, palettes), the four parked rows, and three faults of the helper, one of which cut every long C loop at its first DRAM refresh (+3.7 points) |
| 2026-12-23 | 65.09 % | 99.85 % | 348 / 105 | 12 new generic rows (particles, child reposition, ambient/screen effects, tilemap H-scroll, H-blank window, 8-bit angle multiply, script wake timer, frustum cull, palette reload, spell reflection, HDMA interpolate, target lock); 4 renamed |
| 2026-12-22 | 64.87 % | 99.86 % | 336 / 99 | moved to plain upstream main `7ef57e08` |
| 2026-12-09 | 75.35 % | 99.91 % | 336 / 99 | the follower's step task, steering and roam target, the map-edge test, the point probe, the camera frame, the tilemap streamer, the projectile pool and its sprites, the HUD step; `SOE_LOAD` at ALU instructions |
| 2026-12-08 | 61.90 % | 99.86 % | 326 / 92 | the entity pass `$8F:AFAE`, the entity tick `$8F:CC1E`, the follower's breadcrumb `$8F:9967`; `JMP (abs,x)` tails in the walk |
| 2026-12-08 | 59.77 % | 99.87 % | 323 / 90 | the sprite assembler `$80:9033-$9478` (2 entries, one C), `SOE_LOAD` in the walk |
| 2026-12-08 | 58.49 % | 99.88 % | 321 / 90 | all 302 generated rows bound, 299 run as C (`SOE_AT_LOOP`, `SOE_DB_GATE`) |
| 2026-12-05 | 52.70 % | 99.81 % | 135 / 90 | 117 generated bindings |
| 2026-12-03 | — | 99.70 % | 19 / 19 | round-2 framework (tier statistic, C counted as native) |
| 2026-11-04 | 53.7 % (old i01) | — | 14 / 14 | the two NMI waits bound |

## Replays

| Replay | NMIs | WRAM, VRAM, CGRAM, OAM, SRAM | ARAM | S-DSP registers | S-DSP state | Picture, MesenCE's brightness rule | Native |
|---|---|---|---|---|---|---|---|
| `01-no-inputs-1-loop` | 8,592 | **identical at every NMI** | **identical** | **identical** | **identical** | **identical at every NMI** | 99.88 % |
| `02-new-game-to-flowers` | 23,756 | **identical at every NMI** | **identical** | **identical** | **identical** | **identical at every NMI** | 99.87 % |

Native and all-interpreted runs give the same result in every memory and sound column (the picture with `--fade` was measured
native only).

**2026-12-03 (round 2):** the rows above are measured on main `f970cbfb` + `framework/snesrecomp.patch` = PRs 09, 10, 11 and
#281 ([pr/round2-progress.md](pr/round2-progress.md)): every memory, ARAM and the S-DSP included, identical at every NMI; the
picture with `--fade` still differs in a few frames that plain main has too. Native here is the tier statistic.

**2026-12-05:** the picture too, on every NMI of both replays (and of the local i05, i06, i07): PR 12 sends 16-bit VRAM stores
through the byte path so the raster journal sees them, and compare runs keep the hardware's sprite limits
([imperfections/picture-with-equal-memory.md](imperfections/picture-with-equal-memory.md)).

**Columns**
- **S-DSP state:** output samples, voices, envelopes, BRR buffers and echo, once per NMI; not the audio stream.
- **Picture:** the 224 rendered lines, pixel for pixel, with brightness scaled as MesenCE scales it (`--fade`; play keeps
  snesrecomp's rule, see below).
- **Native:** instructions that ran compiled or as C, not in the interpreter ([Shares](#shares-most-recent), 2026-12-05). The
  bindings and their proof: [progress-internal.md](progress-internal.md), "Bound C".

**What differs, and why**
- **S-DSP state:** the BRR offset at power-on (NMIs 1-320) is fixed in our glue and the ENDX read in PR 10 (#402, open); the
  columns above are measured with both ([imperfections/dsp-brr-offset-reset.md](imperfections/dsp-brr-offset-reset.md),
  [imperfections/dsp-endx-read.md](imperfections/dsp-endx-read.md)).
- **Picture with snesrecomp's own brightness rule:** one 5-bit step apart during fades. snesrecomp rounds as bsnes does, MesenCE
  truncates; with MesenCE's rule nothing else differs ([imperfections/fade-rounding.md](imperfections/fade-rounding.md)).

**What this proves and what not:** about 9 minutes of play, from power-on through the attract demo, and from a new game to
Prehistoria. The whole game is not proven. Earlier measurements, on the replays of 2026-11-05 (now local, outside git):
[progress-internal.md](progress-internal.md).
