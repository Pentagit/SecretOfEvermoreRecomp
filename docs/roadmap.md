# Roadmap

Open work, in working order: each section needs the one before it, except §6 to §8, which can run at any time. Evidence
for each item: [progress.md](progress.md), [progress-internal.md](progress-internal.md), [bugs-and-todos.md](bugs-and-todos.md),
[research/great-recomp-gap-analysis.md](research/great-recomp-gap-analysis.md).

Key: 🔴 blocks the next stage · 🟡 open gap · 🟢 later or optional · 👤 needs the owner's decision

## How we got here

Three goals, in this order, each resting on the one before: **WRAM sync** (the recomp does what MesenCE does, clock for clock),
**100 % native** (nothing runs in snesrecomp's interpreter), **100 % C** (every routine as readable reconstructed C).

| Stage | When | What | Result |
|---|---|---|---|
| Seeds from a recording | 2026-10-12 | snesrecomp, seeded by everscript-vscode's CDL: which code ran, with which register widths, which jump tables. The first recording covered about a tenth of the ROM | The game boots and plays; each wrong seed a bug of its own, fenced off in `recomp/seed-exclusions.txt` ([bugs-and-todos.md](bugs-and-todos.md) §2) |
| More of the ROM recorded | 2026-10-30 | A recording of a whole playthrough: 90 % of the ROM touched ([cdl-and-seeds.md](cdl-and-seeds.md)) | 1238 native variants instead of 685, and the bugs that more compiled code exposes |
| A comparison tool, very simple replays | 2026-10-24 to 10-30 | Hash every RAM at every NMI on both sides, keyed by the game's frame counter; replays from power-on with no input first, then a new game. MesenCE as the reference, snes9x only a probe ([reference-emulators.md](reference-emulators.md)) | The first difference became a clock and an address instead of a picture |
| WRAM sync | 2026-10-30 to 11-07 | Our frame driver for the interrupt and field rules, then the framework's timing (PR 1), compiled code charged by the bus (PR 3); in the end no copied RNG and no masked byte | Replays 01 and 02 identical at every NMI from power-on, native and interpreted ([progress.md](progress.md)) |
| 100 % native | 2026-11-03 | Compiled resume (PR 4), exclusions lifted, seed widths checked against the CDL | 16 % → 99.7 % of replay 01's instructions compiled or C; since 2026-11-11 on upstream's region-paced code 13 % → 94 %, upstream as [#283](https://github.com/RetroPortingToolKit/snesrecomp/pull/283) |
| 100 % C | from 2026-11-03, in progress | Routines bound to everscript-vscode's reconstructed C, each proven by replay 01 and a deliberate corruption the test must catch | 53.7 % of replay 01 as C ([progress-internal.md](progress-internal.md), "Bound C"); slow, one routine at a time |

## Where it stands (2026-12-05)

| Area | State |
|---|---|
| Accuracy | The committed replays 01 and 02 match MesenCE 2.2.1 in every memory (WRAM, VRAM, CGRAM, OAM, SRAM, ARAM, S-DSP) at every NMI from power-on, native and interpreted, nothing copied or masked ([progress.md](progress.md)) |
| Picture and sound | Identical at every NMI with MesenCE's brightness rule (`--fade`); the audio sample stream is not compared |
| Tests | `ctest`: tool tests, the generated bindings, reset, save state, both replays against stored MesenCE runs, plain and widescreen ([testing.md](testing.md)) |
| Framework | Upstream snesrecomp main `11d58148` plus `framework/snesrecomp.patch` = PRs 9-12 and the #281 fix, all open upstream as #401-#405; PRs 1, 2, 6, 7 merged ([pr/README.md](pr/README.md)) |
| What the proof leaves out | The audio sample stream, and all but about 9 minutes of play |
| Release and player features | 0.1.0 (2026-12-22), four setup packs; since 2026-12-23 also the [small pack](small-pack.md), which builds nothing |

## 1. Publish

| | Task | Done when |
|---|---|---|
| ✅ | **`LICENSE`** (2026-12-22): PolyForm Noncommercial, licensor r-bin; snesrecomp's required notice stays | Done |
| 🔴 | **Check a clean clone** on a machine with no local state: clone, `tools/regen.sh`, build, `ctest` | It passes |
| 🟡 | **Send the framework changes upstream** as separate PRs, smallest first ([pr/README.md](pr/README.md)) | `framework_pins.txt` names upstream commits and the replays still sync |

## 2. Prove what the player sees and hears

`node tools/compare/full.mts` compares every RAM, the picture and the S-DSP's state at every NMI.

| | Task | Done when |
|---|---|---|
| ✅ | **Fades round differently** (2026-11-07): snesrecomp rounds as bsnes, MesenCE truncates; with MesenCE's rule (`--fade`, PR 5) both replays' pictures are identical at every NMI ([imperfections/fade-rounding.md](imperfections/fade-rounding.md)) | Done |
| 🟡 | **A brightness write during a frame** reached rows already past (a local replay from a state, key 2992, rows 0-24; measured with the old `--fade` rewrite) | Measured again with the new switch: gone, or explained and fixed |
| 🟡 | **ENDX differs** ([imperfections/dsp-endx-read.md](imperfections/dsp-endx-read.md)): a clock early at two single keys; on 02 from NMI 18503 the read is on time and voice 7 reaches its sample end only in snesrecomp's S-DSP (`probes/dsp-reads.mts`, 2026-11-07) | Fixed in PR 10 ([#402](https://github.com/RetroPortingToolKit/snesrecomp/pull/402), open): merged upstream |
| 🟡 | **Compare the sample stream.** `sound` is the S-DSP's state once per NMI. MesenCE 2.2.1 cannot give the stream: its Lua has no audio access, and its WAV recorder (UI only) records the mixer's resampled output, not the S-DSP's 32 kHz samples. Two ways: a probe reading `spc.dsp.outSamples*` on every SPC700 instruction over a few frames (as `probes/spc-trace.mts` reads registers), or a MesenCE build of our own that writes the raw samples, named as such | Samples compared around every open `sound` key, then over a replay |
| ✅ | **BRR offset at power-on:** fixed in our glue; framework fix in PR 10 (#402) ([imperfections/dsp-brr-offset-reset.md](imperfections/dsp-brr-offset-reset.md)) | Done here; upstream when #402 merges |
| 🟡 | **Close the DMA-only fixes.** VRAM and CGRAM writes during rendering are handled for DMA alone, and `$213B` bit 7 for DMA reads | CPU-side cases fixed or shown not to occur |
| 🟡 | **Try the new renderer on the picture comparison** once Mode 4 exists upstream (§9) | `SoeAfterConfig`'s override removed, or the reason written down |
| ✅ | **HD Mode 7 on macOS** (2026-11-10): fixed in our framework patch ([pr/07](pr/07-hd-mode7-apple-gl.md), [bugs-and-todos.md](bugs-and-todos.md) §3 item 12); `SoeHdMode7Off` removed PR 7 ([#279](https://github.com/RetroPortingToolKit/snesrecomp/pull/279), merged 2026-11-20 `3d8f2094`; dropped from `framework/snesrecomp.patch` 2026-11-28) |

## 3. Prove the whole game

| | Task | Done when |
|---|---|---|
| 🔴 | **Milestone checks:** `(address, expected value)` lists for rooms, boss flags and items | Checks are named facts, not magic numbers |
| 🔴 | **Play a full-game recording on the native build, checked by events only** (it does not sync, so never a frame comparison) | Every region, boss and the ending reached in order, recorded in `progress.md` |
| 🟡 | **A person finishes the game** on the native build | Written down with the build and the date |
| 🟡 | **Record more MesenCE movies from power-on**, one per act. Hand-played recordings found bugs the attract demo never reached | One synced replay per act, committed |
| 🟡 | **Re-run the older check:** the 21 fights in room `0x38` (`tools/check-obj-tiles.js`; `tools/verify-intro.js` went 2026-11-07: replay 01 covers the intro and attract demo byte for byte) | Pass, or the check removed as superseded |
| 🟡 | **Audit the 208 pushed-address returns** in `recomp/bank*.cfg`; `$8F:9817` is suspected | A native-vs-interpreted run reaches each, or each is explained |

## 4. Tests and CI

| | Task | Done when |
|---|---|---|
| 🟡 | **ROM-free CI on every push** to `develop` (`develop.yml`, 2026-12-22): the unit tests and the setup packs | Green on GitHub, on Windows, Linux and macOS |
| 🟡 | **Native against interpreted as a standing check** (`tools/compare/probes/native-vs-interp.mts`) after each regeneration | One command with an exit code |
| 🟡 | **Arm snesrecomp's runtime tripwires in headless runs** (M/X claim, DB, stack drift, phantom PC) | A trip fails the run |
| 🟡 | **Event-based regression test** for gameplay outcomes (§3's checks) | In `ctest`, skipped without a ROM |
| 🟢 | **"All mods off equals vanilla"** once mods exist | Replays sync with every mod compiled in and off |

## 5. First release

| | Task | Done when |
|---|---|---|
| 🔴 | **Build and run on Windows and Linux.** `release.yml` targets them; every measurement so far is from a Mac | The replay tests pass on each |
| ✅ | **Player README** (2026-12-22): install per system, controls, how to report problems | Done |
| ✅ | **[0.1.0](https://github.com/r-bin/SecretOfEvermoreRecomp/releases/tag/v0.1.0)** (2026-12-22): `release/0.1.0`, then `main` ([releasing.md](releasing.md)) | Done |
| 🟡 | **Session replay recording:** in memory, hashes per frame on disk, capped | A player's report replays in `compare.mts` |
| 🟢 | **Other ROM releases** need their own addresses; keep refusing them with a clear message until then | — |

## 6. Native share (goal 100 %)

| | Task | Done when |
|---|---|---|
| ✅ | **Region-paced handbacks** (2026-11-12, PR 8 draft, [pr/08](pr/08-compiled-io.md)): I/O accesses, resolved `(abs,X)` jump tables and bodies entered near the stack top ran interpreted, 94 % of all interpreted instructions; now compiled with the interpreter's bus timing. Replay 01: 94.06 % → 99.51 % (tier statistic), both replays still in sync | Done |
| 🟡 | **First instruction of bound routines:** calls reaching a bound entry at a deadline, now the largest interpreted item (about 0.2 M of 0.3 M on 01). A resume entry at the HLE stub parts sync at NMI 362 (our widescreen hooks at `$8E:E45C`/`$E4B0` sit inside a routine), so the fix belongs in `src/soe_bindings.c` | Compiled code or C runs at those entries |
| 🟡 | **Block moves and the NMI path:** `mvn`/`mvp` (`$8F:9E70`, `$9E9B`, about 0.07 M on 01), `jml [$0125]` and `rti` (`$80:84BE`, `$84C8`, one each per frame) are still unmodeled in region-paced code | A paced recipe each, or left interpreted with the reason written down |
| 🟡 | **Single steps around the NMI:** about 3 % run interpreted, cause open | Traced inside snesrecomp and explained |
| 🟡 | **74 interpreter-only variants.** The `$8E:9EBE`-`$8E:AD3D` dispatchers need `noreturn_jsr` for `jsr (abs,x)`; `$91:B7FA` and `$91:BB72` dispatch through 16-byte records, which `idx:X` cannot describe | Compiled, or left interpreted with the reason written down |
| 🟢 | **Code the CDL never recorded** (about 10 % of the ROM, assets included) | Seeds from later replays; speed only, not correctness |

## 7. Readable C

The plan for the whole port (levels, phases, open questions): [c-port.md](c-port.md).

| | Task | Done when |
|---|---|---|
| 🟡 | **Bind more routines**, generated: one name in `recomp/bindings.txt` (skill `c-bindings`); proof: replays 01 and 02 in sync, the C path runs, its mutation is caught (`tools/compare/bindings-proof.mts`) | Each new binding has a row in [progress-internal.md](progress-internal.md), "Bound C" |
| 🟡 | **Next targets:** the LZ decompressors, then the room tilemap loader and collision unpacker | Bound and proven |
| 🟡 | **A build report** listing which routines run as C, compiled or interpreted | Written by each build |
| ✅ | **Bound C that calls asm** (2026-12-05: `soe_call_rtl/rts` in the generic helper, game-rtl §4b) | Done; `entity_sleep_wake` still needs its marks (everscript-vscode) before it can be bound |

What limits the C share, measured on the old replay 01 (2026-11-04): 664 routines run; 9 hold 50 % of its instructions, 76 hold
90 %, 233 hold 99 %. A binding's C runs only when it fits before the next deadline; a routine that can stop between steps,
as the raycast does, is not held to that for its whole length. A binding needs no hand-written cycle costs: `SOE_AT` marks
in the C are enough (`src/soe_cost.c`). Details: [progress-internal.md](progress-internal.md), "Bound C".

## 8. Speed

| | Task | Done when |
|---|---|---|
| 🟡 | **Measure on weaker machines.** About half the time is the PPU's per-pixel renderer; only Apple Silicon is measured | Numbers for one low-end PC and a handheld-class device |
| 🟢 | **Optional faster mode** if a target falls short, with the accurate build kept as the default | Only after a measured need |
| ✅ | **Widescreen E6, whole room at full speed** (2026-11-09): the field tick's script and entity part runs in free time (no emulated time; `soe_frame_driver_free_time`), all 21 enemies of `0x38` awake at full speed ([widescreen/enemies.md](widescreen/enemies.md#e6-as-built)) | Done |

## 9. Upstream reports for snesrecomp

Written up in [bugs-and-todos.md](bugs-and-todos.md) §3. Each goes out as its own report or PR.

| | Report |
|---|---|
| ✅ | Access-exact timing (#241), PPU reads during rendering (#278), the frame driver's MesenCE rules (#284): merged. Open: #401-#405 ([pr/README.md](pr/README.md)) |
| 🟡 | BG Mode 4 in `NewRenderer` |
| 🟡 | File save states omit `g_cpu`, the beam driver's resume point and the clocks |
| 🟡 | `RtlReset` does not reset `g_cpu` or call `session_reset` |
| 🟡 | D flag not cleared on an interrupt (`cpu_push_interrupt_frame_at`) |
| 🟡 | An empty `$420B` write is charged as a DMA |
| 🟡 | Stack-frame context lost in `interp_tier_dispatch_tail` |
| 🟡 | Function names choose resume entries: break the tie by entry PC |
| 🟡 | Every HiROM mirror is compiled (233 of 317 files never ran) |
| 🟡 | `getenv` on every interpreter entry (about 1 % of the main thread) |
| 🟡 | Save root cut at 96 bytes without an error |

## 10. Player features

All are mods that leave vanilla intact, and none starts before the mod hook layer exists. Designs:
[research/snesmod-addons.md](research/snesmod-addons.md), [research/enhancements.md](research/enhancements.md).

| | Task | Note |
|---|---|---|
| 🟡 | Mod hook layer | Change a decision where it is used, not a value other routines compare later |
| 🟡 | Rewind and a save-state browser | Save states already work |
| 🟡 | Widescreen | Researched: [widescreen/README.md](widescreen/README.md). Needs room prefill clipped to the camera limits, HUD placement, a menu/field gate; sprites past the original edge are culled by the game |
| 🟡 | Fix for the 5-status-effects bug | Cause known: [everscript-vscode docs/5-status-effects-bug.md](https://github.com/r-bin/everscript-vscode/blob/develop/docs/5-status-effects-bug.md) |
| 🟢 | Quality of life: hotkeys, hitbox overlay, translations | |
| 🟡 | Rooms in 3D | Every room, with ray-traced light, as the mod [3D maps](mods/maps3d.md), off by default; next is playing with it, then a shader: [renderer/progress.md](renderer/progress.md) |
| 🟢 | MSU-1 music | Sound port commands are known |
| 🟢 | Co-op, then netplay | Last: they change game state, so §3 comes first. What others do and our steps: [mods/ideas.md](mods/ideas.md) |
