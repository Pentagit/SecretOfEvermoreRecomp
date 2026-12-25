# Progress: What Is Reached, in Numbers

Every goal that can be counted, with its share and what the number leaves out. What the words mean (native, generated, bound, C) and which steps are
left: [native-and-c.md](native-and-c.md). Open work: [roadmap.md](roadmap.md). Last measured 2026-12-25 on `develop`; replay 01 / replay 02
where a share depends on the run.

## The metrics

**Plays like the original**

| Metric | Reached | What it leaves out |
|---|---:|---|
| Frames identical to MesenCE, on every committed replay ([below](#replays)) | **100 %** | everything the replays do not play; with all C on, 01 and 02 are checked every 60th frame, 03 and 04 every frame |
| The whole game proven that way | **not measured** | the replays reach Thraxx and Magmar in the first act; the 86 minutes of `04-complete-run` are the intro and one jungle room ([bugs-and-todos.md](bugs-and-todos.md) §1.3) |

**Runs without the interpreter**

| Metric | Reached | What it leaves out |
|---|---:|---|
| ROM recorded as code or data (the translator's input) | **90.3 %** | what no recording ever ran or loaded; 125 of 127 rooms are in it |
| Native: instructions run as generated C or our C, native build | **99.75 % / 99.76 %** | nothing; says nothing about readable |

**Runs as our C**

| Metric | Reached | What it leaves out |
|---|---:|---|
| Recorded routines that have C and are bound | **100 %** (1,448) | the first five instructions after power-on |
| Instructions run as our C, native build | **77.2 % / 73.9 %** | counts two loops that only wait for the next frame |
| … without those two loops | **71.8 % / 71.5 %** | the honest number for the native build |
| Instructions run as our C, small pack | **80.9 % / 77.6 %** | as above |
| … without those two loops | **76.4 % / 75.4 %** | the honest number for the small pack |
| Calls of bound routines that ran to their end as C, small pack | **62 % / 70 %** | 26 / 18 % more start as C and hand over; 12 / 11 % do not start |

These shares do not go to 100 % with more C, because all of it is bound: [why](native-and-c.md#3-when-bound-c-runs-and-why-it-never-reaches-100-).

**The C is right and readable**

| Metric | Reached | What it leaves out |
|---|---:|---|
| Generic bindings compared one by one with the ROM's code | **97 %** (1,094 of 1,128) | the rest wait for the sound chip, never return, or have no usable input |
| Generic bindings that ran as C on replays 01-04 | **63 %** (707 of 1,128) | 20 have neither run nor been compared ([list](progress-internal.md#every-recorded-routine-in-c-2026-12-24-1128-generic-rows)) |
| Recorded routines proven with a deliberate bug the replays caught | **9 %** (132 of 1,448) | not done for the rows added on 2026-12-24 |
| Bindings whose C is written by hand, not generated | **28 %** (316 of 1,144) | whether it reads well |

**Speed** (Apple M4, replay 01, 60 frames/s is real time): native build about 720 frames/s; small pack about 405, and 285 with our C switched off.
No other machine is measured.

## Shares (most recent)

Every instruction the CPU ran over the whole replay, by how it ran. Native = our C + generated. Measured with
`node tools/compare/probes/run-stats.mts <rom> <replay> --stats` (its `shares:` line), every binding of `recomp/bindings.txt` on, 2026-12-25.

| Build | Replay | Instructions | Our C | Generated | Interpreted |
|---|---|---:|---:|---:|---:|
| native | `01-no-inputs-1-loop` | 127.1 M | 77.16 % | 22.60 % | 0.246 % |
| native | `02-new-game-to-flowers` | 352.0 M | 73.89 % | 25.87 % | 0.240 % |
| small pack | `01-no-inputs-1-loop` | 127.5 M | 80.91 % | 0.81 % (entry stubs) | 18.28 % |
| small pack | `02-new-game-to-flowers` | 353.7 M | 77.57 % | 1.09 % (entry stubs) | 21.35 % |

The two waiting loops (`wait_for_nmi`, `field_spare_time_loop`) are 19 % of all instructions on 01 and 8 to 9 % on 02. They were counted in the
small pack by a build with two extra counters (2 and 17 instructions a pass); the native figures use those with the native build's own passes.

## Replays

In sync = identical to MesenCE 2.2.1 at every frame, every byte (the committed replays from power-on, some local ones from a save state), nothing copied in or masked: WRAM, VRAM, CGRAM, OAM, ARAM, the S-DSP's
registers and state, and the picture with MesenCE's brightness rule (`--fade`). How to reproduce: [testing.md](testing.md).

| Replay | Frames | What it plays | Small pack, all C | Native build, all C | Native build, 336 bindings (2026-12-22) |
|---|---:|---|---|---|---|
| `01-no-inputs-1-loop` | 8,592 | logo, intro, attract demo | in sync (memories, every 60th) | in sync (memories, every 60th) | in sync |
| `02-new-game-to-flowers` | 23,756 | new game to Prehistoria | in sync (memories, every 60th) | in sync (memories, every 60th) | in sync |
| `03-intro-to-thrax-dies-at-magmar` | 75,966 | Thraxx, then Magmar | **in sync** | not run | in sync |
| `04-complete-run` | 311,006 | intro, then the South Jungle | **in sync**, SRAM too | not run | in sync, SRAM too |
| i05, i06, i07, i08 (local) | 20,278 | raptors, alchemy, Mode 7 | **in sync** | i07, i08 in sync | in sync |

"Memories, every 60th" is what `ctest` checks: WRAM, VRAM, CGRAM and OAM at every 60th frame.

**Not compared:** the audio sample stream (the S-DSP's state is, once per frame). **Known difference:** with snesrecomp's own brightness rule, which
play uses, fades are one 5-bit step apart ([imperfections/fade-rounding.md](imperfections/fade-rounding.md)).

## History (replay 01)

| Date | C | Native | Bound / proven | What changed |
|---|---|---|---|---|
| 2026-12-25 | 77.16 % native build, 80.91 % small pack | 99.75 % | 1,128 rows / 132 | the native build with the 1,128 rows, seeds imported again and regenerated |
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

The C share fell on 2026-12-22 because more entries of C routines are declined on that framework; why is open. The columns' older measurements and the local
replays: [progress-internal.md](progress-internal.md).
