/* The character of rooms nobody described yet (docs/renderer/world.md §4), read off their maps by eye: what the general rule cannot
 * know. Written by hand. { room, kind, x0, y0, x1, y1, pixels }: a rectangle of room pixels, all zero for the whole room; a later line
 * beats an earlier one. */
{ 0x0E, kRoughTall, 0, 0, 0, 0, 160 },   /* the hall and its windows */
{ 0x6F, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x10, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall of windows */
{ 0x11, kRoughTall, 0, 0, 0, 0, 160 },   /* hall with the great fire */
{ 0x78, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x15, kRoughSparks, 0, 0, 0, 0, 0 },   /* a test map of the game's makers: marks on a flat floor */
{ 0x16, kRoughDrop, 0, 0, 0, 0, 64 },   /* paths of bone over the dark */
{ 0x17, kRoughDrop, 0, 0, 0, 0, 64 },
{ 0x18, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall that is an insect */
{ 0x19, kRoughTall, 0, 0, 0, 0, 24 },   /* hedges */
{ 0x1A, kRoughDrop, 0, 0, 0, 0, 120 },   /* stairs between pillars */
{ 0x21, kRoughTall, 0, 0, 0, 0, 144 },   /* the cliff beside the waterfall, */
{ 0x21, kRoughFace, 176, 0, 272, 144, 0 },   /* the waterfall */
{ 0x21, kRoughFace, 160, 96, 176, 144, 0 },
{ 0x27, kRoughFlat, 96, 224, 672, 656, 0 },   /* the ground between them */
{ 0x27, kRoughPit, 96, 224, 672, 656, 56, 1 << 1 | 1 << 3 | 1 << 4 },   /* pits full of bones */
{ 0x2E, kRoughTall, 0, 0, 0, 0, 128 },   /* cave under a cliff */
{ 0x37, kRoughSky, 0, 0, 0, 0, 32 },   /* the wooden towers */
{ 0x39, kRoughFace, 0, 0, 704, 372, 0 },   /* the sky behind the wall */
{ 0x39, kRoughFace, 495, 0, 600, 500, 0 },   /* the tower */
{ 0x48, kRoughDrop, 0, 0, 0, 0, 96 },   /* platforms on legs */
{ 0x49, kRoughDrop, 0, 190, 960, 736, 48 },   /* gratings over machines */
{ 0x4F, kRoughTall, 0, 0, 0, 0, 128 },   /* cliffs */
{ 0x50, kRoughPicture, 0, 0, 0, 0, 0 },   /* a sky and nothing else */
{ 0x53, kRoughPicture, 0, 0, 0, 0, 0 },   /* a river that rushes by */
{ 0x5D, kRoughTall, 0, 0, 0, 0, 120 },   /* the gate */
{ 0x60, kRoughTall, 0, 0, 0, 0, 130 },   /* cellar */
{ 0x61, kRoughPicture, 0, 0, 0, 0, 0 },   /* a skyline */
{ 0x62, kRoughTall, 0, 0, 0, 0, 120 },   /* the ramparts */
{ 0x7B, kRoughTall, 0, 0, 0, 0, 120 },
{ 0x7C, kRoughTall, 0, 0, 0, 0, 120 },
{ 0x64, kRoughTall, 0, 0, 0, 0, 128 },   /* cave under a cliff */
{ 0x66, kRoughFlat, 290, 0, 768, 608, 0 },   /* swamp from here on: grass and water are even, only reeds stand */
{ 0x67, kRoughLow, 0, 180, 1376, 1168, 0 },   /* the ground among the tar */
{ 0x67, kRoughTar, 0, 0, 0, 0, 1 },
{ 0x67, kRoughCliff, 0, 0, 0, 0, 48 },
{ 0x67, kRoughLevel, 560, 740, 0, 0, 0 },
{ 0x67, kRoughStone, 1 << 4, 1 << 6 | 1 << 1, 2, 1, 48 },   /* plateaus; the sand between them runs out into the mud */
{ 0x67, kRoughLevel, 110, 60, 0, 0, 0 },
{ 0x67, kRoughLevel, 200, 50, 0, 0, 48 },
{ 0x67, kRoughLevel, 272, 20, 0, 0, 48 },
{ 0x67, kRoughLevel, 500, 135, 0, 0, 48 },
{ 0x67, kRoughLevel, 290, 400, 0, 0, 48 },
{ 0x67, kRoughLevel, 30, 60, 0, 0, 48 },
{ 0x67, kRoughLevel, 24, 600, 0, 0, 48 },
{ 0x67, kRoughLevel, 40, 740, 0, 0, 48 },
{ 0x67, kRoughLevel, 600, 450, 0, 0, 48 },
{ 0x67, kRoughLevel, 1120, 120, 0, 0, 48 },
{ 0x67, kRoughLevel, 1290, 60, 0, 0, 48 },
{ 0x67, kRoughLevel, 1290, 10, 0, 0, 48 },
{ 0x67, kRoughLevel, 1360, 420, 0, 0, 48 },
{ 0x67, kRoughLevel, 800, 16, 0, 0, 96 },
{ 0x67, kRoughGiant, 7, 1 << 4 | 1 << 6, 1, 1, 48 },   /* the great bug: */
{ 0x67, kRoughShell, 912, 72, 1072, 192, 76 },   /* its head, */
{ 0x67, kRoughShell, 864, 192, 1136, 640, 104 },   /* what bears the legs, */
{ 0x67, kRoughShell, 816, 640, 1168, 976, 128 },   /* and the rest */
{ 0x67, kRoughLeg, 624, 368, 928, 464, 48 },
{ 0x67, kRoughLeg, 624, 448, 928, 548, 48 },
{ 0x67, kRoughLeg, 720, 544, 928, 616, 48 },
{ 0x67, kRoughLeg, 1056, 368, 1312, 464, 48 },
{ 0x67, kRoughLeg, 1056, 448, 1312, 548, 48 },
{ 0x67, kRoughLeg, 1056, 544, 1312, 640, 48 },
{ 0x67, kRoughPlane, 592, 330, 1376, 1168, 0, 2 },   /* who walks in the mud, also beneath the bug's legs */
{ 0x67, kRoughLimb, 592, 548, 736, 720, 48 },   /* the one leg that reaches the ground */
{ 0x68, kRoughTall, 0, 0, 0, 0, 128 },   /* ship before a cliff */
{ 0x6A, kRoughPicture, 0, 0, 0, 0, 0 },   /* a waterfall one falls down */
{ 0x6D, kRoughTall, 0, 0, 0, 0, 176 },   /* the bottom of a well, */
{ 0x6D, kRoughWell, 128, 276, 304, 452, 0 },   /* its mouth high above, */
{ 0x6D, kRoughGrate, 0, 216, 416, 656, 12, 1 << 3 },   /* a grating over the water, */
{ 0x6D, kRoughBody, 162, 320, 254, 378, 40, 1 << 1 },   /* and who lives there: the shell, */
{ 0x6D, kRoughBody, 174, 368, 242, 412, 22, 1 << 1 },   /* the neck, */
{ 0x6D, kRoughBody, 160, 394, 256, 442, 30, 1 << 1 },   /* the claws */
{ 0x6D, kRoughBody, 188, 398, 228, 440, 40, 1 << 1 },   /* and the head */
{ 0x75, kRoughDrop, 130, 147, 355, 450, 96 },   /* the shaft beside the stairs */
/* Terraces (docs/renderer/terraces.md). A level is a point of the floor; a ramp climbs from its low end to its high end. */
{ 0x25, kRoughCliff, 0, 0, 0, 0, 64 },   /* the village on its hill: the lowest ground, the middle, the right-hand fire, the upper huts */
{ 0x25, kRoughLevel, 560, 700, 0, 0, 0 },
{ 0x25, kRoughLevel, 400, 545, 0, 0, 24 },
{ 0x25, kRoughRamp, 340, 392, 456, 440, 40 },
{ 0x25, kRoughRamp, 456, 432, 560, 484, 28 },
{ 0x5B, kRoughCliff, 0, 0, 0, 0, 48 },   /* the sand below, a path over the cliff, rock in the south-east */
{ 0x5B, kRoughLevel, 620, 300, 0, 0, 0 },
{ 0x5B, kRoughRampEast, 624, 96, 704, 176, 48 },
{ 0x5B, kRoughRampWest, 500, 100, 600, 160, 48 },
{ 0x5B, kRoughFlat, 264, 200, 356, 256, 0 },   /* a bank of roots: painted low, nothing lies on top of it */
{ 0x5B, kRoughFlat, 600, 496, 900, 768, 0 },   /* rock as even as the path beside it, also where nobody walks */
{ 0x59, kRoughCliff, 0, 0, 0, 0, 48 },   /* a canyon of sand between rocks one walks on */
{ 0x59, kRoughStone, 1 << 2, 1 << 1, 1, 1, 48 },
{ 0x59, kRoughLevel, 330, 540, 0, 0, 0 },
{ 0x59, kRoughLevel, 508, 300, 0, 0, 0 },
{ 0x59, kRoughRamp, 496, 200, 576, 232, 48 },   /* through the cave */
{ 0x59, kRoughRamp, 128, 1056, 176, 1120, 48 },
{ 0x59, kRoughLevel, 10, 10, 0, 0, 96 },
{ 0x59, kRoughLevel, 24, 170, 0, 0, 48 },
{ 0x59, kRoughLevel, 780, 230, 0, 0, 48 },
{ 0x59, kRoughLevel, 700, 200, 0, 0, 48 },
{ 0x59, kRoughLevel, 90, 480, 0, 0, 48 },
{ 0x59, kRoughLevel, 200, 990, 0, 0, 48 },
{ 0x59, kRoughLevel, 130, 1200, 0, 0, 48 },
{ 0x59, kRoughLevel, 610, 760, 0, 0, 48 },
{ 0x59, kRoughLevel, 450, 745, 0, 0, 48 },
{ 0x59, kRoughLevel, 650, 1170, 0, 0, 48 },
{ 0x59, kRoughLevel, 24, 360, 0, 0, 48 },
{ 0x59, kRoughLevel, 40, 380, 0, 0, 48 },
{ 0x59, kRoughLow, 432, 328, 536, 416, 0 },   /* rubble across the way out of the cave */
{ 0x07, kRoughCliff, 0, 0, 0, 0, 48 },   /* sand on both banks of the river, rock and jungle above it */
{ 0x07, kRoughLevel, 100, 304, 0, 0, 0 },
{ 0x07, kRoughLevel, 464, 184, 0, 0, 0 },
{ 0x07, kRoughLevel, 336, 0, 0, 0, 0 },   /* gaps of the path under the edge of the rock */
{ 0x07, kRoughLevel, 368, 240, 0, 0, 0 },
{ 0x07, kRoughLevel, 352, 272, 0, 0, 0 },
{ 0x07, kRoughLevel, 464, 192, 0, 0, 0 },
{ 0x07, kRoughLevel, 560, 160, 0, 0, 0 },
{ 0x07, kRoughFlat, 336, 368, 352, 400, 0 },   /* sand beside the rock's corner */
{ 0x07, kRoughPost, 76, 28, 100, 112, 112 },   /* two posts and the rope between them */
{ 0x07, kRoughPost, 428, 28, 452, 112, 112 },
{ 0x07, kRoughPost, 100, 40, 336, 52, 112 },
{ 0x07, kRoughPost, 360, 40, 428, 52, 112 },
{ 0x07, kRoughPost, 336, 44, 360, 48, 112 },
{ 0x07, kRoughFlat, 184, 0, 356, 56, 0 },   /* the river and the stones of its banks: no cliffs */
{ 0x07, kRoughFlat, 160, 48, 336, 400, 0 },
{ 0x07, kRoughFlat, 160, 400, 392, 416, 0 },
{ 0x07, kRoughFlat, 160, 416, 440, 448, 0 },
{ 0x07, kRoughFlat, 160, 448, 464, 512, 0 },
{ 0x07, kRoughFlat, 192, 512, 448, 672, 0 },
{ 0x07, kRoughFlat, 400, 536, 592, 672, 0 },
{ 0x69, kRoughCliff, 0, 0, 0, 0, 48 },   /* a path that winds up a hill, and the temple on top in steps */
{ 0x69, kRoughLevel, 400, 1100, 0, 0, 0 },
{ 0x69, kRoughRamp, 224, 896, 256, 960, 48 },   /* the ladder */
{ 0x69, kRoughRamp, 448, 900, 640, 1040, 48 },
{ 0x69, kRoughRamp, 624, 690, 744, 780, 48 },
{ 0x69, kRoughRamp, 160, 570, 288, 640, 48 },
{ 0x69, kRoughLevel, 480, 650, 0, 0, 96 },
{ 0x69, kRoughLevel, 300, 536, 0, 0, 144 },
{ 0x69, kRoughLevel, 652, 1080, 0, 0, 0 },   /* the ground in the east, the clearings by the caves */
{ 0x69, kRoughLevel, 836, 1052, 0, 0, 0 },
{ 0x69, kRoughLevel, 68, 976, 0, 0, 0 },
{ 0x69, kRoughLevel, 304, 1040, 0, 0, 0 },
{ 0x69, kRoughLevel, 216, 740, 0, 0, 48 },
{ 0x69, kRoughLevel, 388, 448, 0, 0, 192 },   /* the temple */
{ 0x69, kRoughLevel, 624, 436, 0, 0, 192 },
{ 0x69, kRoughLevel, 416, 304, 0, 0, 240 },
{ 0x69, kRoughLevel, 688, 296, 0, 0, 240 },
{ 0x69, kRoughLevel, 400, 240, 0, 0, 288 },
{ 0x69, kRoughLevel, 688, 212, 0, 0, 288 },
{ 0x69, kRoughLevel, 776, 208, 0, 0, 288 },
{ 0x69, kRoughLevel, 480, 176, 0, 0, 336 },
{ 0x69, kRoughLevel, 604, 88, 0, 0, 384 },
/* How many of the room's kinds of cells are grass to be cut: they come first. */
{ 0x05, kRoughGrass, 0, 0, 0, 0, 9 },
{ 0x07, kRoughGrass, 0, 0, 0, 0, 7 },
{ 0x36, kRoughGrass, 0, 0, 0, 0, 5 },
{ 0x38, kRoughGrass, 0, 0, 0, 0, 72 },
{ 0x41, kRoughGrass, 0, 0, 0, 0, 29 },
{ 0x5B, kRoughGrass, 0, 0, 0, 0, 17 },
{ 0x69, kRoughGrass, 0, 0, 0, 0, 29 },
/* The volcano: its colours tell lava, crust and pipes (ground) from walls and from the grey rock one walks on. Palettes as bits. */
{ 0x3B, kRoughCliff, 0, 0, 0, 0, 48, 0 },
{ 0x3B, kRoughLow, 0, 0, 0, 0, 0, 1 << 1 | 1 << 3 },   /* lava, its crust, the way out */
{ 0x3B, kRoughRock, 0, 0, 0, 0, 0, 1 << 4 },
{ 0x3B, kRoughLow, 0, 1088, 480, 1456, 0, 0 },   /* the black in front */
{ 0x3B, kRoughLow, 480, 1184, 896, 1456, 0, 0 },
{ 0x3B, kRoughLow, 1072, 1184, 1280, 1456, 0, 0 },
{ 0x3B, kRoughLow, 896, 1296, 976, 1456, 0, 1 << 2 | 1 << 3 },
{ 0x3B, kRoughLow, 1024, 1296, 1072, 1456, 0, 1 << 2 | 1 << 3 },
{ 0x3B, kRoughTall, 0, 0, 1280, 208, 112, 1 << 2 },   /* the wall in the back */
{ 0x3B, kRoughTall, 1200, 0, 1280, 340, 112, 1 << 2 },
{ 0x3B, kRoughPlane, 0, 0, 0, 0, 0, 2 },   /* who walks on the crust, also through the tunnels */
{ 0x3B, kRoughRamp, 344, 432, 432, 568, 48, 0 },
{ 0x3B, kRoughRampNorthWest, 408, 320, 544, 500, 48, 0 },
{ 0x3B, kRoughRamp, 432, 432, 480, 568, 48, 0 },   /* the lower end of the one before */
{ 0x3B, kRoughLevel, 736, 504, 892, 560, 48, 0 },   /* the next plateau, in the same rectangle */
{ 0x3B, kRoughRamp, 880, 312, 976, 372, 48, 0 },   /* before the next one, whose rectangle it is in */
{ 0x3B, kRoughRampNorthWest, 780, 312, 1024, 548, 48, 0 },
{ 0x3B, kRoughRampNorthEast, 380, 584, 480, 684, 48, 0 },
{ 0x3B, kRoughLevel, 872, 680, 956, 720, 48, 0 },   /* the plateau beside its ramp */
{ 0x3B, kRoughRampNorthEast, 872, 680, 1024, 800, 48, 0 },
{ 0x3F, kRoughCliff, 0, 0, 0, 0, 72, 0 },
{ 0x3F, kRoughLow, 0, 0, 0, 0, 0, 1 << 2 },   /* lava and crust */
{ 0x3F, kRoughLow, 0, 480, 384, 592, 0, 0 },   /* the black in front */
{ 0x3F, kRoughPipe, 0, 240, 384, 592, 24, 1 << 1 },   /* the grid of pipes one walks on, over the lava */
{ 0x3F, kRoughThing, 80, 0, 304, 240, 184, 1 << 1 },   /* Magmar */
{ 0x3F, kRoughThing, 116, 200, 132, 236, 236, 1 << 2 },   /* the black shafts of his feet */
{ 0x3F, kRoughThing, 252, 200, 268, 236, 236, 1 << 2 },
{ 0x3F, kRoughThing, 88, 156, 104, 184, 186, 1 << 2 },
{ 0x3F, kRoughThing, 280, 156, 296, 184, 186, 1 << 2 },
{ 0x3F, kRoughFoot, 144, 0, 240, 168, 184, 0 },   /* his body, */
{ 0x3F, kRoughFoot, 84, 160, 108, 192, 186, 0 },   /* the feet behind, */
{ 0x3F, kRoughFoot, 276, 160, 300, 192, 186, 0 },
{ 0x3F, kRoughFoot, 108, 200, 144, 240, 236, 0 },   /* the feet in front */
{ 0x3F, kRoughFoot, 240, 200, 276, 240, 236, 0 },
{ 0x3F, kRoughPipe, 182, 160, 202, 240, 24, 1 << 1 },   /* the way up to him */
/* Small pits of lava, full to four pixels below their edge. */
{ 0x3C, kRoughLow, 0, 0, 0, 0, 4, 1 << 7 },
/* Gutters and tanks on one level over lava rock, and round pipes that dive under them where two cross. */
{ 0x3D, kRoughCliff, 0, 0, 0, 0, 48, 0 },
{ 0x3D, kRoughShade, 0, 0, 0, 0, 0x3D, 0 },
{ 0x3D, kRoughLow, 0, 0, 0, 0, 0, 1 << 4 | 1 << 7 },
{ 0x3D, kRoughRock, 0, 0, 0, 0, 16, 1 << 2 | 1 << 3 | 1 << 6 },
{ 0x3D, kRoughDip, 384, 336, 424, 448, 26, 0 },
{ 0x3D, kRoughDip, 464, 352, 576, 416, 26, 0 },
{ 0x3D, kRoughDip, 120, 464, 216, 528, 26, 0 },
{ 0x3D, kRoughDip, 216, 464, 312, 528, 26, 0 },
{ 0x3D, kRoughDip, 240, 688, 288, 800, 26, 0 },
{ 0x3D, kRoughDip, 496, 688, 544, 800, 26, 0 },
{ 0x3D, kRoughDip, 608, 688, 656, 800, 26, 0 },
{ 0x3D, kRoughDip, 1056, 576, 1168, 640, 26, 0 },
{ 0x3D, kRoughDip, 1056, 848, 1168, 912, 26, 0 },
/* The swamp of wooden walkways on dead trees: wood, treetops and ladders have a palette of their own, all else is grass and water below. */
{ 0x65, kRoughCliff, 0, 0, 0, 0, 64, 0 },
{ 0x65, kRoughLow, 0, 0, 0, 0, 0, 0x7E },
{ 0x65, kRoughRock, 0, 0, 0, 0, 8, 1 << 7 },
{ 0x65, kRoughPlane, 0, 0, 0, 0, 0, 2 },   /* who walks through the grass, also beneath the wood */
{ 0x65, kRoughLevel, 1096, 936, 1144, 1088, 0, 0 },   /* a plank from grass to grass */
{ 0x65, kRoughRamp, 104, 728, 152, 968, 64, 0 },   /* the ladders */
{ 0x65, kRoughRamp, 712, 728, 760, 808, 64, 0 },
{ 0x65, kRoughRamp, 920, 872, 968, 1016, 64, 0 },
{ 0x65, kRoughRamp, 968, 280, 1016, 406, 64, 0 },
{ 0x65, kRoughRamp, 616, 1248, 664, 1396, 64, 0 },
{ 0x24, kRoughHall, 0, 0, 1136, 592, 64 },   /* halls stamped into stone; between them a chasm under open sky */
{ 0x24, kRoughHall, 0, 736, 1136, 1600, 64 },
{ 0x24, kRoughGap, 144, 624, 1136, 736, 250 },
{ 0x24, kRoughGap, 352, 736, 528, 776, 250 },
{ 0x24, kRoughGap, 544, 736, 624, 776, 250 },
{ 0x24, kRoughGap, 736, 736, 1008, 776, 250 },
{ 0x29, kRoughHall, 0, 288, 672, 1120, 104 },
{ 0x29, kRoughGap, 112, 144, 192, 196, 250 },   /* down to a ledge, */
{ 0x29, kRoughGap, 112, 196, 192, 216, 0 },
{ 0x29, kRoughGap, 112, 216, 192, 276, 250 },   /* and on */
{ 0x29, kRoughGap, 192, 144, 288, 276, 250 },
{ 0x29, kRoughGap, 288, 172, 384, 276, 250 },
{ 0x29, kRoughGap, 384, 144, 560, 276, 250 },
{ 0x2D, kRoughHall, 0, 0, 0, 0, 104 },
{ 0x2D, kRoughGap, 256, 604, 304, 712, 250 },
{ 0x2F, kRoughFlat, 288, 432, 352, 448, 0 },   /* a plank across a dug hole, */
{ 0x2F, kRoughFlat, 176, 560, 272, 576, 0 },
{ 0x2F, kRoughCut, 254, 369, 240, 448, 20 },   /* and the holes, where bones were dug up */
{ 0x2F, kRoughCut, 398, 352, 385, 431, 20 },
{ 0x2F, kRoughCut, 176, 449, 160, 527, 20 },
{ 0x2F, kRoughCut, 321, 432, 305, 511, 20 },
{ 0x2F, kRoughCut, 240, 513, 225, 590, 20 },
{ 0x2F, kRoughCut, 384, 496, 366, 574, 20 },
{ 0x2F, kRoughCut, 464, 416, 448, 495, 20 },
{ 0x4F, kRoughEdge, 196, 58, 212, 62, 250 },   /* the far side of a ravine */
{ 0x4F, kRoughEdge, 212, 62, 224, 49, 250 },
{ 0x4F, kRoughEdge, 224, 49, 240, 48, 250 },
{ 0x4F, kRoughEdge, 240, 48, 256, 66, 250 },
{ 0x4F, kRoughEdge, 256, 66, 272, 78, 250 },
{ 0x4F, kRoughEdge, 272, 78, 308, 78, 250 },
{ 0x4F, kRoughEdge, 308, 78, 320, 62, 250 },
{ 0x4F, kRoughEdge, 320, 62, 352, 62, 250 },
{ 0x4F, kRoughEdge, 352, 62, 384, 78, 250 },
{ 0x4F, kRoughEdge, 384, 78, 400, 62, 250 },
{ 0x4F, kRoughEdge, 400, 62, 416, 62, 250 },
{ 0x4F, kRoughEdge, 416, 62, 432, 46, 250 },
{ 0x4F, kRoughEdge, 432, 46, 448, 44, 250 },
{ 0x0E, kRoughWindow, 194, 66, 222, 160, 0 },   /* the hall's tall windows */
{ 0x0E, kRoughWindow, 242, 48, 302, 160, 0 },
{ 0x0E, kRoughWindow, 322, 66, 350, 160, 0 },
{ 0x0F, kRoughWindow, 184, 18, 216, 52, 0 },   /* two in each of the small rooms in the north */
{ 0x0F, kRoughWindow, 264, 18, 296, 52, 0 },
{ 0x0F, kRoughWindow, 456, 18, 488, 52, 0 },
{ 0x0F, kRoughWindow, 536, 18, 568, 52, 0 },
{ 0x0F, kRoughWindow, 712, 18, 744, 52, 0 },
{ 0x0F, kRoughWindow, 792, 18, 824, 52, 0 },
{ 0x10, kRoughWindow, 80, 32, 111, 146, 0 },   /* stained glass */
{ 0x10, kRoughWindow, 128, 32, 159, 146, 0 },
{ 0x10, kRoughWindow, 176, 17, 208, 146, 0 },
{ 0x10, kRoughWindow, 225, 32, 256, 146, 0 },
{ 0x10, kRoughWindow, 273, 32, 304, 146, 0 },
{ 0x14, kRoughWindow, 224, 22, 240, 80, 0 },   /* two openings above the stairs */
{ 0x14, kRoughWindow, 272, 22, 288, 80, 0 },
{ 0x14, kRoughTube, 208, 8, 224, 96, 2, 1 << 1 },   /* pipes: before the northern wall, */
{ 0x14, kRoughTube, 240, 20, 256, 64, 34, 1 << 1 },
{ 0x14, kRoughTube, 256, 36, 272, 80, 18, 1 << 1 },
{ 0x14, kRoughTube, 288, 20, 304, 76, 22, 1 << 1 },
{ 0x14, kRoughTube, 144, 112, 160, 188, 8, 1 << 1 },   /* at the sides, */
{ 0x14, kRoughTube, 336, 112, 352, 224, 0, 1 << 1 },
{ 0x14, kRoughTube, 352, 112, 368, 224, 0, 1 << 1 },
{ 0x14, kRoughTube, 192, 320, 208, 400, 0, 1 << 1 },   /* beside the stairs, */
{ 0x14, kRoughTube, 144, 368, 192, 400, 0, 1 << 1 },
{ 0x14, kRoughTube, 136, 448, 176, 480, 0, 1 << 1 },   /* and below them */
{ 0x14, kRoughTube, 336, 448, 376, 480, 0, 1 << 1 },
{ 0x1F, kRoughBlock, 288, 208, 352, 288, -16 },   /* the pale slab before the bridge */
{ 0x0E, kRoughBlock, 192, 240, 352, 304, 16 },   /* the table, */
{ 0x0E, kRoughCard, 208, 288, 224, 319, 0 },   /* its chairs in the south, */
{ 0x0E, kRoughCard, 240, 288, 256, 319, 0 },
{ 0x0E, kRoughCard, 288, 288, 304, 319, 0 },
{ 0x0E, kRoughCard, 320, 288, 336, 319, 0 },
{ 0x0E, kRoughCard, 208, 224, 224, 240, 8 },   /* and in the north: the table hides their feet; */
{ 0x0E, kRoughCard, 240, 224, 256, 240, 8 },
{ 0x0E, kRoughCard, 288, 224, 304, 240, 8 },
{ 0x0E, kRoughCard, 260, 210, 284, 240, 8 },   /* the throne; */
{ 0x0E, kRoughCard, 208, 272, 224, 288, 16 },   /* what stands on it: a bowl, */
{ 0x0E, kRoughCard, 288, 256, 303, 272, 16 },   /* bottles, */
{ 0x0E, kRoughCard, 303, 256, 320, 272, 16 },   /* another bowl, */
{ 0x0E, kRoughCard, 256, 256, 272, 272, 16 },   /* a stone */
{ 0x0E, kRoughCard, 176, 176, 192, 207, 0 },   /* chairs at the wall */
{ 0x0E, kRoughCard, 352, 176, 368, 207, 0 },
{ 0x0E, kRoughCard, 368, 176, 384, 207, 0 },
