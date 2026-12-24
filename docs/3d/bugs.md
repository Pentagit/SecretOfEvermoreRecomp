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

### 2. Dark rectangles and bars lie on flat ground or rock  (B)
- **Where:** `0x25` at 553,360 (bar beside the palm), 440,320 (east of the hut); `0x36` at 265,286 (stone floor; its hump is the column 256,272 to 284, one node wide and 96 high); `0x5B` at 473 to 700,112 (two long bars over rock and leaves), 730 to 800,530 to 560 (row of teeth on the south-eastern rock), 670,600 (wedge); `0x18` edges of the great web floor and the bridge south of it at 130,470 and 210,470 (stand at 148,428); `0x2D` beside the tops of the wall pillars at 373,342, 532,402 and 620,407 (stand at 560,352); `0x0D` dark rectangles on the flagstones at 480,390 and 512,395 (first view)
- **2D shows / 3D shows:** plain ground / dark boxes with straight edges
- **Proof:** light off: still there; sheets 25-o-p, 25-c, 36-a-p, 5b-b-p-2, 5b-a-p-2, z1
- **Likely cause:** a single cell or row stands lower or higher than its neighbours, and the step's side is filled dark, as in bug 1

### 3. A palm's crown is torn from its trunk and smeared  (B)
- **Where:** `0x25` at 658,572 (stand at 816,652 or 700,560)
- **2D shows / 3D shows:** crown on a trunk / the crown leans to the left as a stretched sheet, a second rag of it hangs over the bush below; from other places the same palm is whole
- **Proof:** grid: crown cells hang between two levels; sheets 25-p-2, 25-g-p, 25-c
- **Likely cause:** canopy pulled over the terrace's step: crown and trunk take their height from different grounds

### 4. A person beside a cliff is cut to a thin strip  (A)
- **Where:** `0x25` woman at 439,457 (stand at 252,508); `0x23` the Boy at 300,500 beside the block to his right: a strip of him is left; a foe at 111,460 (stand at 176,548); `0x19` the Boy at 400,624 beside a hedge: half of him is left; `0x2A` the Boy at 576,548 beside a pillar
- **2D shows / 3D shows:** the whole woman / a strip 4 px wide
- **Proof:** seen at frames 130 and 134; sheets 25-b-p, 25-x-p. The Boy at 444 to 456,456 is whole when the camera is over him, so it needs the side view
- **Likely cause:** the rising cliff cell she touches hides her from the west; her sprite should win against the cell she stands in

### 5. The hollow behind a hut is painted in slabs  (C)
- **Where:** `0x25` at 644,270 and 540,560 (stand at 700,200 and 700,560)
- **2D shows / 3D shows:** the hut covers it / once the hut stands lower on the screen, upright dark slabs with squares of ground between them
- **Proof:** light off: still there; sheet 25-o-p
- **Likely cause:** what lies behind the taken-out hut is filled tile by tile

### 6. Standing flowers leave stripes above or behind them, some are only stripes  (B)
- **Where:** `0x36` 170,350 and 120,340; `0x38` 487,745, 270,880; `0x5B` 437,408 (dark square behind the flower); `0x4F` blue flowers 290,300 and 120,330, 270,330 (stand at 276,340, 448,368): only thin stalks, beside one an upright slab of sand that lights up in the lamp; `0x4F` all five blue flowers, the ground under the one at 290,310 rises to 16
- **2D shows / 3D shows:** flower in the leaves / upright purple or dark lines from the petals upwards
- **Proof:** sheets z1, 25-c; same with light off
- **Likely cause:** the bed under a cut-out flower is filled by pulling colours down from the row above, petal colours included

### 7. Low leaves at the southern edge are pulled into long diagonal smears  (B)
- **Where:** `0x36` 80,320 and 240,340 (stand at 184,256); `0x36` 300 to 360,330 (stand at 184,356)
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

### 12. Grey see-through slabs hang beside tree crowns  (B)
- **Where:** `0x05` at 400,636 and 350,650 (stand at 212,604, 460,536); `0x04` at 235,350, 290,360, 310,190 (sand and paving stones lifted among the leaves); `0x2F` sand lifted over the crowns at 935,400, 879,778, 304,600, 470,770 (stand at 852,296, 824,740, 236,568, 332,760)
- **2D shows / 3D shows:** sand / flat grey pieces with straight edges next to the crown
- **Proof:** sheets 05-a-p, 05-a-p-2, z2
- **Likely cause:** sand cells of the crown's outline were raised with it

### 13. One tuft of grass throws a shadow like a plank  (B)
- **Where:** `0x05` at 300,300, 370,790, 235,370, 100,540 and wherever tufts stand; `0x07` by the banks at 60,280 and 400,560; `0x06` trees throw black planks 60 to 120 px long with corners, at 400,1130, 1200,880, 100,900, 60,960; `0x01` steps of 8 px under the swamp plants at 73,455; `0x08` the tree at 660,848: its round crown throws a four-cornered shadow; `0x1C` trees at 290,240 and 1010,150: a shadow with corners, wider than the crown; `0x2B` at 565,440 (stand at 524,408): the broken column's shadow lies on the sand in two loose pieces; `0x2F` bridges, cages, carts and every tuft: steps of 8 px, e.g. 530,470, 850,690 (stand at 632,668, 824,740); `0x35` the stool at 812,205 (stand at 900,192): its shadow has two bright bars
- **2D shows / 3D shows:** a tuft without shadow / a dark parallelogram up to 50 px long, away from the tuft, with corners
- **Proof:** sheets 05-a-p, z2
- **Likely cause:** light: the whole tile is the obstacle, as tall as a wall, not the tuft's dots

### 14. Black hollows in the crowns of bushes  (C)
- **Where:** `0x05` at 385,500, 560,630, 60,560 (stand at 460,536, 652,640)
- **2D shows / 3D shows:** even green / one dark tile in the middle of a bush
- **Proof:** sheet 05-a-p-2
- **Likely cause:** one tile of the bush keeps the ground's height, or is shaded by the tiles around it

### 15. Rock that one cannot walk on is torn into fans, spikes and slits  (B)
- **Where:** `0x05` at 310,190 (stand at 368,92); `0x67` at 180,230, 420,420, 580,500 (thorns); `0x04` upright streaks in the cliff at 190,60 and 270,60; `0x27` the rims of all pits: 330,300 to 400,250, 540,330 to 650,300 (stand at 188,504, 400,252, 536,644): cut into squares, brown splinters stand up from them; leaves at the west border become blades; `0x13` slope below the terrace at 279,191 and right of the pipe at 324,131 (stand at 168,196, 244,80, 200,300); `0x30` rock at 372,318 (stand at 280,250): stretched, with black holes; `0x35` one black slit in the wall at 285,135 (stand at 200,212, 240,150); `0x76` eastern rock 690 to 750,620 to 760 (stand at 684,704): black wedges to the south and east; `0x74` rock 70 to 160,570 to 700, 250,600 (stand at 352,740, 100,560): black holes at the path's edge, stones stretched; `0x75` the wall beside all sideways stairs, 200 to 330,130 to 240 (stand at 148,148, 288,240): bricks pulled into a fan; `0x7A` rock in the east 200 to 272,20 to 330 (stand at 136,124, 120,224): black holes, a slab like a wing; `0x40` cliffs 128 to 170 and 250 to 352,440 to 500 (stand at 164,404), 270 to 350,480 to 560 with a loose green strip at 265,505 (stand at 200,580); `0x4F` edge of the lower ground 300 to 430,170 to 190 (stand at 308,60): saw teeth; ledge beside the urns 480,400; `0x5A` eastern side of the upper cliff 60 to 95,30 to 110 (stand at 104,164): a fringe of teeth; `0x64` cave walls 0 to 60,40 to 200 and 280 to 336,40 to 200 (stand at 164,200); `0x6B` rocks on both sides of the path 60 to 110,240 to 500 and 180 to 260,280 to 500 (stand at 156,468, 176,244): fans, black slits at 200,350 and 70,350; `0x4F` the near edge of the ravine 196 to 448,130 to 190 (stand at 308,60): only the far edge has `kRoughEdge` lines; `0x6B` 200 to 250,330 to 440, 60 to 100,510 to 544, 200 to 260,480 to 544 and the block 184 to 230,290 to 330 (stand at 124,408, 96,520, 184,352): no line for its rock
- **2D shows / 3D shows:** a rough rock face / stretched stones, black slits, thin spikes along the path
- **Proof:** sheets 07-a-p, 07-a-p-2, 05-a-p-2, 69-a-p-2, 67-a-p-2
- **Likely cause:** general rule: blocked ground gets its height tile by tile from the paint, and one sheet spans the steps. A line for cliffs as in 0x59 is missing

### 16. The rope over the river breaks at each bank  (B)
- **Where:** `0x37` nearly every rope and pole of the scaffold: 340,1260, 90,1260 (stand at 272,1196), 420,1420 (stand at 444,1472), 632,1200 (stand at 632,1084), 745,250 (stand at 668,272): kinks wherever a platform, a wall or the sky changes height; `0x4E` lines with laundry at 180,1020, 330,1020, 250,1140 (stand at 332,1088)
- **2D shows / 3D shows:** one straight rope from post to post / a zigzag: down to the ground on the bank, up at the rock, level over the water; the post's white cap lies beside the post
- **Proof:** sheets 07-a-p-2, z2
- **Likely cause:** the rope is drawn on whatever ground is below it. It should hang at the height of the posts: `kRoughPost` ([terraces.md](../renderer/terraces.md)) did that in `0x07`

### 17. Foreign pieces float in the river  (B)
- **Where:** `0x07` a strip with broken signs across the water at 230 to 290,30 (stand at 140,48); `0x04` a plain blue bar across the bay at 0,390 (stand at 52,292); `0x06` flat blue squares at 1187,822 and 710,900 where the river leaves the leaves; `0x2F` a plain blue tile at the eastern shore, 710,255 (stand at 680,228); `0x40` a dark blue bar down the river at 350,200 to 420 (stand at 244,256, 164,404)
- **2D shows / 3D shows:** nothing / a flat square, and a dark blue band with garbled marks
- **Proof:** sheets 07-a-p, z2
- **Likely cause:** water: tiles of a moving picture that are not taken for water keep their flat drawing, or show a graphic the game has not loaded

### 18. The river stands still like a pond  (C)
- **Where:** `0x07` whole river; `0x2F` whole river
- **2D shows / 3D shows:** bright current down the middle, running south / round glints without direction
- **Proof:** sheet 07-a-p against the room's picture; one frame only, movement not compared
- **Likely cause:** the painted current is swallowed by the calm water. Compare the owner's rule for calm seas: this is a river

### 19. The bridge's rail bends and its stones hang in the air  (C)
- **Where:** `0x13` beams under the stone bridge at 161,86 (stand at 168,196, 116,92): straight timber looks like bent branches, the parapet curls up at its right end
- **2D shows / 3D shows:** straight rail, stones on the ground / rail curved up in the middle, dark crumbs in the air at the broken end
- **Proof:** sheets 07-a-p, z2
- **Likely cause:** rail and rubble are lifted tile by tile

### 20. Leaf edges on slopes are torn off as square green pieces  (A)
- **Where:** `0x13` grass at the terrace's edge at 279,170 (stand at 168,196)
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

### 23. The balcony's rail is pulled into a fan of lines  (B)
- **Where:** `0x02` at 200,420 and 390,420, `0x03` at 75,420 and 260,420 (stand at 128,552 or let the camera rest on the front); `0x2D` stair rail at 980,1214 (stand at 944,1132): pulled out into a slanting board, and the wall of posts at 1500,1200 to 1500,1370 (stand at 1464,1312, frame 420): the stone between the posts leans over the floor like planks, sheet 2d-c; `0x6F` stone rail beside the steps at 88 and 392,130 to 240 (stand at 76,136): bends like a branch; `0x77` banisters 192 and 288,190 to 290 (stand at 240,150); `0x78` all slanting rails: 150 and 350,400 to 480 (stand at 188,468), 224 and 272,500 to 600; `0x7B` the slanting parapets 60 to 130,560 to 660 (stand at 308,592), 1550,400 (stand at 1496,440); `0x7C` 1540,500 to 640 (stand at 1500,560)
- **2D shows / 3D shows:** a straight rail on both sides of the crouching statue / dark lines run together to a point
- **Proof:** sheets 02-a-p, 03-a-p-2
- **Likely cause:** the rail is drawn on the slanted sheet between balcony and front

### 24. A gable is drawn on the statue's plinth, and scraps hang beside the house  (C)
- **Where:** `0x02` plinth at 288,450, scraps at 470,410 (stand at 120,112)
- **2D shows / 3D shows:** a plain plinth, black beside the house / a dark angle across the plinth; a pale slanting beam and pieces of wall in the wide picture's right margin
- **Proof:** sheet 02-a-p
- **Likely cause:** plinth: two faces take one drawing; margin: 3D shows what 2D cuts off, and there the front is not described

### 25. The entrance in the pyramid's flank is warped  (B)
- **Where:** `0x06` at 710,440 (stand at 848,364)
- **2D shows / 3D shows:** a square opening framed by straight bands of signs / the lower band curls up and sideways
- **Proof:** sheet 06-a-p
- **Likely cause:** the band lies on the ramp of the opening tile by tile

### 26. A tree at the edge of the pit turns into rock and black pieces  (B)
- **Where:** `0x06` at 1237,1007 (stand at 1180,932)
- **2D shows / 3D shows:** a full crown in front of the pit / half a crown, the rest is the pit's wall drawn once more, with black corners
- **Proof:** sheet 06-a-p-2
- **Likely cause:** the pit's line in rough.inc takes the crown's tiles for its wall

### 27. A square dark base under a round well  (C)
- **Where:** `0x04` at 125,110
- **2D shows / 3D shows:** a round well, round shadow / corners of a dark square show under it
- **Proof:** sheet 04-a-p
- **Likely cause:** light or footprint taken tile by tile; the owner wants wells as cylinders

### 28. A wall in shadow gets a ragged brown hole  (B)
- **Where:** `0x08` right wall at 690,560 (stand at 624,620); `0x0A` the western gate 16 to 48,560 to 700 (stand at 26,610): the ground beside it lies 90 too high; `0x08` the Boy at 742,470 loses his legs in the rock beside the gate
- **2D shows / 3D shows:** a smooth shaded wall with a small opening / a torn brown-black patch two tiles wide
- **Proof:** sheet 08-a-p-2; progress.md names the ragged edges
- **Likely cause:** the opening's floor and the wall's side are both guessed from dark paint

### 29. Bright water ends at a straight line  (C)
- **Where:** `0x08` canal at 250,700 (stand at 220,808), 560,650 (stand at 492,796); `0x55` the lamps' gold on the canal is cut at upright lines, 500,1000 (stand at 352,1080) and 1080 to 1130,1000 (stand at 1100,1104)
- **2D shows / 3D shows:** one even dark canal / glittering water next to dull tiled water, a hard upright border between them
- **Proof:** sheet 08-a-p
- **Likely cause:** water: the mirrored strip under the wall and the free water have different brightness

### 31. Traders under awnings are nearly black  (C)
- **Where:** `0x0A` all stalls, 330,340, 200,540, 640,900; `0x3B` Boy, Dog and foes everywhere (stand at 408,332, 928,616): duller than in 2D in the middle of glowing lava
- **2D shows / 3D shows:** traders are the brightest thing in the stall / faces hardly seen
- **Proof:** sheets 0a-a-p, 0a-a-p-2
- **Likely cause:** light: full shade of the awning on a person. A floor for people's brightness would keep them readable

### 32. Stacked barrels and crates lean and buckle  (C)
- **Where:** `0x0C` barrels at the windows' wall (views from the inn's middle and right part); `0x32` the two crates on top of the fence at 280,48 (stand at 132,160): only slanting streaks are left; `0x7B` crates at 370,650 (stand at 308,592); `0x4E` broken baskets 100,1000 and 300,160 (stand at 92,924, 216,116); `0x68` pyramid of barrels 690 to 750,370 to 430 (stand at 720,368): pulled out to three times its depth, only the lowest row is round; heap 500 to 560,570 to 640 (stand at 680,540) leans
- **2D shows / 3D shows:** upright stacks / the topmost barrel leans off its stack, crates have bent edges
- **Proof:** sheet 0c-a-p
- **Likely cause:** the stack spans several heights and is drawn as one sheet over them

### 34. A wall candle is drawn over an edge  (C)
- **Where:** `0x0D` green flame at the right wall; `0x0E` green flame at 75,298; `0x1A` torch at 489,99 (stand at 620,128): its glow is folded round a pillar's corner; `0x71` 730,1395 (stand at 790,1440); `0x72` 400,588 (stand at 332,640); `0x75` 184,85 (stand at 148,148); `0x78` 88 and 408,530 (stand at 248,576, 188,468): red scraps of brick float round it; `0x7D` 380,820 candlestick against the wall (stand at 300,850): cut in upright strips
- **2D shows / 3D shows:** a round glow with a flame / the glow is cut into a slanted square, a second scrap of it floats beside
- **Proof:** sheet 0d-a-p
- **Likely cause:** the glow's tiles lie on two sheets

### 35. The tops of metal walls wave, stairs bend at one side  (B)
- **Where:** `0x00` walls at 280,875 and 400,875 (stand at 448,812), stairs at 410,270 (stand at 344,188); `0x37` ladders at 300,1120 to 300,1240 (stand at 272,1196), 540,1130 (stand at 632,1084), 280,1700 (stand at 436,1728): every few steps bend up or down; `0x75` stairs 368 to 416,320 to 448 (stand at 388,300): steps rise to the right; the wall beside them, 424,340 to 440, hangs in slabs
- **2D shows / 3D shows:** straight edges / the wall's upper edge goes up and down in arcs, the right end of each step drops into grey streaks
- **Proof:** sheets 00-b-p, 00-b-p-2
- **Likely cause:** general rule: each tile of the top takes its own height. All other rooms of the space station should be looked at for the same

### 36. Table tops and thrones buckle at their back edge  (B)
- **Where:** `0x2F` benches at 320,465 and 224,592 (stand at 312,400, 236,568): the seat rises and falls under the bowls; `0x30` table tops at 975,520 and 975,580 swell like cushions, the counter at 770,520 waves (stand at 908,624); `0x6F` the white table 160 to 320,240 to 300 (stand at 240,300, 240,212, 120,280): cloth swells, black slots beside the southern plates, the eastern place lies on its side; the throne at 240,225 is a spike, a scratch of it lies on the carpet at 235,205; `0x78` the shelf with books 230 to 270,90 to 130 (stand at 376,200): swells; `0x63` table 625 to 675,190 to 230 (stand at 596,232)
- **2D shows / 3D shows:** a straight table, a throne behind it / the far edge of the table rises in waves like cloth, the throne is doubled and slants, chair backs have kinks
- **Proof:** sheet 0e-a-p
- **Likely cause:** the table meets things behind it; each tile takes its own height and one sheet spans them. A table needs one flat lid

### 37. Floor candlesticks bend where the floor ends  (C)
- **Where:** `0x0E` at 165,390, 200,390, 400,390 (stand at 300,392); `0x2F` awning posts at 245,300 and 385,280 (stand at 312,400): kinks like twigs; `0x30` hammock post at 295,250 (stand at 280,250): upper half bent aside; `0x6F` 72,350, 136 and 168,385, 312 and 344,385 (stand at 240,420); `0x77` 144 and 336,128 to 190 (stand at 240,150): the arm with the flames is turned to the stand; `0x78` 200 and 296,624 (stand at 248,576), 200 and 296,280 (stand at 376,200): flames in slanting slats
- **2D shows / 3D shows:** a straight stand / the foot is bent sideways onto the black wall
- **Proof:** sheet 0e-a-p
- **Likely cause:** the stand's lowest tile lies on the wall's top

### 40. Furniture in the foreground is crushed  (B)
- **Where:** `0x14` desk and globe (its pipes are repaired) at the lower edge, 115,475 to 330,530 (stand at 348,400)
- **2D shows / 3D shows:** upright desk, shelves and round pipes / desks fold, the pipes break off, parts of shelves hang in the dark
- **Proof:** sheets 14-a-p, 11-a-p; named in progress.md for 0x14
- **Likely cause:** things before the southern wall take the wall's heights

### 41. Two black holes in the pavement before the fence  (B)
- **Where:** `0x0B` at 916,547 and 1010,547 (stand at 992,436); `0x54` behind the bushes at the southern edge 470,690 and 540,700 (stand at 500,650, 384,630)
- **2D shows / 3D shows:** even stones, the fence below / two black squares with a spike in them
- **Proof:** sheet 0b-a-p-2
- **Likely cause:** the fence's posts are cut out with the tile behind them and nothing is filled in

### 44. Thick foreground pillars buckle and swell  (B)
- **Where:** `0x27` the stone needles at 262,140, 520,170 and 390,300 (stand at 400,252, 224,188): waist and bulge; `0x24` wall corner at 851,1037 (stand at 892,992): the straight wall swells to a sail; `0x2D` green columns at 368,500, 416,500, 880,900, 928,900 (stand at 560,352, 908,960): a knee above the foot; their heads in the southern walls at 448,440, 528,440, 768,440, 368,1240, 528,1240 (stand at 560,352, 504,1352) are pulled into long planks; `0x30` walls beside the way out, 920,650, and at 725,560 (stand at 908,624) swell to boards; `0x37` pillars and gilded posts at 485,1740, 520,1740 (stand at 436,1728), 485,1590, 530,1590 (stand at 604,1580), 800,1330 (stand at 744,1340), the crate tower at 720,1070 (stand at 632,1084): bent, the masonry between them curves like a slide; `0x6E` the great pillar in the hall 336 to 400,680 to 790 (stand at 380,810): torn into four pieces, holes between them; `0x74` wooden columns 180 to 300,60 to 230 and 400 to 470,100 to 200 (stand at 350,150), 80 to 140,560 to 700 (stand at 100,560): melt and curve outwards; `0x77` bundles of columns at 40 and 440,100 to 330; `0x4A` the pipes along both side walls, 0 to 60 and 270 to 320,180 to 430 (stand at 160,264, 272,252): swell into round shields, the lower corners at 30,400 are stretched; `0x5E` pillars beside the side stairs, 40,390 and 310,390 (stand at 172,472), and beside the carpet 70,190 (stand at 160,216)
- **2D shows / 3D shows:** straight bundles / the shaft bends at each ring and stands on a bulge
- **Proof:** sheets 1a-a-p, 1a-a-p-2
- **Likely cause:** as bug 33: one pillar, many heights

### 47. The announcer's head floats above his body  (A)
- **Where:** `0x1D` the man on the drum
- **2D shows / 3D shows:** one figure / head, then a hand's breadth of burning wall, then the body
- **Proof:** sheet 1d-a-p
- **Likely cause:** a sprite cut along the wall's upper edge: its two parts take different depths

### 48. Sand beyond the room's border has a row of black holes  (B)
- **Where:** `0x1B` at 0 to 25,540 to 680 (stand at 116,696, 156,428)
- **2D shows / 3D shows:** plain black outside the room / sand goes on, with a ladder of black quads in it
- **Proof:** sheet 1b-a-p
- **Likely cause:** the ground continued past the border has empty tiles

### 49. A stone post by the stalls and a capital are warped  (B)
- **Where:** `0x1C` post at 263,345 (stand at 276,244), capital at 911,202 (stand at 884,176); `0x2B` columns at 399,481, 655,481, 880,495 (stand at 252,324, 872,320, 524,408): the capital's top block becomes a beam several tiles long, the shaft gets a knee
- **2D shows / 3D shows:** square blocks / the post opens like a book, the capital has a long pointed side
- **Proof:** sheet 1c-a-p
- **Likely cause:** top and side of the block share one sheet

### 51. Things at the edge of a dungeon room are doubled or broken  (C)
- **Where:** `0x1E` the statue on the right seems to wear two hoods, the jar at the lower right corner is in pieces (stand at 168,212, 112,112)
- **2D shows / 3D shows:** one hood, a whole jar / see left
- **Proof:** sheet 1e-a-p
- **Likely cause:** the upper layer's part of the statue has another depth than its lower part

### 52. Pebbles round a stump rise like wings, ghosts of shadows lie on the sand  (B)
- **Where:** `0x1B` round 210,870 (stand at 144,968), 210,910 and 480,910 (stand at 380,964); `0x2F` stones round the fire at 330,365 (stand at 312,400) stand up as little blocks
- **2D shows / 3D shows:** scattered pebbles flat on the sand / they climb the air to both sides; grey smudges without an owner south of the stump
- **Proof:** sheet 1b-a-p-2
- **Likely cause:** pebbles belong to the stump's body and take its slope; they should lie on the floor. The smudges are its soft shadow

### 53. Free-standing brick wall becomes a leaning tower  (C)
- **Where:** `0x1C` at 768,440 (stand at 908,356)
- **2D shows / 3D shows:** a narrow wall running south / a tower with a smeared flank that throws a square shadow over the basin
- **Proof:** sheet 1c-a-p-2
- **Likely cause:** height by rule from the length of the painted wall top

### 56. The curtains beside the stained glass are folded into zigzags  (B)
- **Where:** `0x10` curtains at 22,150 and 367,150; `0x77` both stage curtains 112 and 368,80 to 190 (stand at 240,150): cut in the middle, the lower half turned like an open door
- **2D shows / 3D shows:** straight hanging cloth / its edge jumps in and out
- **Proof:** sheet 10-a-p
- **Likely cause:** one sheet over several heights

### 57. The room ends in a dark seam and starts again behind it  (B)
- **Where:** `0x21` at 256,130 to 256,240 (stand at 116,216, 260,248): a dark line through the lake; `0x20` at 421,185 (stand at 316,184): the path appears a second time; `0x60` a second grey wall stands west of the cellar, about -40,100 (stand at 168,160, 200,235); `0x01` a dark upright bar along the western and eastern border, 0 and 528,300 to 460 (stand at 38,366, 490,366); `0x07` eastern border 592,500 (stand at 584,530); `0x22` 712,200: the wood of the next part ends in upright cut edges; `0x52` west of 0 and east of 256: a mirrored piece of the peak, then the map's other picture; the two should end at 256
- **2D shows / 3D shows:** black / the lake goes on, but a dark band marks the border
- **Proof:** sheets 21-a-p, 21-a-p-2, 20-a-p
- **Likely cause:** water: its depth or shore is taken as an edge at the room's border

### 58. Damage numbers are torn  (C)
- **Where:** `0x20` (stand at 176,204), `0x27` (stand at 188,504); `0x4A` (stand at 160,264, 160,380), upper halves cut off; `0x76` (stand at 484,776)
- **2D shows / 3D shows:** whole digits / halves of digits sit at different depths or sizes
- **Proof:** sheets 20-a-p, 27-a-p-2
- **Likely cause:** sprites in front of a slope; numbers should be drawn last, flat

### 60. A fire bed cuts off its own light along a straight line  (B)
- **Where:** `0x2E` embers at 96,120: dark from 128,135 to the south-east (stand at 108,152, 220,144); `0x2F` hearth at 332,330: light only to the south-west, square golden patches beside the ring (stand at 312,400, 192,372); `0x2E` a long shadow leaves the ember bed towards 200,200, nothing stands there that casts it (stand at 108,152)
- **2D shows / 3D shows:** even floor all round the fire / one wedge of light with a hard slanting edge, one or two lit squares in the dark beside the stones
- **Proof:** light off: gone; sheets 2e-a, 2e-o, 2f-c, 2f-o
- **Likely cause:** light: the ring's own cells stand in the way of the flame, which burns off the middle (grid: the cross is at the upper left of the bed). The owner wants it bright around a stove

### 61. Black, brown and yellow squares look out from behind a cave's southern rim  (B)
- **Where:** `0x2E` at 50,176, 83,196 (dark), 257,176, 222,200 (yellow) (stand at 108,152); `0x30` at 728,198, 703,215, 683,240, 565,245 (stand at 656,188), 236,649, 210,670 (stand at 120,636), 47,250, 74,273 (stand at 140,188)
- **2D shows / 3D shows:** floor up to the rock's outline / a stair of squares between floor and outline; in 0x2E some with yellow dots that belong to nothing
- **Proof:** light off: still there; sheets 2e-o, 3m-o; the lower layer alone in the room's picture has exactly these tiles there
- **Likely cause:** the rim on BG1 is lifted and moves away from the cells it covers in 2D. Lower tiles that the rim hides should take the floor's drawing

### 63. Pots of one drawing: beside rock they are pulled flat and long  (B)
- **Where:** `0x30` green pots at 755,128, 768,160 (stand at 656,188), 34,218, 545,218 (stand at 140,188, 656,188), 254,620, 34,665 (stand at 120,636), 160,140 (stand at 140,188: torn in two), 735,600 (stand at 908,624); the one at 80,540 is good
- **2D shows / 3D shows:** round pots, all alike / long slanting dishes, up to twice as wide as high
- **Proof:** light off: still there; grid: the lines of the rock run through them; sheets 30-a, 3m-o, 3m-g
- **Likely cause:** the green pot is painted on BG2 and not known as a thing, so it is ground that climbs with the rock. The brown pot beside it is known and stands well

### 64. Rings spread in the river where nobody touches it  (C)
- **Where:** `0x2F` at 602,488, 692,482, 640,411, 681,296 (stand at 632,540, 632,668, 468,376); `0x40` at 100,320 and 230,330 (stand at 244,256, 164,404); `0x4F` the whole southern shore (stand at 404,608): the pattern of rings is so strong that it draws the eye, the sea of the 2D picture is dark and calm; `0x68` the shore (stand at 636,716): hard rings like a fingerprint; `0x6D` pools in the north-west and north-east 70,300 and 340,300 (stand at 192,300)
- **2D shows / 3D shows:** steady current / rings like those of a falling stone, from both shores
- **Proof:** frames 130 and 300, from three places; no entity stands within 60 px of them in WRAM; sheets 2f-c, 2f-b, 2f-a
- **Likely cause:** water: a tile at the shore counts as a jet or as feet. Not found which

### 65. The sky is a hilly country, with shadows of ropes and towers on it  (B)
- **Where:** `0x37` everywhere beside the towers, e.g. 330,1150 to 360,1300 (stand at 272,1196), 620,1330 (stand at 744,1340), 750,230 (stand at 668,272); `0x52` the painted mountains and sky take the light of the lamps, half the picture lies in shadow (stand at 120,130); `0x52` sky 85 to 130,0 to 100 (stand at 120,130): the lamps draw a shaft with an upright edge on it and burn the mist white; painted sky should take no lamp
- **2D shows / 3D shows:** flat sky with small clouds / folds, hollows and dark bands; sharp shadows of poles and planks lie on the air
- **Proof:** grid: the sky is one red sheet with waves; the heights file has 0 to -31 at 290 to 450,1090 to 1234; light off: folds and shadows gone, the ropes over it stay bent; sheets 37-a, 37-b, 37-g, 37-o
- **Likely cause:** general rule: blocked ground gets a height from its paint. The sky needs one even level far below, or an upright wall behind, and should take no shadow

### 66. Edges of plank platforms are torn into black splinters  (B)
- **Where:** `0x37` at 216,1148, 301,1124 (stand at 272,1196), 843,1272, 560,1262 (stand at 744,1340), 700,650 (stand at 632,584), 290,500 (stand at 340,524)
- **2D shows / 3D shows:** boards with frayed ends / a few boards of the edge fall down or stick out as black spikes, a square of sky beside them
- **Proof:** light off: still there; sheets 37-c, 37-o
- **Likely cause:** the edge's tiles lie on BG1 over sky or wall and span the platform's height and the ground below it, one sheet a tile, as in bug 20

### 67. Tree tops at the foot of the towers are shredded, the sky looks through in squares  (B)
- **Where:** `0x37` at 632,1779, 640,1760, 785,1860 (stand at 756,1804), 630,1790 (stand at 668,1740)
- **2D shows / 3D shows:** a dark row of bushes / slanting shreds of leaves over the wall, pale squares between leaves and wood
- **Proof:** light off: still there; grid: the leaves count as canopy (green) over red ground; sheets 37-b, 37-o, 37-g
- **Likely cause:** leaves on BG1 are lifted and leave the cells they cover in 2D, where the lower layer has plain sky (compare bug 61)

### 70. The doorway in the dark wall is a bright plank  (B)
- **Where:** `0x3A` at 16 to 48,190 to 250 (stand at 56,164, 172,224)
- **2D shows / 3D shows:** a passage as dark as the wall / a pale upright strip like a board that leans on the wall; it does not look like a way out
- **Proof:** light off: the strip is as dark as its surroundings and reads as floor; grid: it is blue floor behind the raised wall; sheets 3a-a, 3n-o, 3n-g
- **Likely cause:** light: the wall shades everything before it, but the floor of the passage beyond it lies open to the light from above

**How the ghost shadows below were found (73 to 81):** the same place drawn with the lamps on, with them off, and without light; the difference is the lamps' light alone
(middle column of the sheets `s..` and `t..`), beside it the heights as the light sees them (`top`, right column). A *hump* is a spot of `top` that throws the shadow. Rows are picture
rows at the height of the floor one stands on. The lamp hangs 20 above the floor: whatever is higher throws a shadow to the end of the light, whatever is lower a short one.

### 78. An upright slab of sand or earth stands in the way, invisible until light falls on it  (B)
- **Where, humps:** `0x69` at 612 to 625,656 to 720 (stand at 600,690): the ground falls from 96 to 48 along one line
- **2D shows / 3D shows:** flat sand; an even ramp / a board of the ground's colour, 30 to 48 high, one side lit, the other black
- **Proof:** with the light off the one in `0x07` is a hair line, the one in `0x69` still a brown post; sheets s07, c1, d1. Both stand among the *Known faults* of terraces.md; with the lamps they are the worst spots of their rooms
- **Likely cause:** `0x07`: a corner of the rock's box covers sand. `0x69`: the ramp starts beside ground that is already 48 higher, without a painted cliff

### 79. Rubble that lies flat becomes a wall  (B)
- **Where, humps:** `0x07` the broken stones at the bridge's western end, 144 to 160,472 to 516 (10 to 25 high; stand at 200,480): all sand west of them is black; `0x05` four stones at 272 to 304,270 (54 high; stand at 290,350, 370,300): they rise on a black slit and throw a dark bar over the sand
- **2D shows / 3D shows:** loose stones on the ground / a rail with the shadow of a house wall
- **Proof:** lamps off: shadow gone, the slit in `0x05` stays; sheets t07, c4, d2
- **Likely cause:** loose stones take the height of the bridge's deck, or in `0x05` of the wall behind them. They should lie on the floor (compare bug 52)

### 85. Black, jagged holes in the temple's terraces  (B)
- **Where:** `0x69` 325,372 and 455,375 (stand at 416,372), a hole with a slanting floor at 435,700 (stand at 600,690)
- **2D shows / 3D shows:** the terrace's rim runs on, the cliff is whole / dark squares with corners bite into the rim, a pit opens in the cliff
- **Proof:** sheet c2; shape, not light: the ground there lies far below its neighbours (`low` under the floor's level)
- **Likely cause:** single cells that belong to no level keep the ground's height

### 88. A column's foot stands beside its shaft  (B)
- **Where:** `0x24` 792,1110 to 1170 (stand at 852,1140): the foot is about 20 px left of the shaft, inside the wall; `0x2D` 192,1370 (stand at 228,1340): a black slit between shaft and foot
- **2D shows / 3D shows:** one column / two pieces
- **Proof:** light off: still there; grid: foot and shaft are separate patches; sheets 24-z, 24-ox, 24-g, 2d-r2x
- **Likely cause:** foot and shaft get their height from different cells: the foot is on the floor's sheet, the shaft on the stone's front

### 89. The signpost at the chasm is broken, a black wedge lies beside it  (B)
- **Where:** `0x24` 984,780, the wedge at 1000,790 to 830 (stand at 800,800)
- **2D shows / 3D shows:** three signs on one upright post before plain floor / two signs side by side with splinters between them, a hole down to the wall
- **Proof:** light off: still there; grid: the signs are red wall pulled over a step; sheets 24-z, 24-ox, 24-g
- **Likely cause:** the hall begins at row 784 and cuts through the post: its upper part follows the general rule, its lower the hall's. One card would do

### 90. Black wedges along the foot and in the corners of side walls  (B)
- **State:** mostly repaired on 2026-12-24 (`Edges`, sides at equal depth). Left: `0x2D` 1504,1312 and 96,1340, where stone lies south of a floor
- **Where:** `0x24` 640,820 (stand at 672,900), 1008,1260 (stand at 852,1392), 336,350 (stand at 420,420); `0x2D` the whole eastern wall 1504,1220 to 1370 (stand at 1464,1312), 96,1290 to 1400 (stand at 228,1340), 176,420 (stand at 208,392); `0x29` 112,320 (stand at 212,276), 608,480 (stand at 480,548); `0x56` small black hole where walls meet, 545,260 (stand at 396,200); `0x0F` inside every archway of the northern and southern rooms, a black wedge beside the jamb (stand at 248,568, 772,584, 300,244); `0x2B` a black strip along the great eastern plinth 830,0 to 200 (stand at 988,144)
- **2D shows / 3D shows:** wall meets floor / a black triangle opens between them, in the east of `0x2D` as wide as a person; the dog stands half in it
- **Proof:** light off: still there; grid: no line inside; sheets 24-r3, 2d-r2x, 2d-gx, 29-ox
- **Likely cause:** the wall's side starts one cell beside the floor's end, or leans while the floor's edge is straight. The gap is never drawn

### 91. A balustrade and the back of a statue's niche fall into upright boards  (B)
- **Where:** `0x2D` niche 912 to 960,980 to 1090 (stand at 908,960), balustrade across the stairs 816 to 896,464 to 576 (stand at 928,440)
- **2D shows / 3D shows:** the statue in a narrow niche; a row of balusters under one rail / two thin dark boards that stick out in front of the block, the statue torn between them; three separate rows one behind the other: pieces of rail, feet on the floor, dark slabs
- **Proof:** grid: yellow and green patches (things) before the block, each on a plane of its own; sheets 2d-r1x, 2d-gx
- **Likely cause:** each cell stands where its own lowest row is. From 944,1132 the niche looks right, only its top and back do not belong together

### 92. Long black spikes stand before the southern walls  (B)
- **Where:** `0x2D` at 368 and 528,1210 to 1330 (stand at 504,1352, 328,1300, 700,1432)
- **2D shows / 3D shows:** nothing / thin black lines from the column's foot across its shaft up to the top of the screen, they turn with the camera
- **Proof:** in three views; grid: the line begins at the foot of the column; sheets 2d-r1x, 2d-z, 2d-hx, 2d-gx
- **Likely cause:** one node beside the column's foot is as high as the stone, the sheet between it and its neighbours is a needle

### 93. Plates in the floor stand up as boxes or curl  (B)
- **Where:** `0x29` 256,300 and 416,300 (stand at 332,376, 416,224); `0x24` 816,588 (stand at 844,504); from 736,620 and in `0x29` from 212,276 they look nearly flat
- **2D shows / 3D shows:** a carved plate that lies in the floor before the chasm / a box with the parapet's teeth on it, a black patch behind it on the parapet; in `0x24` a sheet bent like a bowl
- **Proof:** light off: still there, box and patch; grid: yellow (a thing) before blue floor; sheets 29-r2x, 29-ox, 29-g, 24-sx
- **Likely cause:** the plate is on BG1 and counts as a thing that stands. It belongs to the floor

### 94. Teeth and torn seams along walls that face sideways  (B)
- **Where:** `0x29` everything north of 288: beside the gate 288 to 304 and 368 to 384,0 to 90, columns at 120 and 552,20 to 110, the front of the landing 288 to 384,140 to 176 (stand at 176,104, 484,84, 330,200); slightly, as black zigzag lines beside columns, `0x24` 400 and 440,360 to 420 (stand at 420,420), 712 to 730,500 to 560 (stand at 736,620); `0x6E` door wall 136 to 184,40 to 130 (stand at 160,190): two upright black combs, three stripes of different light; `0x72` 112,96 and 144,96, 872,96 (stand at 124,190, 848,176); `0x71` 1480,890 the candlestick (stand at 1560,960); `0x47` beside the lift 120 to 190,150 to 200 (stand at 156,248), only visible with light; `0x5D` side walls 90,180 to 270 and 90,520 to 600, 230,520 to 600 (stand at 150,300, 160,560): the battlements wave and jump sideways
- **2D shows / 3D shows:** straight edges / every row of tiles is a tooth of its own, black between them; the landing bends like a bow
- **Proof:** light off: still there; sheets 29-r2x, 29-ox, 24-z
- **Likely cause:** `0x29`: these rows lie outside the hall's line (it starts at 288), so blocked ground rises row by row. `0x24`: front and side of a column do not share their corner

### 95. Hidden passages that run north to south cannot be seen into  (B)
- **Where:** `0x2D` 1632 to 1648,1040 to 1440 (stand at 1640,1200), 1040 to 1056,1040 to 1310 (stand at 1048,1150)
- **2D shows / 3D shows:** black, the way is found by walking / the Boy is seen whole, but he seems to stand on top of the stone: no floor, no sides, his lamp lights nothing. The passages that run west to east are good: 1300,1304, 700,1432, and in `0x24` 104,1290 to 264,1450
- **Proof:** grid: only grey stone round the Boy, at 1048 a line of floor one node wide; sheets 2d-hx, 2d-g2x
- **Likely cause:** 16 px wide and 104 deep, seen at a slant: the near side covers the floor. Lower stone beside such a passage would show it

### 99. The black round a room is a thing one can see: lit in brown, in two shades, with steps  (C)
- **Where:** `0x6F` south of the hall 100,390 and 380,390 (stand at 240,420); `0x71` between all rows of chambers, e.g. 500,230, 700,620 (stand at 604,168, 756,568); `0x72` 480,600 (stand at 332,640); `0x5E` the black east of 310,540 becomes a brown wall in the Boy's light (stand at 284,560); `0x5F` the room's end is a slanting line between two blacks
- **2D shows / 3D shows:** one even black / the lights of the hall throw a brown haze on it that ends in squares; with the light off a darker shape with steps of 8 px lies in the grey
- **Proof:** haze gone with light off, the two shades stay; sheets 6f, 71b, p1
- **Likely cause:** black tiles are a real surface: some at the height of the wall, some on the floor, and light falls on both. Black outside the room should take no light and have one colour

### 101. A black spear runs from the armour in the niche up through the lamp  (B)
- **Where:** `0x71` every niche with a double lamp: 492,230 to 330, 1168,230 to 330, 672,650, 1216,650, 448,1050, 1440,1050 (stand at 500,360, 640,336)
- **2D shows / 3D shows:** armour, bare wall, the lamp above / a thin black line from the helmet to the top of the wall; from the chamber above it is a wedge that splits the lamp into two halves
- **Proof:** light off: still there; grid: one line of nodes stands apart; sheets 71b (from above), 71 (row 4), p1
- **Likely cause:** one column of nodes over the helmet has the depth of the armour, not of the wall

### 103. The dark weave over the gratings is missing  (C)
- **Where:** `0x73` above every grating, e.g. 1744,320 (stand at 1808,284), 1980,370 (stand at 1950,430)
- **2D shows / 3D shows:** the bricks fade into the dark through a woven pattern / a full red brick panel, the brightest thing in the room
- **Proof:** light off: still there; sheet 73
- **Likely cause:** the black dots of the upper layer over the panel are dropped as empty. Else the room is good

### 104. The black top of a southern wall covers pillars and torches that 2D shows  (B)
- **Where:** `0x72` 272 to 304,590 to 640 and mirrored (stand at 332,528): two pillars gone, half the torch at 296,585; the same at 576,590 (stand at 600,250)
- **2D shows / 3D shows:** pillars on both sides of the corridor, a torch on each / black up to the carpet, half a flame at its edge. From 332,640 the pillars are there
- **Proof:** light off: still there; grid: red wall in front; sheets 72, p1
- **Likely cause:** the black corner before the pillars is as high as the wall and leans over them from the north

### 107. Falling water breaks in the air  (B)
- **Where:** `0x74` the jets at 470,250 to 330 (stand at 452,330), 104,200 to 290 (stand at 148,504), 240,740 to 800 (stand at 352,900); `0x7A` 115,170 to 230; `0x3E` black corners under the short pipe, about 1468,300 and 1116,270 (stand at 1460,248, 1240,232)
- **2D shows / 3D shows:** a straight jet from the spout down to the grating / the jet begins beside the spout, has a knee and a hole at half height
- **Proof:** light off: still there; sheet 74
- **Likely cause:** the jet lies on the rock behind it, tile by tile. It should be one upright card from spout to grating

### 109. The machine in the acid is black, its middle is missing  (B)
- **Where:** `0x7E` all machines, 330,0 to 230, 590,0 to 230 (stand at 688,440, 400,440)
- **2D shows / 3D shows:** bright blue-grey pipes with highlights round a round mask / black pipes against glowing acid; the column in the middle is torn, acid shows through the mask in squares
- **Proof:** with light off the pipes have their colours again, the holes stay; grid: water lines run through the machine; sheets 7e, 7e2
- **Likely cause:** light: the acid shines from below but nothing lights the front of the pipes. Holes: tiles of BG2 inside the machine count as acid

### 111. A row of round black spots hangs on the town wall  (B)
- **Where:** `0x7C` under each battlement 190 to 740,330 and 480 to 520 (stand at 512,370, 400,600); `0x7B` 1290 to 1440,370 (stand at 1496,440)
- **2D shows / 3D shows:** an even brick wall / one dark blob below each notch, as large as a person, all alike
- **Proof:** lamps off: still there; light off: gone; sheets 7c, 7c2, 7b
- **Likely cause:** light: the shadow of the battlements falls down the front though the front is their own foot. The softening makes it a row of balls. No shadow on the wall that carries them

### 112. A black post cuts through the wall of a room  (B)
- **Where:** `0x7D` every chamber: 1430 and 1465,960 to 1060 (stand at 1480,1004 in the state), 400 to 450,770 to 900 (stand at 300,850), 1420,70 to 200 (the state's first view); `0x71` 610,440 (stand at 756,568); `0x46` 545,680 (stand at 520,748): the vent above the door is torn from its frame
- **2D shows / 3D shows:** a wall with shields and a door / a black upright bar from the rim down to the floor, the drawing left of it stands one step further back, half a door frame is missing
- **Proof:** light off: still there; sheets 7d
- **Likely cause:** neighbouring columns of the north wall have different feet: where a chest or a bed stands before it, the wall begins lower. A room's wall needs one foot line

### 113. The rim of a room jumps up and down in pieces  (C)
- **Where:** `0x7D` southern rims 1430 to 1560,1040 (state's first view), 60 to 260,940 (stand at 300,850), black square at 1030,430 (stand at 1016,368)
- **2D shows / 3D shows:** one straight wooden frame / a middle piece stands 16 px higher than its neighbours
- **Proof:** light off: still there; sheet 7d
- **Likely cause:** the rim before a thing on the floor is taken as part of that thing

### 114. A black line cuts the striped passages  (C)
- **Where:** `0x7E` 1455 to 1500,265 (stand at 1472,190, 1440,240), 1560,330 (stand at 1596,424); a black gap at their eastern side
- **2D shows / 3D shows:** the green stripes run on / the lower third is shifted, a black bar above it
- **Proof:** light off: still there; sheets 7e, 7e2
- **Likely cause:** the passage goes through a wall: its floor is in two pieces, the end hidden behind the wall

### 115. Machines have a second lid on the floor behind them, and black boards at their sides  (B)
- **Where:** `0x42` behind the heaters 80,330, 336,330, 290,120 (stand at 136,428, 236,110); black side: all heaters, 100,380, 330,380; `0x43` consoles 64 to 200,180 to 280 and 240 to 340,180 to 280 (stand at 148,156, 420,140); `0x46` pillars 180,130 (stand at 408,264)
- **2D shows / 3D shows:** one fan on top of each heater, floor round it / the same fan once more on the floor one step behind; beside the body a slanting black patch that looks like a hole
- **Proof:** light off: still there; grid: the body is a thing (yellow), the second fan lies on blue floor; sheets 42, 43, g44
- **Likely cause:** the thing is taken out, but its top row belongs to another piece and stays on the ground. The side of a body is filled black: it should repeat the colours of its front

### 116. Corridors that leave a room to the south lose their edges  (B)
- **Where:** `0x46` 460 to 530,360 to 480 (stand at 592,356, 408,264); `0x45` 208 to 270 and 340,430 to 470 (stand at 104,404), 420,690 (stand at 388,600); `0x54` 670,300 to 370 (stand at 536,224); `0x58` way out 180 to 350,480 to 540 (stand at 216,416): the corners of the stepped wall become round fans, black behind them
- **2D shows / 3D shows:** a corridor of even width with a grating on both sides / the floor juts out in steps, the gratings end, black or grey squares lie between them; one does not see where the way out is
- **Proof:** light off: still there; sheets 46, 45
- **Likely cause:** the grating of the southern wall is lifted, the one along the corridor starts a row later; what lies between was never painted. In `0x45` the gap is grey, not black (compare bug 99)

### 120. A dark square with a piece of masonry stands behind the jets of water  (C)
- **Where:** `0x4C` eastern wall 290,200, 290,330, 290,440 (stand at 176,488, 130,340); the western one, 60,440, is only a dark square
- **2D shows / 3D shows:** jets that come out of the bare wall / a black tile with a broken cross of light stones
- **Proof:** light off: still there; sheet 4c
- **Likely cause:** the jet is taken out and the cell behind it filled with a tile from elsewhere

### 122. The coloured tube of the lift is cut by a black bar  (C)
- **Where:** `0x54` 384,590 (stand at 384,630)
- **2D shows / 3D shows:** one tube of light from top to bottom / a black bar near its foot, below it the colours once more, brighter
- **Proof:** light off: still there; sheet 54
- **Likely cause:** the lowest row of the moving picture stands on the floor behind, not on the tube

### 123. On the high gallery the spiked rim hides the Boy up to his hat and the dog completely  (A)
- **Where:** `0x56` gallery 32 to 528,128 to 240 (stand at 228,164); `0x55` 1720,870: a warrior at the southern rim of the small gallery is cut at the waist (stand at 1708,928)
- **2D shows / 3D shows:** Boy and dog stand whole in front of the spikes / only cap and face look over the rim, of the dog two white dots
- **Proof:** light off: the same; grid: the floor lies a good way below the top of the rim; sheets 56, 55c, 55
- **Looked at 2026-12-24:** the room is right: the walkway lies on the ground, the wall before it is 48 high, and the camera looks at it from lower than the picture's 45 degrees. A question of principle (do BG2 walls hide who 2D shows?), for the owner
- **Likely cause:** the wall is lifted to the top of its rim and the walkway behind it lies lower, while the game paints the rim under the person. The gallery `0x55` 464,508 is right when one stands in its middle

### 124. The railing round the stairwell bends, a sheet of rubble stands up in the hole  (B)
- **Where:** `0x5E` 128 to 218,560 to 640 (stand at 164,684, 284,560, 172,472)
- **2D shows / 3D shows:** a straight railing round a black hole, stairs go down in the east / corners of the railing point outwards, the sides swing; stones and stairs rise out of the hole up to the rail
- **Proof:** light off: still there; sheet 5e
- **Likely cause:** the hole is no known depth: its paint is taken as blocked ground and lifted. Wants a pit like the dug holes in `0x2F`

### 125. The lamp shows the hidden maze  (B)
- **Where:** `0x5F` everywhere, e.g. 688,268, 676,632, 156,516
- **2D shows / 3D shows:** nothing but black round the Boy; the way must be found by touch / walls, edges and spikes shine out of the dark wherever his light falls, so the riddle is given away
- **Proof:** light off: black as in 2D; sheet 5f
- **Likely cause:** the paint is nearly black but not flat, and the floor takes the full light. The room may want no lamp, or only on the pieces that the game itself shows

### 128. The small sleeping room swells round its furniture  (B)
- **Where:** `0x63` 540 to 680,60 to 290 (stand at 596,232, 604,140)
- **2D shows / 3D shows:** a straight room, straight windows / the eastern wall bulges out beside the table (660,200) and jumps at 670,250, the back wall has humps, the windows lean
- **Proof:** light off: still there; sheet 60 (rows 5 to 7)
- **Likely cause:** furniture that touches the wall gives the wall its own height. Straight wall lines, as repaired in other rooms, would hold it

### 130. The ship in the cave is bent: deck, rails, yard and cabin  (B)
- **Where:** `0x68` deck 270 to 480,270 to 400 and cabin 300 to 420,230 to 330 (stand at 384,308, 368,250); yard 130 to 640,165 (stand at 368,168 and 140,172); stern 270 to 480,390 to 440
- **2D shows / 3D shows:** straight planks, posts, a level beam / the deck curves up like a bowl, posts splay outwards, the cabin's front has rolled ends, the yard hangs in waves, chains lose their links, grey triangles stand beside the hull at 265,320 and 500,320
- **Proof:** light off: still there; sheets 68, 68b
- **Likely cause:** general rule for all of it. Wants flat pieces: deck, upper deck, cabin front, yard and mast as one upright plane each

### 131. The shell of the boss is cut off flat when one stands behind it  (B)
- **Where:** `0x6D` 160 to 256,320 to 345 (stand at 192,300)
- **2D shows / 3D shows:** a round dome / a straight upper edge with corners, and two horns curl out at its sides
- **Proof:** light off: still there; sheet 6d, second row. From the south, east and west it stands well
- **Likely cause:** the uppermost rows of the shell are missing in the lifted piece or lie on the floor behind it

### 132. A lamp on a balcony or bridge lights what lies beneath it  (B)
- **Where:** `0x01` on the hut's balcony, 200,160 and 270,134: a yellow and a blue patch with steps for edges glows on the swamp under the hut
- **2D shows / 3D shows:** nothing / light that falls through a floor one stands on, cut off in steps of 8 px
- **Proof:** the Boy's lamp off: gone; sheets 01, 01-2 of the measured round
- **Likely cause:** light: the floor above is no obstacle, only what rises from the ground is

### 133. At the last steps before the southern or northern border the Boy leaves the picture  (A)
- **Where:** `0x08` southern exit 282,934 (nothing of him is seen); `0x0A` southern exit 422,1214 (only his hair); `0x01` 250,782 (only his cap); `0x05` northern exit 386,8 (only his legs). In 2D he is whole or shows down to the chest at all of them; `0x22` northern exit 442,8 (only his boots); `0x27` southern exit 402,766 (only his hair); `0x2B` 958,8 (his boots) and 554,526 (his hair); `0x34` southern exit 146,286 (only his hair); `0x35` southern exit 874,366 (only his hair)
- **2D shows / 3D shows:** one sees where one goes until the door takes over / he is gone some 16 to 24 px before the exit
- **Proof:** the same frame in 2D and 3D, lamp on and off, sheets 08-2, 0a-2, 01-2, 05-2
- **Likely cause:** the game's camera stops at the border, and what is near the lower edge is drawn larger and moves out of the picture. The view would have to follow the last pixels at the border, as it does for heights

### 134. Straight lines and bands cut the water of a pool  (B)
- **Where:** `0x0B` both pools, a line right across every 40 to 60 px, e.g. 1220,340 to 1220,480 (stand at 1322,338, 54,338)
- **2D shows / 3D shows:** one dark even pool / bands of different brightness with sharp straight borders
- **Proof:** lamp off: still there; sheets 0b, 0b-2
- **Likely cause:** water: the reflection or its brightness is worked out in strips. The owner wants a sea to be one surface

### 135. The side of a wall that stands north to south is pulled into streaks  (B)
- **Where:** `0x0B` the sides of both porches, 388,52 to 388,300 and 988,76 to 988,300 (stand at 272,196, 1096,216): jumps of 104 and 112; `0x0C` northern partitions, 470,40 and 300,40 (stand at 424,344, 404,440); `0x1A` the chess floor of the storey above smeared down the wall at 520 to 600,560 to 760 (stand at 684,1064), all pillars (stand at 504,844); `0x39` the western walls, 4,348 (stand at 76,528)
- **2D shows / 3D shows:** the side is not drawn / a few dots of the front's edge drawn out over the whole depth, pale stripes
- **Proof:** skeleton: red fan over the whole side; lamp off: the same; sheets 0b, 0c-2
- **Likely cause:** general rule: the side has no paint of its own and takes the last column of the front

### 136. The net is open where the front of a wall block meets its side or top  (B)
- **Where:** `0x12` nearly every corner, 349 tears at once from 1140,940 (first 1040,644), 274 from 876,200, seen as thin black slits e.g. 336,480 (stand at 38,786); `0x00` pipes and wall ends, 457 tears and wedge-shaped holes beside the stairwells (stand at 256,996, 480,984, 536,216); `0x29` chasm and side walls, 3428 tears, a gap right across before the parapet at row 290 (stand at 416,224, 338,82); `0x24` nearly every pillar, 637 tears, holes at 1128,526 and 748,1208; `0x2A` foot of the southern gate (stand at 576,548); `0x2D` walls and pillars, 1043 tears, holes at 1672,510, 54,398, 1208,112; `0x42` every machine and the western wall, 764 tears, 1236 dots of holes from 196,464; `0x46` pipes and consoles, 1300 tears, holes in the western corner (stand at 120,112); `0x44` fences, pipes and the beam's frame, 1512 tears; `0x3D` rims and crossings of the pipes, 86 tears; `0x3F` crossings of the pipes, 100 to 260,370, the lava shines through (stand at 220,356); `0x45` stairs, a black gap across their head at 190,250 (stand at 152,208), 1024 tears; `0x47` side walls and the beam's frame, 684 tears; `0x43` consoles and pipes, 486 tears
- **2D shows / 3D shows:** closed stone or metal / the front ends in the air; from beside one sees black or the floor behind through the corner
- **Proof:** skeleton: thick magenta along the front's outer edges and tops, magenta wedges in `0x00`; lamp off: the same; sheets 12, 12-2, 00
- **Likely cause:** blocks: the ground's sheet stops at the foot of the block and nothing joins it to the side that was added

### 137. The white waterfall is gone  (B)
- **Where:** `0x21` 192 to 272,0 to 88 (stand at 116,216, 260,248); `0x6B` 285 to 335,150 to 290 (stand at 268,264, 184,352): the white fall is a blue pond with a net of light, its faint rainbow a hard bow
- **2D shows / 3D shows:** a broad white fall drops into the lake / a blue wall without a fall, only a few ragged white squares are left along the rock
- **Proof:** the same place in 2D and 3D, lamp on and off alike; sheet 21; skeleton: the wall itself is whole
- **Likely cause:** water: the fall is taken for the lake's surface and gets the pond's paint

### 138. A square piece of the dark leaves is missing  (C)
- **Where:** `0x26` 140 to 172,230 to 262, beside the southern gourd (stand at 154,242): the dog is seen in it, cut at a straight line
- **2D shows / 3D shows:** leaves close over both / a hole with the ground of the clearing in it
- **Proof:** lamp on and off alike; sheet 26
- **Likely cause:** the gourd takes the whole cells of leaves above it with it when it is lifted out

### 139. The rim of every pit is open between floor and wall  (B)
- **Where:** `0x27` all pits, 501 tears at once from 556,436 (first at 588,228); slits one sees through at the western sides, 107 dots from 636,340, black upright bars from 402,700 and 746,342; `0x2F` the southern rims of the dug holes, 189 tears (stand at 236,568, 488,528)
- **2D shows / 3D shows:** the floor's edge runs into the wall / little gaps all along, black slits at the sides
- **Proof:** skeleton: magenta along every rim; lamp off: the same; sheets 27, 27-2
- **Likely cause:** pits: the wall follows a smoothed line, the floor's edge the cells; they do not share their points

### 140. A deep slit lies in flat ground  (B)
- **Where:** `0x36` 256,284 (stand at 184,356, 298,242): 72 px deep, about 8 px wide and 28 px long
- **2D shows / 3D shows:** the trodden clay goes on evenly / a dark upright slot in it
- **Proof:** skeleton: one red fan alone in the clearing; lamp on and off alike; sheets 36, 36-2
- **Likely cause:** one cell of the clay is taken for something tall or blocked; a single cell inside flat ground should follow its neighbours

### 141. Pale slits stand in the corners where wooden walls meet  (B)
- **Where:** `0x3A` a tall wedge at 56,130 (stand at 172,224, 100,312), a thin white slit behind the well at 392,110 (stand at 344,256); `0x4C` jagged black slits, 90,120 and 270,170 (stand at 60,144, 288,200)
- **2D shows / 3D shows:** dark timber up to the corner / a light grey upright wedge between the side wall and the back wall, as if a door stood open
- **Proof:** lamp off: still there; skeleton: a red and yellow fan beside it (44 at 16,128); sheet 3a
- **Likely cause:** the side wall leans over its own corner and shows the ground behind it, painted with the floor's stone

### 143. Splinters of lava hang at the rims of the rock, black gaps beside the rock walls  (B)
- **Where:** `0x3B` 700 to 750,360 to 420 (stand at 576,536), 480,380 (stand at 656,300), a black gap in the western wall of the small pit 520,900 (stand at 584,916), black wedge at 660,960 (stand at 852,1012)
- **2D shows / 3D shows:** the rock ends in a ragged edge above the lava / long orange spikes stand out of the edge into the rock's face, the side wall is open and black
- **Proof:** skeleton: 1664 tears, 581 dots of holes inside from 852,1012; no lamp: the same; sheets 3b, 3b-2
- **Likely cause:** plateaus: the wall's upper edge and the plateau's rim are cut in different steps, so the lava's sheet comes through

### 144. Seen from the north the ravine's tree is a box, a slab of ground lies on its crown  (B)
- **Where:** `0x4F` tree 156 to 256,288 to 384 (stand at 144,240, 340,212; from 416,364 its eastern side is a dark board)
- **2D shows / 3D shows:** a round crown / the upper half of the crown is cut straight, a grey-brown striped slab lies on it, pointed corners at both sides
- **Proof:** sheets 4f1, 4f2 (first and fourth place); bones: a field of orange lines (24 to 48) across the whole width of the crown at row 288 to 300
- **Likely cause:** general canopy rule: the crown's northern edge falls to the ground in one step and the sheet of the ground spans it
- **Repair:** a line `kRoughTree, 156, 284, 260, 388` (as the four of `0x5D`), its palettes to be read from the tile

### 145. The round hut is a box with tall, holed boards at both sides  (A)
- **Where:** `0x51`, seen in the hut 560 to 784,60 to 288 (stand at 664,192; the state shows this hut only): side walls at about 555 and 790,100 to 280; seams in the back wall at about 588, 625, 683 and 745,60 to 130; loose flagstones south-west and south-east, about 545 and 800,250 to 285
- **2D shows / 3D shows:** one round, even wall that ends in black beside the floor / two pointed plank boards standing free, each with a large jagged black hole and a black scratch, which read as ways out; the back wall split into five panels; floor outside the round floor
- **Proof:** sheets 51-paint, 51-bones: 113 to 135 dots of holes, 44 tears, red jumps of 96 past the eastern board. Not repeated with light off
- **Likely cause:** `kRoughHall 96` makes a rectangular block of the round hut. The black holes come from the sample for the sides: 11 % of `kRoughSide 180,60,228,108` is black beside the round wall (measured in look-whole.png)
- **Repair:** move the sample, e.g. `kRoughSide, 148, 56, 196, 100` (0 % black), against the holes; the shape needs a description `shape.json` for a round hut, used for all nine, or no hall for this room. Untested

### 146. The western rim of the swamp's meadows and the planks through it stand up as a black torn wall  (B)
- **Where:** `0x66` planks 226 to 256,160 to 192 and the reeds above and below them, 240 to 290,130 to 250 (stand at 240,178, 408,204, 184,84); reeds of the southern meadow 236 to 300,350 to 380 and 280 to 300,440 to 540 (stand at 404,440, 296,500); the gourd at 304,120 is cut in half by the same wall
- **2D shows / 3D shows:** planks lie flat over a low belt of reeds, the way into the meadow / a leaning black tower with a torn wall of planks, which one walks through; at 296,500 a green upright step in level water. The second planks at 226,400 and everything east of 290 are right
- **Proof:** skeleton: orange and red fans, 66 at 256,144 and 44 at 288,624; sheets 66, 66-b
- **Likely cause:** the line `{ 0x66, kRoughFlat, 290, 0, 768, 608, 0 }` begins at x 290, both meadows begin at x 226 to 240
- **Repair:** `src/soe_maps3d_rough.inc`: a second line `{ 0x66, kRoughFlat, 220, 130, 290, 608, 0 }`; the leaves north of y 130 stay as they are

### 147. The lamp bleaches the cave's sea to white  (C)
- **Where:** `0x68` the shore 330 to 440,740 to 770 (stand at 404,656), 590 to 650,740 to 770 (stand at 636,716), 40 to 100,745 (stand at 12,690); belongs to the same water as bug 64
- **2D shows / 3D shows:** a dark blue, even sea in a dark cave / large white patches like snow or ice, brighter than anything else in the room
- **Proof:** they lie only within the lamp's reach; sheet 68
- **Likely cause:** water: light of a near lamp and the play of light on the surface are multiplied without a limit
- **Repair:** general rule: cap the lamp's share on water at the paint's own brightest dot

### 148. The little roof over the window beside the cave mouth sags, a black corner hangs under it  (C)
- **Where:** `0x68` 736 to 768,325 to 380 (stand at 720,368)
- **2D shows / 3D shows:** a straight window under a straight roof / roof and window lean to the east and bend, a black triangle at 735,350
- **Proof:** skeleton: orange fan at 740 to 768,330; sheets 68, 68-b, 68-2
- **Likely cause:** general rule: roof, window and rock each take their height tile by tile
- **Repair:** a line `kRoughFace` for the wall 700 to 768,320 to 384

### 149. Above each window of the temple a square lid of floor sticks out  (B)
- **Where:** `0x69` 400 to 432,360 to 416 (stand at 416,304), 576 to 608,430 to 480 (stand at 624,436, 560,440), 368 to 400,488 to 512 and 640 to 672,344 to 368 (seen from 560,440)
- **2D shows / 3D shows:** the terrace's floor runs evenly to its edge, a dark window in the front below / one square of floor lies apart from its neighbours, bent and in another light, with a thin black lip over the window
- **Proof:** skeleton: a square of its own with a yellow fan below it at each window; sheets 69, 69-b, 69-2
- **Likely cause:** general rule: exactly these rectangles are BG1 (the list RIMS of `facts.mts 69`, a fifth one at 560 to 592,136 to 160 was not seen from near), and BG1 there gets a height of its own instead of the terrace's
- **Repair:** general rule in `src/soe_maps3d_terrace.c`: BG1 on the edge of a level takes the level's height and the cliff's front. Else five lines `kRoughFace`, one per rectangle (not tried)

### 150. A strip of foreign ground and dark teeth lies along the rim of the temple's upper terrace  (B)
- **Where:** `0x69` about 445 to 560,185 to 205, southern and eastern rim of the terrace 400 to 556,144 to 208 (seen when put at 640,104 or 604,88; coordinates worked out from the picture, +-10)
- **2D shows / 3D shows:** pale flagstones up to a rounded edge / a dark green strip of jungle ground between flagstones and edge, at its eastern end a row of square dark teeth
- **Proof:** skeleton: yellow fans along the same rim; sheets 69, 69-b, 69-2
- **Likely cause:** terraces: the edge of the level (288 to 336) is cut in cells, and the paint filled in behind it comes from the jungle
- **Repair:** general rule (what is filled in behind a terrace's rim should be the terrace's own floor)

## Repaired

| Bug | Commit |
|---|---|
| The next four rows were measured and looked at by the one who repaired them, not yet by a tester | |
| 45. Webs and columns of `0x16` `0x17` in fans; 46. `0x16` too dark to read | `0ae1c5f`: both rooms from exact pieces over black |
| 34. 43. 44. in `0x1A`; 44. the pillars of `0x28` | `4ae90fb`: `0x1A` from its landings and flights, `0x28` as a hall |
| 117. The walking machines of `0x48`; 118. the girders of `0x49` | `f969ffa`: one cabin described, set sixteen times; one level floor with the machines on it |
| 15. The leaves round `0x27` as blades, 44. its ribs (the pits' rims are open still: 139) | `9a1c94f`: a wood round a clearing is one bank |
| Opening an urn, pot, chest or bowl moved the rock and floor beside it (seen by the owner in the skeleton) | the one of 2026-12-24, "Vessels stand on their own": every look of a kind is known, one body each; a room is measured again with the pictures of the time before, so nothing else moves either |
| 86. Black squares beside heads of columns and statues in `0x24` `0x2D` | the same: the floor goes on beneath them, heads stand on the block's edge |
| 105. Gutters of `0x74` `0x7A` wind like snakes | the same: `Flat` lines |
| 142. Dark bands across the sand of `0x2F` (A) | the one of 2026-12-24, "rows of a wood shade only where they are painted": each row threw its shadow over its whole width, clearings too |
| 119. The cave water of `0x4B` is a patchwork | the one of 2026-12-24, "Cave water, pumpkins, pillars" |
| 59. A pumpkin hides who stands before it: the belly of every gourd, bowl and urn lay before its foot | the same |
| 33. The pillars of `0x0D` fold over the floor: `Tree` lines, a pillar on both layers is no different | the same |
| 11. Autumn trees and woods smear, in `0x04` `0x05` `0x19` `0x2F` `0x5D` `0x6B` `0x76`: `Tree` lines | the one of 2026-12-24, "Trees" |
| 129. Everybody sinks to the neck in the south of `0x6C`: `not` of a canopy on BG2 was lost on the way to the table | the one of 2026-12-24, "Well garden" |
| 42. Statues in `0x19` `0x29` `0x2B` `0x2D` `0x37` smear into streaks. Left over: a slim bright edge beside the lower plinths of `0x2B` | the one of 2026-12-24, "Statues" |
| 126. and 127. The market yard `0x62`: walls, wagons, stage | the one of 2026-12-24, "Market yard" |
| 121. The old town `0x4E`: walls, slabs, bridges and pennants (the slanting parapets of `0x7B` and `0x7C` are still torn: bug 23) | the one of 2026-12-24, "Old town" |
| 39. The pipes of `0x12`: one walks inside them, between blocks of stone | the one of 2026-12-24, "Pipe maze" |
| 110. The half-timbered houses of `0x7B` and `0x7C` | the one of 2026-12-24, "Town houses" |
| 105. The gutters and 106. the walls of `0x79`; 108. the lake of acid in `0x7E` | the one of 2026-12-24, "Sewer" |
| 102. The battlements of `0x70`; 15. the roofs of the town below them | the one of 2026-12-24, "Battlements" |
| 100. The free pillars of `0x71`, their torches and those of `0x72` | the one of 2026-12-24, "Free pillars" |
| 97. Pennants and windows on the sides of halls (`0x6E` `0x71` `0x72`) | the one of 2026-12-24, "Bare stone" |
| 98. The landings of `0x6E` | the one of 2026-12-24, "The stair tower" |
| 43. Sideways stairs, in every room that has some; 68. the bridge and 69. the clock tower of `0x39`; 40. the foreground of `0x11` | the one of 2026-12-24, "Sideways stairs" |
| 38. The carpet of `0x0F`; 50. the platform of `0x1F`; 36. the table of `0x0E`; 40. the pipes of `0x14`; 56. dull stained glass in `0x10` | the one of 2026-12-24, "Castle, wood and well" |
| 55. Great fire bowls that lit nothing; 36. balustrades and lintels of `0x2A` | the one of 2026-12-24, "Shrines" |
| 96. Painted people with a hole in the middle (`0x08` `0x0A`); 62. shallow pits that became hills (`0x2F`); 87. the chasms of `0x24` `0x29` `0x2D`; 54. the great round columns, in `0x29` `0x2A` `0x2C` `0x2D` | the one of 2026-12-24, "Exact pieces" |
| 73. Tree crowns as boards; 75. combs beside slopes; 76. walkways and 77. ribs as solid blocks for the lamps | the one of 2026-12-24, "Ghost shadows" |
| 74. The strip beside the gutters of `0x3D`; 83. its ribbed crust | the one of 2026-12-24, "Ghost shadows" |
| 80. Rock under leaves, 81. the bank of roots, 2. the row of teeth in the south-east, all `0x5B`; 82. the reeds of `0x66`; 78. the slab in `0x07` | the one of 2026-12-24, "Ghost shadows" |
| 84. Dark squares round water lilies (`0x65`); 17. the plain blue tile at 290,488 in `0x07` | the one of 2026-12-24, "Ghost shadows" |
| 72. The swamp's banks torn, with black patches (`0x65`) | the one of 2026-12-24, "Volcano and bare rock" |
| 2. Black slots at the plateau's foot in `0x3B`; 71. squares of another orange round islands of crust | the one of 2026-12-24, "Volcano and bare rock" |
| 1. Dark slabs for cliff sides, in `0x59` and `0x67` | the one of 2026-12-24, "Cliff sides" |
| 1. The same in `0x07` and `0x69`; 2. dark boxes north of the great flower bed in `0x25`; 6. its orange flower; 15. torn rock in `0x07` `0x69`; 16. the rope of `0x07`; 19. the bridge of `0x07`; 20. leaf edges in `0x69` | the one of 2026-12-24, "The temple on its hill" |
| 30. Awnings show a second sheet beside themselves (`0x0A`) | the one of 2026-12-24, "The great bug" |

## Rooms tested

| Room | Program of | Result |
|---|---|---|
| `0x25` | 2026-12-23 23:44 | bugs 2 3 4 5 6 8; again with lamps, 2026-12-24 volcano: bug 73 |
| `0x59` | 2026-12-23 23:44 | bug 1; the black wedge at 330,760 is known in terraces.md |
| `0x5B` | 2026-12-23 23:44 | bugs 2 6; western jungle and beach clean; again with lamps, 2026-12-24 volcano: bugs 2 75 80 81 |
| `0x38` | 2026-12-23 23:44 | bug 6; else clean; again with lamps, 2026-12-24 volcano: no ghost shadows, heights even |
| `0x36` | 2026-12-23 23:44 | bugs 2 6 7; well and floor good; again with lamps, 2026-12-24 volcano: only the slab of bug 2 |
| `0x41` | 2026-12-23 23:44 | bug 9; again with lamps, 2026-12-24 volcano: no ghost shadows; gourds throw a rather wide one |
| `0x05` | 2026-12-23 23:44 | bugs 11 12 13 14 15; again with lamps, 2026-12-24 volcano: bugs 13 75 79 |
| `0x07` | 2026-12-23 23:44 | bugs 1 13 15 16 17 18 19; again with lamps, 2026-12-24 volcano: bugs 78 79 |
| `0x69` | 2026-12-23 23:44 | bugs 1 15 20; the temple in the north not yet looked at; again with lamps, 2026-12-24 volcano: bugs 75 78 85 |
| `0x67` | 2026-12-23 23:44 | bugs 1 10 15 |
| `0x51` | 2026-12-23 23:44 | bugs 21 22; one hut of nine seen |
| `0x34` | 2026-12-23 23:44 | clean |
| `0x00` | 2026-12-23 23:44 | bug 35; the whole room is darker than in 2D though its lamps burn |
| `0x01` | 2026-12-23 23:44 | bug 13 slightly; else very good |
| `0x02` | 2026-12-23 23:44 | bugs 23 24 |
| `0x03` | 2026-12-23 23:44 | bug 23; lawn and gate not seen (the state's camera stands still) |
| `0x04` | 2026-12-23 23:44 | bugs 11 12 15 17 27 |
| `0x06` | 2026-12-23 23:44 | bugs 13 17 25 26; the steps at 816,840 wave a little; again with lamps, 2026-12-24 volcano: bug 73 |
| `0x08` | 2026-12-23 23:44 | bugs 13 28 29; squares and canals good; again with panels, 2026-12-24 11:49: bugs 96 28 |
| `0x09` | 2026-12-23 23:44 | clean; one view, the scene holds the camera |
| `0x0A` | 2026-12-23 23:44 | bugs 30 31; again with panels, 2026-12-24 11:49: bug 96 |
| `0x0B` | 2026-12-23 23:44 | bug 41; else very good |
| `0x0C` | 2026-12-23 23:44 | bug 32 |
| `0x0D` | 2026-12-23 23:44 | bugs 33 34; one view (the scene holds the camera) |
| `0x0E` | 2026-12-23 23:44 | bugs 34 36 37; windows and curtains good |
| `0x0F` | 2026-12-23 23:44 | bug 38 |
| `0x11` | 2026-12-23 23:44 | bug 40; one view (the scene holds the camera) |
| `0x12` | 2026-12-23 23:44 | bug 39 |
| `0x14` | 2026-12-23 23:44 | bug 40; one view (the scene holds the camera) |
| `0x16` | 2026-12-23 23:44 | bugs 45 46 |
| `0x17` | 2026-12-23 23:44 | bug 45 |
| `0x18` | 2026-12-23 23:44 | bug 2 slightly; the creature's outer legs have kinks |
| `0x19` | 2026-12-23 23:44 | bugs 11 42; hedges and chess board very good |
| `0x1A` | 2026-12-23 23:44 | bugs 34 43 44 |
| `0x1D` | 2026-12-23 23:44 | bug 47; one view (the scene holds the camera); again with lamps, 2026-12-24 volcano: as before; no lamps can be seen, the scene holds the camera |
| `0x1E` | 2026-12-23 23:44 | bug 51; light very good |
| `0x1F` | 2026-12-23 23:44 | bug 50; one view (the scene holds the camera) |
| `0x1B` | 2026-12-23 23:44 | bugs 48 52; dunes lie flat as painted |
| `0x1C` | 2026-12-23 23:44 | bugs 13 49 53; fountains good |
| `0x22` | 2026-12-23 23:44 | clean; dark as in 2D |
| `0x23` | 2026-12-23 23:44 | bug 4; light on the walls very good |
| `0x24` | 2026-12-23 23:44 | bug 44; first place was outside the drawn room; again as a hall, 2026-12-24 11:49: bugs 86 to 90 93 94; rooms, stairs, pillars and the hidden passage in the south-west good |
| `0x26` | 2026-12-23 23:44 | clean; one view |
| `0x27` | 2026-12-23 23:44 | bugs 15 44 58; the great skulls good |
| `0x28` | 2026-12-23 23:44 | bug 44; the altar good |
| `0x29` | 2026-12-23 23:44 | bugs 42 54; again as a hall, 2026-12-24 11:49: bugs 42 54 87 90 93 94; south of 288 walls, steps and gate good |
| `0x2A` | 2026-12-23 23:44 | 36 54 55, all repaired |
| `0x2B` | 2026-12-23 23:44 | bugs 13 42 49; the great stairs good |
| `0x10` | 2026-12-23 23:44 | bug 56; one text box stays open in all views |
| `0x13` | 2026-12-23 23:44 | bugs 15 19 20; again with lamps, 2026-12-24 volcano: bug 75, in the heights only |
| `0x15` | 2026-12-23 23:44 | clean; only small lamps are lit, as in 2D |
| `0x20` | 2026-12-23 23:44 | bugs 57 58 |
| `0x21` | 2026-12-23 23:44 | bug 57; the cave mouth shows a thin double rim |
| `0x2C` | 2026-12-23 23:44 | bug 54 |
| `0x2D` | 2026-12-24 e8bae4b | bugs 2 23 42 44 54; walls, torches and stairs good; the two eastern chambers seen from one place each, they need `--frame 420`; again as a hall, 2026-12-24 11:49: bugs 42 54 86 87 88 90 91 92 95 |
| `0x2E` | 2026-12-24 e8bae4b | bugs 59 60 61; the mask on the wall is good |
| `0x2F` | 2026-12-24 e8bae4b | bugs 11 12 13 17 18 36 37 52 60 62 64; cliffs, bridges and awnings good |
| `0x30` | 2026-12-24 e8bae4b | bugs 15 36 37 44 61 63; crates and gourds good |
| `0x31` | 2026-12-24 e8bae4b | the street was flat, only the collision made a bump at 250,130; repaired 2026-12-24 |
| `0x32` | 2026-12-24 e8bae4b | bug 32; the scene holds the camera: the software shop and the street east of 350 not seen |
| `0x33` | 2026-12-24 e8bae4b | clean, very good; one view |
| `0x35` | 2026-12-24 e8bae4b | bugs 13 15 slightly; else very good, fire beds light all round |
| `0x37` | 2026-12-24 e8bae4b | bugs 16 35 42 44 65 66 67; platforms themselves good; far places need `--frame 300`, the camera is still on its way at 130 |
| `0x39` | 2026-12-24 e8bae4b | bugs 68 69; courtyard, walls and basin good |
| `0x3A` | 2026-12-24 e8bae4b | bug 70; else good |
| `0x3B` | 2026-12-24 e8bae4b | bugs 2 31 71; cliffs, crust and lava good; six of 24 places and three more seen |
| `0x5C` | 2026-12-24 volcano | clean with lamps: bushes throw soft, plausible shadows; heights even. The bushes themselves are open in owner-rules.md |
| `0x3C` | 2026-12-24 volcano | bug 77; pits, walls and tunnels good; four of 24 places, seen in an empty copy of the room (the state's scene holds the camera) |
| `0x3D` | 2026-12-24 volcano | bugs 74 83; gutters straight and level, crossings good |
| `0x3E` | 2026-12-24 volcano | bug 77; pipes, water and walls good; the state's scene moves the camera, the two eastern places not seen |
| `0x3F` | 2026-12-24 volcano | no ghost shadow seen; the lava is too bright to judge the lamps on it; one bar in `top` along Magmar's arms, 84 to 316,184 (61 to 88 high), did no visible harm |
| `0x65` | 2026-12-24 volcano | bugs 76 84; banks and walkways themselves good; three of its floors seen, 850,300 without the Boy |
| `0x66` | 2026-12-24 volcano | bug 82; the western shore good |
| `0x6E` | 2026-12-24 6b45488 | stairs still torn as in bug 43 (110 to 180,240 to 490), look again on a program with its repair; bugs 44 94 97 98; armour, carpets and torches good |
| `0x6F` | 2026-12-24 6b45488 | bugs 23 36 37 99; windows, curtains and chests very good; seen in an empty copy (the state is a scene in the hall of `0x6E`) |
| `0x70` | 2026-12-24 6b45488 | bugs 15 102; the covered walk in the west and the bridge in the east good |
| `0x71` | 2026-12-24 6b45488 | the stairs at 48,740 as in bug 43 before its repair; bugs 34 94 97 99 100 101; chambers, doors, carpets and windows good; needs `--frame 330` |
| `0x72` | 2026-12-24 6b45488 | bugs 34 86 94 97 99 104; stained glass on the carpet very good |
| `0x73` | 2026-12-24 6b45488 | bug 103; else clean, almost black as in 2D; needs `--frame 330` |
| `0x74` | 2026-12-24 6b45488 | bugs 15 44 105 107; torches, gratings, stairs and door good; seen in an empty copy (the scene keeps its text box) |
| `0x75` | 2026-12-24 6b45488 | sideways stairs in waves as in bug 43 before its repair, look again; bugs 15 34 35; windows, light and boilers very good |
| `0x76` | 2026-12-24 6b45488 | bugs 11 15; paths and hedges good |
| `0x77` | 2026-12-24 6b45488 | bugs 23 36 37 44 56 86; floor and carpet good; seen in an empty copy |
| `0x78` | 2026-12-24 6b45488 | the sideways flights as in bug 43 before its repair, look again; bugs 23 34 36 37; hearth, pennants, armour and front stairs good |
| `0x79` | 2026-12-24 6b45488 | bugs 105 106; floors, chests and moss good |
| `0x7A` | 2026-12-24 6b45488 | bugs 15 105 107; path, stairs and northern rock good |
| `0x7B` | 2026-12-24 6b45488 | bugs 23 32 42 110 111; market stalls, crates and people good |
| `0x7C` | 2026-12-24 6b45488 | bugs 23 110 111; battlements, stairs and flower beds good. The town is the worst place of the later game |
| `0x7D` | 2026-12-24 6b45488 | bugs 34 112 113; windows, hearth, carpets and furniture good; seen in an empty copy too (the scene holds the camera) |
| `0x7E` | 2026-12-24 6b45488 | bugs 97 (fans on side walls) 108 109 114; screens, vents and lasers good |
| `0x40` | 2026-12-24 6b45488 | bugs 15 17 64; path, reeds and wooden bridges good |
| `0x42` | 2026-12-24 6b45488 | bugs 97 115; the great machine, lifting beams and heaters very good |
| `0x43` | 2026-12-24 6b45488 | bugs 97 115; monitors, pipes and lift very good |
| `0x44` | 2026-12-24 6b45488 | walls between the catwalks as in bug 108 before its repair: at 556,540 the Boy cannot be seen, at 412,336 a sheet of metal beside him; look again, `0x7E` was repaired alone. Beam and plants good |
| `0x45` | 2026-12-24 6b45488 | bug 116; beam and floor good |
| `0x46` | 2026-12-24 6b45488 | bugs 112 115 116; the great apparatus in the west very good; seen in an empty copy (the scene keeps its text box) |
| `0x47` | 2026-12-24 6b45488 | bug 94; else clean, almost black as in 2D |
| `0x48` | 2026-12-24 6b45488 | bug 117; legs, ground and gangway rails good |
| `0x49` | 2026-12-24 6b45488 | bug 118; stairs and beam good |
| `0x4A` | 2026-12-24 6b45488 | bugs 44 58; floor, fans and steps good |
| `0x4B` | 2026-12-24 6b45488 | bug 119; rock and plates good. The light circle does not follow a Boy who is put somewhere: only places near 204,1524 can be judged |
| `0x4C` | 2026-12-24 6b45488 | bug 120; statues, water, gate and stairs very good |
| `0x4D` | 2026-12-24 6b45488 | clean, very good; one view (the scene holds the camera) |
| `0x4E` | 2026-12-24 6b45488 | bugs 16 32 121; ground, bushes, awning and flags good |
| `0x4F` | 2026-12-24 6b45488 | bugs 6 15 64; tree, caves, urns and the ravine itself good |
| `0x50` | 2026-12-24 6b45488 | flat as wanted: the mod draws nothing, the game's picture is shown |
| `0x52` | 2026-12-24 6b45488 | bug 65; else clean; one view (the scene holds the camera) |
| `0x53` | 2026-12-24 6b45488 | flat as wanted, as `0x50` |
| `0x54` | 2026-12-24 6b45488 | bugs 41 116 122, side walls as in bug 97 before its repair; stairs, chess floor and pipes good |
| `0x55` | 2026-12-24 6b45488 | bugs 29 123; blocks closed, joined and straight, spikes, gates, sarcophagi, statues, stepping stones and urns right: one of the best rooms |
| `0x56` | 2026-12-24 6b45488 | bugs 90 123; else as good as `0x55` |
| `0x57` | 2026-12-24 6b45488 | clean; only the foot of the wall at 630,400 bends a little beside the corner (stand at 584,712) |
| `0x58` | 2026-12-24 6b45488 | bug 116; statues, steps of the walls and the green slabs good |
| `0x5A` | 2026-12-24 6b45488 | bug 15; water, bank, ledge and pumpkins good; one view (the scene holds the camera) |
| `0x5D` | 2026-12-24 6b45488 | bugs 11 94; gates and rubble good |
| `0x5E` | 2026-12-24 6b45488 | bugs 44 99 124; chess floor, great stairs, crates and carpet good |
| `0x5F` | 2026-12-24 6b45488 | bugs 99 125 |
| `0x60` | 2026-12-24 6b45488 | bug 57; barrels, chests, candlesticks, stairs very good |
| `0x61` | 2026-12-24 6b45488 | flat as wanted: the mod draws nothing |
| `0x62` | 2026-12-24 6b45488 | bugs 126 127; people, straw, pennants, barrels good |
| `0x63` | 2026-12-24 6b45488 | bugs 36 128; the half with the curtains was not seen, the scene keeps the camera in the small room |
| `0x64` | 2026-12-24 6b45488 | bug 15; little pyramids, pillars, disc and pot good |
| `0x68` | 2026-12-24 6b45488 | bugs 32 64 130; cliffs, ways, ladders, caves, beach and lift good |
| `0x6A` | 2026-12-24 6b45488 | flat as wanted: the mod draws nothing |
| `0x6B` | 2026-12-24 6b45488 | bugs 11 15; path and falling water good. The eastern half has wrong tiles in the 2D picture as well, so this state cannot judge it |
| `0x6C` | 2026-12-24 6b45488 | bug 129; hedges, well and frame good, the northern half clean |
| `0x6D` | 2026-12-24 6b45488 | bugs 64 131; the boss stands out, the grating is flat above the water. The water is far brighter green than the near black of 2D. The daylight from above was not on any screen one can walk to in this state |
