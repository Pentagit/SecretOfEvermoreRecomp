# Rooms in 3D

Can the recomp draw Evermore's 2D rooms in 3D? **Yes, for rooms like these, and most of the work is already in the
ROM.** A prototype turns two rooms into models: Strong Heart's hut from outside (`0x33`) and inside (`0x34`). It writes
still pictures; the mod [3D maps](../mods/maps3d.md) draws the same two rooms in the running game (§9), and every other room by a general rule
([world.md](world.md)), with ray-traced light ([light.md](light.md)), living water ([water.md](water.md)), a skeleton view for debugging ([bones.md](bones.md)), terraces ([terraces.md](terraces.md)), sides ([sides.md](sides.md)), a giant bug and tar ([giants.md](giants.md)), standing gourds and flowers ([props.md](props.md)), flat people, statues and trees ([panels.md](panels.md)), halls cut into stone ([halls.md](halls.md)), smoke ([smoke.md](smoke.md)), and weather, fog, sand and small animals ([weather.md](weather.md)). What does not come for free is shape: each kind of room needs a small
profile.

Where all 3D work stands: [3d/progress.md](../3d/progress.md). Decisions and faults of the two huts: [progress.md](progress.md). Code: `tools/renderer/`.

```
node tools/renderer/render.mts --from <everscript-vscode checkout> --room 33    # out/renderer/33-*.png
node tools/renderer/render.mts --from <checkout> --room 34 --open 0,1,2         # gourds and pot opened
```

| Picture | Shows |
|---|---|
| `*-fixed.png` | the view a player would get (§3) |
| `*-fixed-east.png` | the same with the camera at its eastern limit: near things move more |
| `*-check.png` | from the side, only to check that the model is solid |
| `*-game-camera.png`, `*-picture.png` | the model through the game's projection, and the original |

The pictures contain the game's art, so they stay in `out/`. The tool borrows the room decoder of an everscript-vscode
checkout; the build and ctest read nothing outside this repository.

## 1. Why this is possible

A room is drawn in two layers, and the artists used them the way we need:

| Layer | Hut outside `0x33` | Hut inside `0x34` |
|---|---|---|
| BG2 (terrain) | the ground: path and plants | the **empty** room: floor and wall, complete behind the furniture |
| BG1 (canopy) | the hut, and the leaves hanging over the scene | furniture, rug, the black surround |
| BG1 under BG2, added by colour math | – | the window's glow |

So nearly nothing has to be cut out or painted in. Room `0x51` proves the hut's shell is a template: across its nine
huts BG2 differs in the window cells only.

## 2. The projection

The game draws a point at east `x`, height `y`, south `z` at picture pixel **`(x, z - y)`**: the ground is not
shortened, and height goes straight up the picture at full size. Two things follow:

- **No UV maps.** A surface only needs a shape; its texture coordinate is that formula.
- **A free check.** Drawn through the same formula, a model must give the game's picture back. `0x33` does for 99.9 % of
  its pixels, `0x34` for 94.7 % (the rest: wall ends replaced on purpose, thin leaves and rims).

The formula is a choice that fits the art, not a fact read from the engine.

## 3. The camera

Fixed, with the game's framing. The game's projection is exactly a camera looking down at 45° from infinitely far away,
with the picture stretched so ground and height keep their full size. `vanillaCamera` is that camera brought closer:
`--depth 600` places it 600 map pixels away. Closer means more depth and more distortion. What stands high comes nearer
and grows, and when the view moves it slides over what is low.

Because the camera never turns, the backs of things are never seen, and nobody has to invent them.

## 4. Taking a room apart (`scene.mts`)

Canopy cells that touch and share a palette form one part. Its kind follows from the room's own data:

| Test, in order | Kind |
|---|---|
| touches the map's border | `mask`: the black surround indoors, the leaves outdoors |
| BG1 priority clear and BG2 priority set on every cell | `light` |
| any cell blocks walking | `standing` |
| otherwise | `flat`: painted on the floor (a rug) |

Known limits: two touching things of one palette merge into one, and furniture drawn in BG2 is not found.

## 5. Indoors (`mesh.mts`)

- **Floor and wall:** per pixel column of BG2, the first and last wall colour give the wall's top and foot, the last
  floor colour the front edge. The wall measures 76 px, 4.8 tiles. It goes all the way round but is visible from inside
  only, so the near side is open.
- **Round things** (pot, bowl, stump table; the gourd was one until its feet and painted shadow, turned round, made a sack of it: it is an upright drawing with a gentle bulge now, [props.md](props.md)): the outline gives the radius at every height. `profiles.mts` adds
  how flat the circles are drawn and whether the top is a surface, **per tile graphic**, so one entry serves every room.
  The four things of this hut occur in at least 13 of the 127 rooms.
- **Everything else stays 2D:** a thing without an entry is a flat card standing on its lowest row, like the characters.

## 6. Outdoors (`outdoor.mts`)

Every surface is the picture itself, lifted: a pixel raised by `h` moves along the line of sight, so the game's own
camera cannot tell the difference, whatever the heights are.

- **Low ground** is where the Boy can stand (collision, to the pixel) plus what has the path's mud colours.
- **The green around it rises**: a bank of 26 px over 42 px, then a slow climb. The corner where they meet is darkened on
  both sides and the crest is lit, which makes the step readable as "no way through" (the prototype still draws a crease on
  the bank's side only, which reads as a raised path). A bank never climbs faster than one pixel per pixel, or the picture would fold over itself.
- **The canopy** is a sheet 44 px up, higher away from the clearing, so its edge hangs into view. It darkens the ground
  below it.
- **The hut** in the game is a cylinder with a cone: [huts.md](huts.md). In the prototype it is a drum with a straw bowl on top, straw hanging from the eaves. Its few measurements are in
  `profiles.mts`; the roof's curve comes from its outline. The doorway is a real hole: the artist left it transparent.
- **Behind the hut** the ground was never drawn. The nearest mud fills it.

## 7. Changing tiles

The model is built from the tile grid, so a changed tile is a rebuilt model. `--open 0,1,2` applies object states as the
engine does: the opened gourds and the pot get another shape. A full rebuild of `0x34` took about 30 ms in unoptimised
TypeScript: fine for an event, too slow for every frame. Rebuilding only changed parts is the obvious step.
Palette cycles and tile animation change the texture, not the shape.

## 8. How hard are the other rooms?

| Kind | Rooms | Why |
|---|---|---|
| Same as here | `0x51` nine huts | same shell and furniture; needs splitting into nine |
| Easy | `0x0C` Nobilia inn | rectangular rooms, flat back wall, windows built the same way |
| Probably close to `0x33` | jungle rooms | ground and canopy split the same way; not tried |
| Medium | `0x58` pyramid boss room, `0x63` trailers | side walls drawn at an angle, walls and floor share a layer |
| Hard | villages, cliffs, bridges | many buildings; real ground heights, which the game does not store |

**Collision is a footprint, not a height map.** 105 of 127 rooms use one collision plane, and a plane says what connects,
not how high it is.

## 9. In the game

The mod [3D maps](../mods/maps3d.md) (off by default) draws the same shapes in the running game; snesrecomp needed no change.
What a live room needs, and where it comes from:

| Need | Source |
|---|---|
| The live room | WRAM `$7F:0000`: the grid of metatile ids, each an offset in bank `$7F` to its BG1, BG2 and collision word (every cell of `0x33` and `0x34` equals the ROM decode) |
| Pixels, colours | VRAM and CGRAM, every frame |
| What a thing is | a hash of its 16x16 tile in VRAM; the running game has no ROM graphic number at hand |
| Characters | OAM for the dots, the entities for the place they stand on |
| HUD, dialogue | BG3's dots, copied from the finished picture |
| Drawing | our own rasteriser (`src/soe_maps3d_raster.c`): `host_mesh.h` wants a new immutable mesh whenever a texture changes, and here the textures change with every fade |
| Showing it | the field, and the host's `present_frame` for more dots than the game has |

Rooms without a profile get the general shape ([world.md](world.md)); Mode 7 and menu pages fall back to the normal picture.

## 10. How others do it

- **3dSen** (NES) supports [over 100 games](https://80.lv/articles/play-your-favorite-nes-games-in-3d-with-this-emulator)
  and calls its support [hand-tuned](https://geod.itch.io/3dsenpc). We found no description of how it maps tiles to shapes.
- **A top-down look in real 3D:** a
  [developer article](https://gamedeveloper.com/programming/adding-some-perspective-to-your-unity-2d-game-) keeps "up"
  pointing up the screen with a camera matrix, the same idea as §3.
- **The Zelda recomp video** that prompted this: we found no code or write-up, so nothing here relies on it.
