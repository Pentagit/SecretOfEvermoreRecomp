# Living water

Pools somebody described get waves instead of the game's still tiles (`src/soe_maps3d_water.c`, option *Living water* of
[3D maps](../mods/maps3d.md)). Only the picture changes. Good places to see it: `0x4C`, the pools before the temple
in Nobilia, `0x04`, the bay at Crustacia's fire pit, and the shores `0x4F` `0x05` `0x06` `0x07`. God mode's Windwalker is the quick way to both ([god-mode.md](../mods/god-mode.md)).

## 1. What is water

The tiles named `kWater` in `src/soe_maps3d_tiles.inc`, by the hash of their graphic; they come from the room descriptions
([3d/tiles.md](../3d/tiles.md)). Nothing of the art is stored: bed, mirror and colours are read from VRAM and CGRAM while the game runs,
so a fade or a change of palette follows by itself.

From there water spreads by itself (`SpreadWater` in `src/soe_maps3d_world.c`), because a room shares only some of its water tiles with a
described one, and a sea that moved in some tiles only was cut into squares:

- A tile beside water with at least 60 of 64 dots as blue as water is water.
- A tile beside water with at least 3 blue dots is a **shore**: each of its dots is water or ground by its own colour (`kM3dShoreTile`).
  The shore may draw the same blue from another palette, so its own blue dots count.
- Moving foam on BG1 over it likewise.
- A tile somebody described as something that stands or shines stays that.
- **A fall is no pond.** The foam of a waterfall is blue as well, but pale: a colour whose red is more than 3 above the reddest one the known water uses is none. The white falls of `0x21` and `0x6B` lay there as blue ponds before.

**Under the surface:** BG1 without priority behind BG2 water is mixed into it by the game: a slope one sees through the water, as at the foot of
the pyramid (`0x06`). It is the bed there, bent like any bed, and no cover (`M3dSunken`).

Another room gets living water when its water is described (`"form": "water"`) and the table is made again. Its water should be
whole 16x16 tiles; a described tile that is half shore moves all over. A shore drawn on BG1 over whole water tiles is fine: it lies level with the water.

## 2. The waves

A height per map pixel, for the part of the room the view covers and 24 pixels round it, three steps a frame: every pixel is
pulled to its eight neighbours, loses a little, and a rim gives nothing, so waves come back from it. They run on under what stands
in the pool. What makes them:

| Cause | How it is known |
|---|---|
| Something falls in (the jets of `0x4C`) | BG1 over water that a description names and that moves itself, the lowest cell of it. Foam has no name and makes no waves; a lily or a reed has a name and stands still, only the water below it moves. Until 2026-12-25 that was enough: every plant in the rivers of `0x2F` `0x40` `0x4F` threw rings |
| The Boy, the Dog, anyone else moves in the water | the feet from the entity records, only where the game lets them stand in it: not on a bridge, not beside a pool that lies below its rim |
| Rain | each streak that ends on water pushes it a little |
| The wind | see below, for the picture only |

**Waves of the wind** (`Breeze`): two fields of 30 waves each, long ones and short ones, mostly along the wind and no two crests alike. They drift over the pool at different speeds, the long one a
second time across it. Until 2026-12-24 it was six sines, which made the same dots everywhere. Higher in rain and storm. **Low and slow since 2026-12-25** (the owner's wish: natural, and nothing that draws the eye): about half as high and half as fast.

**Whoever wades** piles the water up before them and lets it fall in behind; at a walk that is a bow wave.

**What sort of water** it is comes from the kind of place ([weather.md](weather.md)), `SortOf`:

| Place | Waves | Light on the bed | Else |
|---|---|---|---|
| Coast | full | in the shallows, hardly any over deep water | swell: every seven seconds a crest comes in, breaks and runs out as foam; deep water is darker; less mirror |
| Nobilia, towns, jungle | three quarters | strongest | |
| Dark forest, castles | the same | half | a little foam |
| Swamp, bog | under a half, they die down soon | weak | a dark mirror |
| Caves, sewers, halls, station | a third: no wind gets there | half | a little more mirror |

**A current streams** (`FindCurrent`, `Ripple`). In the pipes of `0x3D` and `0x3E` the collision word carries people along: bit 13, and the low four bits say which of
eight ways. The Boy drifts 2 pixels a frame there (measured by his position). The water takes both from the same word: long ripples and torn foam
run along at that speed and go round corners. Two patterns take turns, each for 32 frames, so nothing winds up. No wind there. Any room with living water and such cells has it.

## 3. What one sees

| Part | How |
|---|---|
| Bed | the room's commonest 32x32 pixels of level floor, repeated. What a whole row or column of it has more or less than the rest is taken away (`Even`): a step was copied into the pools of `0x0B` as a line right across at every 32nd pixel; moved by the slope (refraction), with the distance from the rim more in the colour the game gives this water |
| Tint | clear water filters blue. The greener than blue the game's own colour is, the more filter, depth and sky follow it: the swamp of `0x01` |
| Leaves | strongly green dots, much brighter than the water, lie on it and rock with the waves; they do not count for its colour |
| Light on the bed | a net of light (`Net`): rays through a small field of waves, bent by its slopes and counted where they meet the bed, 32 pictures that go round, worked out when the first room with water is drawn. Two sizes of it take turns from place to place. The slope of the real waves moves it. Its lines are broad and faint (six passes of blur) and it belongs to the shallows, 50 pixels from the shore; sharp ones were the first thing one saw in every room with water. Over deep water broad patches grow lighter and darker instead, as where a breeze comes and goes. Rings that something made are lenses besides: brighter under a crest |
| Foam | on coasts, measured from the edge one sees (`beach`), for the pool goes on under sand and rocks |
| Mirror | the art north of the shore, upside down. The slope moves it, by more the further away the thing stands, and a slope away from us shows more of it: so ripples tear it apart |
| People | the frame's sprites, upside down from their feet; from a rim, twice its height further down. Only who stands north of the water or over it: we look north |
| Waders | who stands in water stands 9 px deep in it: legs under water are dim and in its colour, the mirror image begins at the waterline, no shadow falls on it. They go in and come out step by step (`M3dWaterWade`, `Wade`) |
| Flanks | lit from the upper left, as the game's pictures are |

## 4. Light on it

In `src/soe_maps3d_light.c`, for every light of the frame (lamps, fires, shots, spells, auras, the sun):

- **The surface tilts**: the flank of a wave that faces the light is brighter. Shadows fall on the water as on a floor.
- **Glint**: the mirror image of the light itself, a narrow bright one in a wide faint one, broken by the slopes. It is added, so a
  dark bed does not dim it, and it fades with a fade.
- **Water takes less than half of a lamp's light** (`kInWater`): the rest goes into it. As bright as sand, the shores of `0x04` and `0x68` were white as ice beside the Boy's lamp.

Tar is a liquid of its own: [giants.md](giants.md).

**Slime** (`murk`): yellow and green with hardly any blue, as in the gutters of `0x79` and `0x7A`. Nobody sees through it, so there is no bed: it keeps the game's own colour and scales, a little
softened, mirrors hardly anything and is dull (`M3dWaterShine`). The palette changes from room to room and moves, so the colours of the frame are asked, not the tiles.

**A bridge flush with the water** has no height that would say one stands on it. Where BG1 covers much of what is round the feet nobody wades (`OnDeck`).

## 5. Limits

- Water lies level with the floor round it unless the room's space is described ([3d/shape-language.md](../3d/shape-language.md)); `0x4C`'s lies 16 lower.
- The bed is invented: the game has none.
- **The room's border is no shore** and the last three pixels before it are painted like the ones beside them; past it the water goes on mirrored, with its light. Left as the game draws them they were the plain blue bars across the bays and rivers of `0x04` `0x40`.
- Out of sight the waves stand still: only the part with water one sees is reckoned.
- A mirror image starts at the first thing north of the water, whatever its height.

**A lone tile of water** on BG1, still and with no water beside it, is none (`LoneWater`): the corner of a pipe in `0x12` has the graphic of a water tile of another room, and mirrored the Dog.

**A lily brings a square of water with it.** On BG1 its tile is full: round the leaf lies the water's colour once more, in the lily's own palette. Without waves, light and mist it was a dull square. The dot
of such a tile that has exactly the colour of the water below is looked through, by the paint and by the pool alike (`FindBacking`, `w->backing`).

**Who stands near the border** loses his mirror image over the last 60 pixels (`Figure`): past the border the picture goes on mirrored, and a second Boy hung in the water there.
