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
| Nothing there | dark grey | blocked and black, or one dark colour all over the cell: around the lava cave `0x3B` it is brown |
| Decoration | purple | BG1 lying flat on walkable floor or on a liquid: a carpet, lily pads |
| Hanging | light green | BG1 with priority over walkable floor: a canopy, an arch |
| Creature | pink | small animated tiles that change little: goats, chickens, guards drawn as tiles |
| Glowing | white | small animated tiles that change a lot: flames, displays |

## 2. How high the floors lie

**The plane bits do not say it.** Measured over all rooms (2026-12-23): nearly every room uses plane 1 only, and of 453 straight
stairs 444 join plane 1 to plane 1. Planes say who can meet whom, not who is higher.

**Stairs do.** The mod walks through the room: a floor is level, straight stairs climb half a pixel per pixel up the screen (the
other half is depth), side stairs climb one pixel per pixel towards the side their drift nibble names. Their edges run at 45 degrees
through cells that are half blocked and carry no stair bit; beside side stairs such a cell counts as steps too (`Stairs`), or the flight falls to splinters. Where two ways to a floor
disagree, the first wins and a step shows. A room without stairs has one level. A patch of floor
under 32 nodes that nothing leads to (the gap behind a chest) says nothing and takes the room's usual level. The picture is drawn at its own size on the level
the Boy stands on.

**Where the game has no stairs,** a few lines per room name the floors, ramps and cliffs: [terraces.md](terraces.md).

## 3. Heights

| Class | Shape |
|---|---|
| Floor, stairs, liquid, decoration | on its level |
| Blocked, outdoors, but the same tile is walked on in three or more places | level: a beach that ends at the sea is no wall. Beside water the colours of walked ground are enough (`Trodden`) |
| Blocked, on BG2 | a wall seen from the south rises 1 px per px from its foot, up to 96 px (leaves: 40). Its other sides are steep: 3 px per px indoors, 1.5 on rocks outdoors, 1 on leaves. Between a high floor and a low one south of it: the wall that carries the high one |
| Large black areas (`FindBehind`) | outdoors as high as the wall in front of them. Indoors level: raised they show nothing more and hide the floor behind them |
| The rim where a floor ends towards us or beside us, then black (`OpenFront`) | level with the floor. A rim's cells hold the colour of the black (`M3dRims`); a post, a candlestick or a chest on the edge has none of it and stands |
| A wall that ends over the black (`StandOverBlack`) | stands there, as on a floor |
| BG1 over blocked ground | outdoors it stands on the southern foot of that ground, up to 96 px, leaves 40, never below the ground it is painted on. Indoors it is as high as the wall behind it |
| A small BG1 drawing alone on the floor (`M3dPieces`): plant, sign, post | upright on its lowest row, all of it; a few pixels high it lies flat. Tufts of grass throw no shadow |
| BG1 in the ground's own colours beside a path (`Rim`) | level: the ragged edge of the path, no ledge |
| Indoors, blocked ground that BG2 paints like walked floor (`M3dLaid`) | floor, under a chest or a barrel: the thing stands on it. Before, the floor rose to a wedge there |
| Indoors, a BG1 drawing that ends on the floor and reaches over the wall behind (`StandOnFloor`) | upright before the wall, up to 96 px; a candlestick's arms stand with its stem |
| Leaves on the ground (`Beds`) | one soft mound, at most 10 px. Gourds, flowers and fire pits: [props.md](props.md) |
| Leaves that end in the dark of a wood (`Woods`) | one gentle bank up to 18 px: [props.md](props.md) |
| Grass one can cut | ground whose leaves rise up to 4 px: [terraces.md](terraces.md) |
| Painted animals and people | one upright flat card each: [panels.md](panels.md) |
| Hanging | 44 px above the floor |
| BG1 that scrolls at another speed than BG2 (the jungle `0x38`: 1.25 times) | one flat sheet at canopy height, moved by the difference |
| Scroll that changes down the screen (`0x52`: clouds and mist drift, the peaks stand still) | each layer's row is read with its band's scroll, the shape stays. The bands are an interrupt's list (`$90:9C3B`, pointer `$1518`): first lines, at +`$0C` BG1's scroll, at +`$18` BG2's; the first line only starts the list. The scroll registers still hold the last band's values when the frame begins |

Inside, walls and black count as endless for light: nothing shines over them, as if there were a ceiling. Outside light passes
over what is low. Which rooms lie under the open sky is a list (`kOpenSky`): no measure of the picture tells a jungle at
night from a cellar (2026-12-23, all rooms). Outside the sun shines only where the picture has next to no black in it.

Tiles that someone described ([tiles.md](../3d/tiles.md)) take their class and height from there. One exception: 48 px or taller in a room
nobody described, where the wall rule already lifts it. A shaft is one tile over and over; by its own height it started again in every cell
and pillars zigzagged.

**Past the room's border** (`Border`) nobody painted anything, and with depth one looks there. The ground goes on at its height, mirrored, and
fades out within 96 px. Only as much of it goes on as is of one kind with the border (`OneKind`): as high, as covered, and painted or plain (`FindPlain`: a cell of one
colour but for a few dots). A short stretch goes there and back again. Before, a whole wall with its windows and torches stood outside once more (`0x75` `0x02`).

**Painted black is nothing.** Artists drew the dark outside a cave as black tiles, and as ground it got fog, brighter than the rock beside it, and lamps lit it. A cell that is
black throughout (`kM3dPlainBlack`) gets neither.

Rooms with a shape of their own (`shape.json`) keep it; walls there still follow the older limits of 40 and 72 px where the shape says nothing.

Both layers are sheets of the picture, lifted. A lifted pixel moves along the line of sight, so through the game's own
projection every room must give the game's picture back, whatever the heights are. That is the test: `SOE_MAPS3D_DEPTH=flat`.

Ground under BG1 was often never painted. Behind a described thing the ground beside it goes on there (`Beside`). Where a lifted roof slides off such ground, a dark copy of the roof fills the hole.

The picture is drawn at its own size on the Boy's level. In a scene whose camera leaves him, the level in the middle of the screen counts (`ViewLevel`):
the pan up the mansion's front `0x02` keeps its size.

A room stays the game's flat picture when BG1 or BG2 is off, in Mode 7, and where §4 says so. The one exception is a dark cave (`0x4B`):
there BG1 is no picture but the darkness, subtracted from BG2 around the Boy. The mod builds the room from BG2 and lays that darkness
over the finished picture.

## Who hides whom

In 2D the game's layers hide a character. With depth, things stand elsewhere in the picture, so what is **seen** at a dot decides, not the
layers (`FillBehind` in `src/soe_maps3d.c`). Each dot of the finished picture carries its kind in its alpha (`M3dAs`) until the characters are drawn:

| Kind | Hides a character who is |
|---|---|
| Thing: a body of known shape (hut, a hand-made room's furniture) | more than 6 px behind it |
| Roof: dots with priority on either layer, unless colour math lets one see through | behind it, or up to 12 px in front: these are guessed heights, and the game means them to cover |
| Ground: everything else | more than 56 px behind it in a described room, never where the ground is a guess |
| Another character | behind them |

Sprites of the highest priority treat roofs like ground (birds). Where nothing was built, the game's picture decides. A sprite of the two
lowest priorities stays hidden where the game hides it.

**The Boy and the Dog are never lost.** Where something hides a dot of theirs that the game shows, it shimmers through what stands before it, three parts of eight. A wall that
rises in 3D swallowed them where the flat picture shows them whole, and one no longer knew where one was. Behind what hides them in the game too they stay hidden.

Only the picture is concerned: where one can walk is the game's own collision, untouched.

## 4. What the rule cannot know

`src/soe_maps3d_rough.inc` is one hand-written line per fact: a room or a rectangle in it, a kind, a number of pixels. It is far
cheaper than a real description. Such a line never changes a room that has a shape, except for its light (`Shine` `Window` `Beam`).

| Kind | Meaning |
|---|---|
| `Tall` | walls go up to that many pixels instead of 96 |
| `Drop` | what blocks the way is a hole: it falls that deep below the floor's edge |
| `Flat` | level ground at that height, whatever blocks the way. With `colours`: only where BG1 has these palettes (the gutters of `0x79`, floors between the blocks of a `Hall`) |
| `Low` | it lies that far below the floor: a swamp. With `colours`: only what has these palettes, a pit with upright edges ([terraces.md](terraces.md)) |
| `Face` | the whole rectangle is one upright front, its foot at the lower edge: a street of houses, a sky |
| `Hall` | rooms cut into one block of stone this deep: upright sides, hidden passages inside the wall ([halls.md](halls.md)) |
| `Sky` | everything beyond the floors is far below, and floors have one level: towers drawn from the front |
| `Sparks` | everything lies level, whatever blocks the way, and bright yellow marks shine: the makers' test map |
| `Window` | panes with daylight behind them ([light.md](light.md)) |
| `Well` | a round opening in the ceiling: the place on the floor right below it |
| `Shine` `Beam` `Acid` | a lamp, display or heater; a lifting beam; a lake that glows green ([light.md](light.md)). `Shine` with `colours` set says the opposite: nothing shines in this rectangle (the white claws and bubbles of `0x16` were taken for lamps) |
| `Tree` | a tree in its palette, upright; with a number a wood in rows ([props.md](props.md)) |
| `Block` `Card` `Tube` | a cuboid, an upright cutout, a round pipe ([props.md](props.md)) |
| `Body` `Grate` | a part of a creature that rises from the water, a grating level above it ([props.md](props.md)) |
| `Picture` | left as the game draws it: no floor to stand a room on (a skyline, a waterfall) |
| `Heaven` | painted sky or a painted far country: it keeps its brightness, no lamp lights it, no shadow falls on it. Only the light: its shape other lines say. In a room of `Sky` whatever is light blue or white between the towers is that by itself. Of BG2 alone; with 1 as its number of BG1 too (`0x52`). Past the border the room goes on mirrored, and its sky with it |

**Trying a line** needs no build: `SOE_MAPS3D_ROUGH=<file>` reads a copy of `src/soe_maps3d_rough.inc` when the program starts, instead of the lines it was built with. Several people can try lines with one program.

**What forty rooms taught about lines** (2026-12-25, seven testers):

- The two that cured most: a `Face` over a whole front (temple, giant insect, pyramid, low rocks), and `Flat` for banks, planks and floors with fringed edges.
- `Flat` does not hold down small things: gravel, rails and stones rise again after it (`M3dPieces`). `Sparks` with a rectangle does, for it is applied last.
- `Flat` with a height lifts the blocked ground beside it as well. Look at the neighbours.
- The southern rim of a cave or hall stood as a stair with floor behind it: one `Flat` over everything south of the floor (`0x2E` `0x30` `0x5E` `0x60` `0x63` `0x64`), across the whole width, or stripes appear.
- The black outside may count as floor and then fights with the floor that goes on beneath the walls, in black squares: `Flat` at -2 (`0x00`).
- `Gap` with a number below 0 raises the painted top of a wall one can walk up to, without making it floor: battlements (`0x5D`).
- Leaves some other room describes beat `Drop` and `Flat`. `Gap` presses BG2 down, `Post` with a row far in the north BG1 (the wood at the foot of `0x19`).
- A `Card` with a number up to 8 is drawn 2 pixels thick (6 gave candlesticks and chairs a comb on their upper edge), one with 9 or more has no thickness.
- A torch on a free block needs a `Block` of its own before the block's line, or its flame is lost.

`Giant`, `Shell`, `Leg`, `Limb` and `Tar` are in [giants.md](giants.md), those of a room with terraces in [terraces.md](terraces.md).

**The side of a house** nobody painted gets the clean front stone nearest to that corner: no door, no drain, no roof. Where a stall hides
it, the best front of the room does (`CleanRun`, `FindFront`). **Under an awning** BG2 shows the paving, not a copy of the cloth (`BelowRoof`).

## When a room is measured again

Finding all heights takes several frames ([speed.md](speed.md), 6). It happens when the room's grid or collision changes, and when one of its graphics is seen to move
for the first time, because then it may be a flame or water. Only graphics that the room's two maps show count (`WatchTiles`): the watch once took in the
characters' graphics too, and Bugmuck was measured 53 times in its first 400 frames. Late finds are gathered: a graphic somebody named (water, a flame) for 12 frames, one that merely moves for 12, 24, 48 and then 96 (`kGather`, `kPatience`), for each
measuring is a frame that comes late. `0x25` was measured 13 times in its first six seconds, now 9 times.

## Known faults

- Heights are a guess: a pit no line of §4 names rises like a wall, a table is a block, stairs are a ramp, curtains are wavy.
- Classes are a guess too: dark hedges can count as wall, a statue as half thing, half hanging. Floors reached only by a door or a
  jump lie at level 0. Things are not yet objects with a name (stool, candle, carpet): that is what [descriptions](../3d/README.md) are for.
- Castle walls with several storeys above each other (`0x6E`) bulge at the sides; torches there lean.
- Slopes are made of 4 px squares and look faceted where light grazes them.
- Rooms nobody described were looked at in one or two places each, not from end to end.

To look at one room: `node tools/renderer/lab.mts look <room>` (skill `maps3d`). To look at many: `node tools/renderer/shots.mts --rom <rom>` starts the game from checkpoints of a movie and writes the
game's picture beside the mod's to `out/renderer/shots/`.
