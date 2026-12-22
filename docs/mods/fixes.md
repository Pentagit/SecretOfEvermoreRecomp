# Fixes (planned)

A planned package, `soe.enhancement.fixes`: deliberate departures from the hardware and from the original game that a
player wants, collected in one mod. Each item is a feature of its own, off by default. Vanilla play and every compare
against MesenCE stay as the hardware does it: a compare run turns the whole mod off, as it already keeps the sprite
limits ([../imperfections/sprite-limits-in-compare.md](../imperfections/sprite-limits-in-compare.md)).

Status 2026-12-05: a list, nothing built. Measurements below are from the round 2 build, which matches MesenCE pixel for
pixel on these replays with the hardware's limits on.

## Two kinds

- **Display:** changes only what the player sees or hears. Guest memory stays identical to vanilla at every NMI, so a
  replay against MesenCE still checks the game underneath (memory regions only).
- **Game:** changes what the game does (WRAM differs). Checked against a MesenCE Lua counterpart where one is possible
  ([README.md](README.md#the-parity-check)), otherwise by its own test input.

## Display

| # | Item | Vanilla (hardware) | With the mod | Evidence | Work |
|---|---|---|---|---|---|
| D1 | **No partially drawn sprites** | A line shows at most 32 sprites and 34 eight-pixel slivers; the rest is cut, so sprites lose rows or columns | Every sprite drawn whole | Measured (recomp, limits on): replays 01 and 02 both pass the intro scene in room `$00`, where 280 frames lose up to 8 lines of a sprite to the 32-sprite limit; replay i07, the fire-ring spell in room `$33`, loses slivers on 11 lines in 3 frames. i05 and 06: none. The game never reads `$213E` (no `LDA`/`LDX`/`LDY`/`BIT` of it in the ROM), so this cannot change game state | Exists in the framework (`NoSpriteLimits`, `kPpuRenderFlags_NoSpriteLimits`); the mod should own the switch. Today the framework's default `config.ini` turns it on for every player, unannounced |
| D2 | HD Mode 7 | the flight at 256 × 224 | rotated, scaled ground at 2-8× | Exists in the framework (`HDMode7`); checked in round 2 on replay i05's flight | Mod toggle or leave in the launcher |
| D3 | Widescreen | 4:3 | more of the room | Exists: [widescreen.md](widescreen.md) | — |
| D4 | Instant loads | black screens and music uploads take their time | gone | Exists: [convenience.md](convenience.md) | — |
| D5 | Smooth motion | 60 fields, camera and sprites move in whole pixels at the game's rate | interpolated frames for high-refresh displays | Idea: [../research/experimental-renderer.md](../research/experimental-renderer.md) §3 | Large |
| D6 | Audio interpolation | the S-DSP's Gaussian filter (muffled highs) | a sharper filter | Idea, not checked whether the framework's DSP has a switch | Small if it does |

## Game

| # | Item | Vanilla | With the mod | Evidence | Work |
|---|---|---|---|---|---|
| G1 | **Fifth buff leaves the evicted one active** | Casting a fifth status runs the cleanup of the *new* status on the evicted slot: the old bonus and its glow stay forever and can be stacked | The evicted status is cleaned up | Verified in everscript (`docs/5-status-effects-bug.md`, routine `$91:B7FA`); an Everscript patch exists there | Small: one `hle` binding |
| G2 | Atlas boost kept by saving or dying | per community patch notes: saving or a revive while Atlas is active keeps the boost in the base attack | the boost is removed first | Not verified by us yet (everscript `docs/vanilla-bugs/README.md` lists it from community patches) | Verify, then small |
| G3 | Bazooka ammo underflow | per community notes: cycling ammo at 0 wraps to 255 | clamped at 0 | Not verified by us yet | Verify, then small |
| G4 | Silver Sheath bonus without the charm | per community notes: the sword bonus applies before the charm is owned | only with the charm | Not verified by us yet | Verify, then small |
| G5 | Bazooka at charge level 0 | per community notes: starts at level 0, odd ring and status display | level 1 | Not verified by us yet | Verify, then small |
| G6 | Miracle Cure leaves Confound | per community notes: the cure mask lacks Confound | cures it | Not verified by us yet | Verify, then small |
| G7 | **Slowdown** | the engine is time-sliced; in busy scenes the main loop misses fields | the game gets the CPU time it needs, so it keeps up | Measured as fields in which the scheduler's tick (`$1078`) did not move: 07 38.8 % (room `$33`, the alchemy fight), 05 41.7 % (rooms `$38`, `$46`), 01 19.0 %, 02 10.3 %, 06 4.1 %. An upper bound: loads and scripted pauses may stop the tick too, so the next step is telling those apart | Large: more guest time per field changes timing everywhere, and the game reacts to lag itself (G8) |
| G8 | Fewer enemies after lag | after 3 missed frames the awake-enemy budget `$1076` drops to the awake count; +1 per 1,800 clean frames | budget stays at 6 | Documented in [../widescreen/enemies.md](../widescreen/enemies.md) (scheduler `$8F:DC34`) | Small, but only meaningful with G7 |
| G9 | Sprite budget flicker | the game's own caps (OAM 128 entries, pool `$D8`) drop or alternate sprites when many entities are on screen | a larger budget | Seen in the widescreen work ([../widescreen/sprites-and-cull.md](../widescreen/sprites-and-cull.md)); not measured at 4:3 | Medium (guest buffers) |
| G10 | Run without mashing, hold to talk | — | — | Exist: [convenience.md](convenience.md) | — |

The game bugs G2-G6 come from public patch descriptions. A fix is made from our own reading of the routine, never from a
patch's bytes ([rom-hacks.md](rom-hacks.md)). Each one is verified (address, cause, a test input that shows it) before it is
built, and written up in everscript-vscode's `docs/vanilla-bugs/`.

## Not on the list

- The brightness rounding, the CGRAM and VRAM write rules and the other timing details in [../imperfections/](../imperfections/README.md):
  hardware behaviour nobody sees, not something a player wants changed.
- The Mode 7 read past the ROM (`$80:D113`): harmless in the recomp, which mirrors the ROM like a cartridge.

## Order proposed

1. D1: move the sprite-limit switch into the mod, with the framework default back to the hardware.
2. G1: the one verified game bug, small, with a known test (cast five buffs).
3. Verify G2-G6 from the ROM, then fix the ones that hold.
4. G7: first split the measured lag into slowdown and scripted waits, per room; decide only then.
