# Any room in 3D

How the mod [3D maps](../mods/maps3d.md) gives a shape to a room nobody made a profile for (`src/soe_maps3d_world.c`). The two
hand-made huts keep their own models ([README.md](README.md)). Light: [light.md](light.md).

## 1. What is what

Every 4x4 pixels of both layers get a class (`src/soe_maps3d_class.c`); height and light follow from it. **To see it, switch on
*3D debugging* and press 1** ([maps3d.md](../mods/maps3d.md)): lines or whole surfaces in these colours, a line every tile, a cross on
every light.

| Class | Colour | How it is recognised |
|---|---|---|
| Floor | blue | one can stand here (collision, to the pixel) |
| Stairs | yellow | collision bit 13 with drift 0, 1 or 2, on whichever layer they are drawn |
| Liquid | cyan | 6 or more connected cells whose tiles keep changing, or lava colours |
| Bush | green | blocked, and at least half of the cell's dots are leaf green |
| Wall | red | blocked, and connected to the map's edge or larger than 24 cells |
| Thing | orange | blocked, small, standing alone; or BG1 standing on such a foot |
| Nothing there | dark grey | blocked and black |
| Decoration | purple | BG1 lying flat on walkable floor or on a liquid: a carpet, lily pads |
| Hanging | light green | BG1 with priority over walkable floor: a canopy, an arch |
| Creature | pink | small animated tiles that change little: goats, chickens, guards drawn as tiles |
| Glowing | white | small animated tiles that change a lot: flames, displays |

## 2. How high the floors lie

**The plane bits do not say it.** Measured over all rooms (2026-12-23): nearly every room uses plane 1 only, and of 453 straight
stairs 444 join plane 1 to plane 1. Planes say who can meet whom, not who is higher.

**Stairs do.** The mod walks through the room: a floor is level, straight stairs climb half a pixel per pixel up the screen (the
other half is depth), side stairs climb one pixel per pixel towards the side their drift nibble names. Where two ways to a floor
disagree, the first wins and a step shows. A room without stairs has one level. The picture is drawn at its own size on the level
the Boy stands on.

## 3. Heights

| Class | Shape |
|---|---|
| Floor, stairs, liquid, decoration | on its level |
| Blocked, outdoors, but the same tile is walked on in three or more places | level: a beach that ends at the sea is no wall. Beside water the colours of walked ground are enough (`Trodden`) |
| Blocked, on BG2 | rises 1 px per px away from the nearest floor, up to 40 px. Between a high floor and a low one south of it: the wall that carries the high one |
| BG1 over blocked ground | stands on the southern foot of that ground, up to 72 px; a taller roof stays at 72 |
| Hanging | 44 px above the floor |
| BG1 that scrolls at another speed than BG2 (the jungle `0x38`: 1.25 times) | one flat sheet at canopy height, moved by the difference |
| Scroll that changes down the screen (`0x52`: clouds and mist drift, the peaks stand still) | each layer's row is read with its band's scroll, the shape stays. The bands are an interrupt's list (`$90:9C3B`, pointer `$1518`): first lines, at +`$0C` BG1's scroll, at +`$18` BG2's; the first line only starts the list. The scroll registers still hold the last band's values when the frame begins |

Inside, walls and black count as endless for light: nothing shines over them, as if there were a ceiling. Outside light passes
over what is low. Which rooms lie under the open sky is a list (`kOpenSky`): no measure of the picture tells a jungle at
night from a cellar (2026-12-23, all rooms). Outside the sun shines only where the picture has next to no black in it.

Tiles that someone described ([tiles.md](../3d/tiles.md)) take their class and height from there.

Both layers are sheets of the picture, lifted. A lifted pixel moves along the line of sight, so through the game's own
projection every room must give the game's picture back, whatever the heights are. That is the test: `SOE_MAPS3D_DEPTH=flat`.

Ground under BG1 was often never painted. Where a lifted roof slides off such ground, a dark copy of the roof fills the hole.

A room stays the game's flat picture when less than 2 % of it is walkable, when BG1 or BG2 is off, and in Mode 7.

## Known faults

- Heights are a guess: a pit rises like a wall, a table is a block, stairs are a ramp.
- Classes are a guess too: dark hedges can count as wall, a statue as half thing, half hanging. Floors reached only by a door or a
  jump lie at level 0. Things are not yet objects with a name (stool, candle, carpet): that is what [descriptions](../3d/README.md) are for.
- Past the room's edge there is nothing: near the border a black wedge shows at the side.
- Slopes are made of 4 px squares and look faceted where light grazes them.
- Most rooms nobody described were never looked at. Which ones were: [3d/progress.md](../3d/progress.md).

To look at one room: `node tools/renderer/lab.mts look <room>` (skill `maps3d`). To look at many: `node tools/renderer/shots.mts --rom <rom>` starts the game from checkpoints of a movie and writes the
game's picture beside the mod's to `out/renderer/shots/`.
