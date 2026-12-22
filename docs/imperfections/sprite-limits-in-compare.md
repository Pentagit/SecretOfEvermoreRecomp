# Sprite Limits Lifted in Compare Runs

**Status:** fixed in our glue (2026-12-05): a compare run keeps the hardware's sprite limits.

## What hardware does (MesenCE)
A line shows at most 32 sprites and 34 eight-pixel slivers. The PPU fetches the slivers of the sprites in range backward,
from the last one found to the first, so on a line that wants more than 34 the front-most sprites' slivers are the ones
dropped, and `$213E` reports time over.

## What the recomp did
snesrecomp's default `config.ini` has `NoSpriteLimits = 1` (a player option against flicker), and a compare run starts
with that default. The framework's own limit rule matches MesenCE; it was simply off.

Replay i07 (local, `i07-alchemy-boy-dog-from-state`), NMIs 4283, 4290 and 4291: a fire ring cast over the Boy wants 35
slivers on one line (drawn line 141 at NMI 4283). MesenCE drops sprite 15's sliver and shows sprite 28 under it
(`e7f7ff` at x 174); the recomp drew sprite 15 (`ff5a00`). 1 and 4 pixels; every memory identical. With limits lifted,
`$213E`'s range and time flags are never set either, which a game could read (Evermore was not seen to).

## Fix
`src/game_rtl.c` (`CmpInit`): a compare run sets `g_config.no_sprite_limits = false`, as it sets MesenCE's brightness rule
with `--fade`. Play keeps the player's setting.
