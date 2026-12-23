# 3D maps: bugs found by testing

Written by the persona `map-3d-tester` (`.agents/agents/map-3d-tester.md`), room by room. Whoever repairs one moves it to *Repaired* with the commit.
Pictures lie on the tester's machine in `out/renderer/lab/lab-tester/<sheet>.png`: they hold the game's art and stay out of git.

**Severity:** **A** one misreads the room (cannot tell where to walk, a person cut or hidden, a hole) · **B** a player notices it at once ·
**C** only seen when looked for.

An entry:

```
### <number>. <what is wrong, in one line>  (A|B|C)
- **Where:** 0x3B at 440,430 (stand there); also 0x25 at ...
- **2D shows / 3D shows:** ...
- **Proof:** grid says ...; light off: still there; sheet 3b
- **Likely cause:** general rule | line in rough.inc | description | light | water, and why
```

## Open

### 1. Sides of cliffs that 2D never shows are filled with flat dark blocks, with a sawtooth foot  (A)
- **Where:** `0x59` at 130,480 and 250,530 (north and east of the western massif), 270,560, 390,380 to 440,470 (plateau), 520,280 to 540,340 (rubble below the pillar), 660,130 to 690,230, 230,990, 330,570; stand at 448,560, 544,424, 272,736, 768,210; `0x67` at 170,85 to 190,150, 300,90, 460,40, 600,120 (stand at 168,84, 460,292, 600,172); `0x07` at 540,480 to 590,520 (stand at 472,496) and 390,300; `0x69` at 200,620, 440,600, 560,720 (stand at 200,596, 624,720)
- **2D shows / 3D shows:** a clean rock edge on sand / dark green-black bands as wide as a person, stepped by 8 px, along every edge that faces away, black patches on flat plateaus; they read as holes and shadows
- **Proof:** light off: still there, so it is paint, not shadow; sheets 59-a-p, 59-o-p
- **Likely cause:** terrace cliffs of equal height get a side the drawing does not hold, and the fill has one dark colour and ends cell by cell. Rock of the same palette would do

### 2. Dark rectangles and bars lie on flat ground or rock  (B)
- **Where:** `0x25` at 718,251, 685,205, 671,226, 738,245 (path north of the great flower bed), 553,360 (bar beside the palm), 440,320 (east of the hut); `0x36` at 265,286 (stone floor); `0x5B` at 473 to 700,112 (two long bars over rock and leaves), 730 to 800,530 to 560 (row of teeth on the south-eastern rock), 670,600 (wedge)
- **2D shows / 3D shows:** plain ground / dark boxes with straight edges
- **Proof:** light off: still there; sheets 25-o-p, 25-c, 36-a-p, 5b-b-p-2, 5b-a-p-2, z1
- **Likely cause:** a single cell or row stands lower or higher than its neighbours, and the step's side is filled dark, as in bug 1

### 3. A palm's crown is torn from its trunk and smeared  (B)
- **Where:** `0x25` at 658,572 (stand at 816,652 or 700,560)
- **2D shows / 3D shows:** crown on a trunk / the crown leans to the left as a stretched sheet, a second rag of it hangs over the bush below; from other places the same palm is whole
- **Proof:** grid: crown cells hang between two levels; sheets 25-p-2, 25-g-p, 25-c
- **Likely cause:** canopy pulled over the terrace's step: crown and trunk take their height from different grounds

### 4. A person beside a cliff is cut to a thin strip  (A)
- **Where:** `0x25` woman at 439,457 (stand at 252,508)
- **2D shows / 3D shows:** the whole woman / a strip 4 px wide
- **Proof:** seen at frames 130 and 134; sheets 25-b-p, 25-x-p. The Boy at 444 to 456,456 is whole when the camera is over him, so it needs the side view
- **Likely cause:** the rising cliff cell she touches hides her from the west; her sprite should win against the cell she stands in

### 5. The hollow behind a hut is painted in slabs  (C)
- **Where:** `0x25` at 644,270 and 540,560 (stand at 700,200 and 700,560)
- **2D shows / 3D shows:** the hut covers it / once the hut stands lower on the screen, upright dark slabs with squares of ground between them
- **Proof:** light off: still there; sheet 25-o-p
- **Likely cause:** what lies behind the taken-out hut is filled tile by tile

### 6. Standing flowers leave stripes above or behind them, some are only stripes  (B)
- **Where:** `0x25` 705,250 (orange flower, only stripes left); `0x36` 170,350 and 120,340; `0x38` 487,745, 270,880; `0x5B` 437,408 (dark square behind the flower)
- **2D shows / 3D shows:** flower in the leaves / upright purple or dark lines from the petals upwards
- **Proof:** sheets z1, 25-c; same with light off
- **Likely cause:** the bed under a cut-out flower is filled by pulling colours down from the row above, petal colours included

### 7. Low leaves at the southern edge are pulled into long diagonal smears  (B)
- **Where:** `0x36` 80,320 and 240,340 (stand at 184,256)
- **2D shows / 3D shows:** separate leaves / leaf dots stretched three to five times, slanting
- **Proof:** sheets 36-a-p, z1
- **Likely cause:** the edge of the bed falls to the ground within one cell and one sheet spans it

### 8. A cold fire pit smokes  (C)
- **Where:** `0x25` 384,497 (stand at 252,508)
- **2D shows / 3D shows:** grey ashes without a flame / a grey puff over it
- **Proof:** sheet 25-b-p
- **Likely cause:** the tile table takes the pit for a burning one

### 9. Dark leaves in the foreground cover things and people that 2D leaves free  (B)
- **Where:** `0x41` gourd at 492,519 gone from 632,444, the Dog at 268,520 more than half hidden from 288,520, the Boy at 224,236 half hidden; `0x05` crowns lean over the sand at 400,636
- **2D shows / 3D shows:** gourd, Dog and Boy mostly free / the canopy hides them
- **Proof:** sheets 41-b-p, 41-b-p-2
- **Likely cause:** the canopy floats, and through the camera it is moved by up to a tile against the floor. It should cover the floor that it covers in 2D

### 10. Withered plants with yellow blossoms burn like torches  (B)
- **Where:** `0x67` at 180,290 and 535,330, 440,340 (stand at 460,292, 520,524)
- **2D shows / 3D shows:** a grey swamp in even light / golden pools of light with hard shadow edges and no flame in them
- **Proof:** the log names lights at 183,291 and 532,330 where only plants stand; sheets 67-a-p, 67-a-p-2
- **Likely cause:** the search for flames takes the moving yellow blossom for fire

### 11. Autumn trees lose their form: crowns smear into slanting streaks, trunks lie down  (A)
- **Where:** `0x05` at 60,700, 430,640, 490,330, 640,640, 200,470 (stand at 392,800, 312,360, 212,604)
- **2D shows / 3D shows:** round crowns on upright trunks / long yellow streaks towards the camera's edge, trunks end in the leaves or lie flat
- **Proof:** sheets 05-a-p, 05-a-p-2, z2
- **Likely cause:** the crown is a sheet from the ground to its height within one tile; crown and trunk are no thing here

### 12. Grey see-through slabs hang beside tree crowns  (B)
- **Where:** `0x05` at 400,636 and 350,650 (stand at 212,604, 460,536)
- **2D shows / 3D shows:** sand / flat grey pieces with straight edges next to the crown
- **Proof:** sheets 05-a-p, 05-a-p-2, z2
- **Likely cause:** sand cells of the crown's outline were raised with it

### 13. One tuft of grass throws a shadow like a plank  (B)
- **Where:** `0x05` at 300,300, 370,790, 235,370, 100,540 and wherever tufts stand; `0x07` by the banks at 60,280 and 400,560
- **2D shows / 3D shows:** a tuft without shadow / a dark parallelogram up to 50 px long, away from the tuft, with corners
- **Proof:** sheets 05-a-p, z2
- **Likely cause:** light: the whole tile is the obstacle, as tall as a wall, not the tuft's dots

### 14. Black hollows in the crowns of bushes  (C)
- **Where:** `0x05` at 385,500, 560,630, 60,560 (stand at 460,536, 652,640)
- **2D shows / 3D shows:** even green / one dark tile in the middle of a bush
- **Proof:** sheet 05-a-p-2
- **Likely cause:** one tile of the bush keeps the ground's height, or is shaded by the tiles around it

### 15. Rock that one cannot walk on is torn into fans, spikes and slits  (B)
- **Where:** `0x07` at 330,290, 500,210 to 590,230, 400,260 to 440,400 (stand at 440,176, 320,324); `0x05` at 310,190 (stand at 368,92); `0x69` at 130,650 (stand at 200,596); `0x67` at 180,230, 420,420, 580,500 (thorns)
- **2D shows / 3D shows:** a rough rock face / stretched stones, black slits, thin spikes along the path
- **Proof:** sheets 07-a-p, 07-a-p-2, 05-a-p-2, 69-a-p-2, 67-a-p-2
- **Likely cause:** general rule: blocked ground gets its height tile by tile from the paint, and one sheet spans the steps. A line for cliffs as in 0x59 is missing

### 16. The rope over the river breaks at each bank  (B)
- **Where:** `0x07` along y 48 (stand at 140,48)
- **2D shows / 3D shows:** one straight rope from post to post / a zigzag: down to the ground on the bank, up at the rock, level over the water; the post's white cap lies beside the post
- **Proof:** sheets 07-a-p-2, z2
- **Likely cause:** the rope is drawn on whatever ground is below it. It should hang at the height of the posts

### 17. Foreign pieces float in the river  (B)
- **Where:** `0x07` a plain blue tile at 290,488 (stand at 108,500, 472,496); a strip with broken signs across the water at 230 to 290,30 (stand at 140,48)
- **2D shows / 3D shows:** nothing / a flat square, and a dark blue band with garbled marks
- **Proof:** sheets 07-a-p, z2
- **Likely cause:** water: tiles of a moving picture that are not taken for water keep their flat drawing, or show a graphic the game has not loaded

### 18. The river stands still like a pond  (C)
- **Where:** `0x07` whole river
- **2D shows / 3D shows:** bright current down the middle, running south / round glints without direction
- **Proof:** sheet 07-a-p against the room's picture; one frame only, movement not compared
- **Likely cause:** the painted current is swallowed by the calm water. Compare the owner's rule for calm seas: this is a river

### 19. The bridge's rail bends and its stones hang in the air  (C)
- **Where:** `0x07` at 200,490 and 440,490 (stand at 108,500, 472,496)
- **2D shows / 3D shows:** straight rail, stones on the ground / rail curved up in the middle, dark crumbs in the air at the broken end
- **Proof:** sheets 07-a-p, z2
- **Likely cause:** rail and rubble are lifted tile by tile

### 20. Leaf edges on slopes are torn off as square green pieces  (A)
- **Where:** `0x69` at 470,960 to 620,960, 340,1110, 250,1100, 420,1060, 580,960, 530,1010 (stand at 472,1040, 668,1068, 232,1084, 304,856)
- **2D shows / 3D shows:** a soft green edge along the path's bank / square tiles of leaves lie apart on the path, the bank's thin outline cut off
- **Proof:** sheets 69-a-p, 69-a-p-2
- **Likely cause:** BG1's rim tiles stay at another height than the bank they belong to. The room has cliffs and no terrace lines yet

### 21. A hut's wall ends in steps, and the next hut looks in  (B)
- **Where:** `0x51` upper corners at 25,45 and 225,45, the neighbour's wall at 280,60 (stand at 132,196)
- **2D shows / 3D shows:** a round wall, black beside it / the wall's top falls in blocks of 16 px, small ears stick out of the floor at both sides, a piece of the next hut floats at the right edge
- **Proof:** sheets 51-a-p, 51-a-p-2 (the state shows one of the nine huts only)
- **Likely cause:** the wall's outline follows tiles; the huts of one map are drawn although 2D shows black there. 0x34 does it right

### 22. The wall behind a lit window splits along a hard upright line  (C)
- **Where:** `0x51` at 138,30, also a black scratch on the wall at 150,55
- **2D shows / 3D shows:** even wall / lit yellow to the left of the window, dark to its right
- **Proof:** sheet 51-a-p
- **Likely cause:** light: the fire's shadow of the window sill or of a wall tile

## Repaired

| Bug | Commit |
|---|---|

## Rooms tested

| Room | Program of | Result |
|---|---|---|
| `0x25` | 2026-12-23 23:44 | bugs 2 3 4 5 6 8 |
| `0x59` | 2026-12-23 23:44 | bug 1; the black wedge at 330,760 is known in terraces.md |
| `0x5B` | 2026-12-23 23:44 | bugs 2 6; western jungle and beach clean |
| `0x38` | 2026-12-23 23:44 | bug 6; else clean |
| `0x36` | 2026-12-23 23:44 | bugs 2 6 7; well and floor good |
| `0x41` | 2026-12-23 23:44 | bug 9 |
| `0x05` | 2026-12-23 23:44 | bugs 11 12 13 14 15 |
| `0x07` | 2026-12-23 23:44 | bugs 1 13 15 16 17 18 19 |
| `0x69` | 2026-12-23 23:44 | bugs 1 15 20; the temple in the north not yet looked at |
| `0x67` | 2026-12-23 23:44 | bugs 1 10 15 |
| `0x51` | 2026-12-23 23:44 | bugs 21 22; one hut of nine seen |
| `0x34` | 2026-12-23 23:44 | clean |
