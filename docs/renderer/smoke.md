# Smoke

Fires in the mod [3D maps](../mods/maps3d.md) smoke (`src/soe_maps3d_smoke.c`, option *Smoke*). It is a small simulation of air, no played-back
animation: smoke rises because it is hot, curls, drifts with the wind and is torn along by whoever walks through it. Drawing only; the game knows nothing of it.

**Where:** fire pits, burning or cold, and wide beds of embers such as hearths (less than half as strong). Every other warm flame that is
no candle (a torch) sends up a thin thread of it, beginning above the flame. Up to ten at once, on and near the screen. The cold pit has its smoke painted on; those
strokes are darkened into the ashes, so there are not two smokes.

**How one frame goes.** Every plume has an upright pane of air, 48 x 96 game pixels, facing us:

1. The embers put in smoke and heat at the bottom, a little more or less all the time.
2. Heat pushes up, wind to the side, more so the higher.
3. Small whirls get a push, or the coarse grid would swallow them.
4. Ten rounds of pressure keep the air from piling up.
5. Air, heat and smoke move on with the flow; smoke thins out, heat fades faster.

**How it is drawn:** after the light, over the finished picture, one value per game pixel. What stands before it covers it, by depth. It takes the
room's brightness and the colours of the fires near it, so it glows at the bottom and turns grey above.

## Known limits

- A pane is flat: seen from the front, as our camera always does, that does not show.
- It throws no shadow, and leaves no trace in the water's mirror.
- A plume starts anew when its fire was far off the screen: for a second it is short.
