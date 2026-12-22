---
name: recomp-debugging
description: Find and fix a recomp bug. Use when the recompiled game crashes, hangs, looks or sounds wrong, or parts from MesenCE, to reproduce it headless and tell whether C, seeds, glue, a mod or snesrecomp is at fault.
---

# Skill: reproduce and fix recomp bugs

The same failure classes repeat, so look for yours first:

```sh
grep -oE '^\| \*\*[^|]+' docs/bugs-and-todos.md        # titles of the solved bugs; then grep the one you want for cause and lesson
grep -n '<symptom or address>' -r docs/bugs-and-todos.md docs/imperfections docs/snesrecomp-bugs
```

## The loop

1. **Reproduce** with a headless script from a save state (skill `recomp`, "Run headless"). Done when two runs dump identical bytes.

   | Starting from | How |
   |---|---|
   | a player's state | ask for `saves/saveN.sav` (Shift+F1..F10 save, F1..F10 load; F1 is slot 0); states before 2026-10-12 do not load |
   | their in-game save | `saves/save.srm`, continued from the title: docs/headless-exploration.md §1 |
   | any room or enemy | `node <everscript>/tools/recomp/room-nav.js <rom> <room> --script` prints teleport and walk lines |
   | a script's end | `Autosave = 1` in `config.ini` and `quit` as the last line write `saves/save0.sav` |

2. **Signal.** One cheap check that says "broken": a VRAM tile hash, a WRAM invariant, a room id.
3. **Mods off.** Still broken? If not, it is that mod's (`docs/mods/`).
4. **Reference.** The same input on MesenCE (skill `replay-testing`). Broken there too: it is the game's own bug, leave it.
5. **Narrow** to the first bad frame, coarse to fine. Keep the frame total: replace `wait N` by `wait`/`dump` pairs that add up to N.
   In the bad frame read `ppuw.tsv` (VRAM writes), `oam.bin` (which sprite uses which tile) and the WRAM diff to the frame before.
6. **Classify and fix** with the table below, from top to bottom.
7. **Verify**: the script, then a longer run (every fight of the room), then the tests of rule 5.
8. **Record** (rule 6), and keep the script or replay as a regression scene.

## Classify and fix

| Suspect | Test | Fix |
|---|---|---|
| Nothing: real art, or a frozen game | the ROM's own frames (`soe://rom/assets/characters/`); `$7E0B19` must advance with `$7E0100` | |
| Bound C | gone with `SOE_HLE_ONLY=none`; then `tools/compare/bindings-proof.mts bisect` | skill `c-bindings`; the C is fixed in `<everscript>` |
| Compiled code | gone with `SNESRECOMP_LLE_BOUNCE=0`, which must be bit-exact with native; bisect entries through `SNESRECOMP_LLE_INTERP_TARGET_FILE` (docs/debugging.md §5.4) | `func <pc24> <reason>` in `recomp/seed-exclusions.txt`: interpreted for every caller |
| A seed | gone with zero seeds (docs/debugging.md §3.2); `node tools/bisect.js` (§6) | `dispatch <pc24> <reason>` for a jump table; else the seed's source in `<everscript>` |
| Renderer | press `r` in the game; Mode 4 needs the legacy one | the config hook in `src/game_rtl.c` |
| Host, save path | load at frame 0 and mid-game: does the game advance? | `src/game_rtl.c`, `src/main.c`, `src/soe_frame_driver.c` |
| Timing | `SOE_COMPARE_NMI_LOG`, then the clock probes in `tools/compare/README.md`; runner switches `SNESRECOMP_NO_POLLGATE`, `SNESRECOMP_NO_VBLANK_FF`, `SNESRECOMP_NO_D9FF` | our glue |
| snesrecomp itself | none of the above | our glue, and a ticket in `docs/snesrecomp-bugs/` |

Run the bound-C test before blaming the framework: a bound routine passed for a framework bug for two weeks. An exclusion took when
its address has only `NULL` variants in `src/gen/dispatch_v2.c`.

## Tools

- Who writes an address, on MesenCE: its debugger, with our names from `<everscript>/out/recomp/asar/mesen/`. Quicker, untrusted: write
  breakpoints in `<everscript>`'s snes9x core, or `<everscript>/tools/recomp/s9x-run.js` for the same script at 10,000 fps.
- The ROM code with our names: `<everscript>/out/recomp/asar/banks/`, or `soe://rom/code/<name>/`.
- Runner switches: `grep -rhoE 'getenv\("SNESRECOMP_[A-Z0-9_]+' snesrecomp/runner/src`.

## Traps

- A target file of `func` roots is not an interpreter-only run, and lines are plain hex: `$8CCFFD` is skipped without a warning.
- Excluding a root does not stop snesrecomp compiling the routine as a call target; `force_lle`, which a `func` line emits, does.
- `SNESRECOMP_INTERP_PCTRACE=1` changes the run it traces.
- Coordinates written during a fade-in are ignored; a teleport into the canopy hides the Boy.
- Exclusions are dated workarounds: after a framework or driver change, rebuild without each and compare native with interpreted.

Clock-level hunts against MesenCE (register sample points, SPC callbacks, probes): docs/research/mesence-parity-lessons.md.
