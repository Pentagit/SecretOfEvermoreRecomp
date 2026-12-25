/* The character of rooms nobody described yet (docs/renderer/world.md §4), read off their maps by eye: what the general rule cannot
 * know. Written by hand. { room, kind, x0, y0, x1, y1, pixels }: a rectangle of room pixels, all zero for the whole room; a later line
 * beats an earlier one. */
{ 0x0E, kRoughTall, 0, 0, 0, 0, 160 },   /* the hall and its windows */
{ 0x6F, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x10, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall of windows */
{ 0x11, kRoughTall, 0, 0, 0, 0, 160 },   /* hall with the great fire */
{ 0x78, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x15, kRoughSparks, 0, 0, 0, 0, 0 },   /* a test map of the game's makers: marks on a flat floor */
{ 0x18, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall that is an insect */
{ 0x18, kRoughFace, 64, 32, 320, 208, 0 },   /* the insect, one upright front */
{ 0x18, kRoughFace, 64, 240, 80, 272, 0 },   /* the tips of their roots */
{ 0x18, kRoughFace, 304, 240, 320, 272, 0 },
{ 0x18, kRoughFlat, 0, 272, 384, 512, 0 },   /* the floor with its fringed edges */
{ 0x18, kRoughSparks, 0, 272, 384, 512, 0 },   /* and the pods on it no boulders */
{ 0x18, kRoughFace, 0, 32, 48, 272, 0 },   /* the outer legs stand further south, and the rock above them on the same foot: between the two it was drawn out into streaks. */
{ 0x18, kRoughFace, 336, 32, 384, 272, 0 },
{ 0x18, kRoughFace, 48, 32, 64, 208, 0 },   /* The seam lies in the dark rock, not in the red leg beside it */
{ 0x18, kRoughFace, 320, 32, 336, 208, 0 },
{ 0x18, kRoughFace, 48, 176, 64, 272, 0 },
{ 0x18, kRoughFace, 320, 176, 336, 272, 0 },
{ 0x19, kRoughTall, 0, 0, 0, 0, 24 },   /* hedges */
{ 0x19, kRoughDrop, 0, 0, 176, 480, 72 },   /* the maze lies on a rock: its sides fall away, */
{ 0x19, kRoughDrop, 0, 556, 176, 1056, 72 },
{ 0x19, kRoughDrop, 1104, 336, 1184, 400, 72 },
{ 0x19, kRoughDrop, 1028, 400, 1184, 480, 72 },
{ 0x19, kRoughDrop, 1028, 556, 1184, 1056, 72 },
{ 0x19, kRoughDrop, 176, 908, 560, 1056, 72 },
{ 0x19, kRoughDrop, 560, 1008, 688, 1056, 72 },
{ 0x19, kRoughDrop, 688, 908, 1028, 1056, 72 },
{ 0x19, kRoughGap, 0, 236, 96, 480, 0 },   /* the dark wood lies at its foot, */
{ 0x19, kRoughGap, 0, 720, 48, 1056, 0 },
{ 0x19, kRoughGap, 48, 816, 112, 1056, 0 },
{ 0x19, kRoughGap, 112, 976, 176, 1056, 0 },
{ 0x19, kRoughGap, 1152, 720, 1184, 1056, 0 },
{ 0x19, kRoughGap, 1104, 944, 1152, 1056, 0 },
{ 0x19, kRoughPost, 0, 236, 96, 480, 156 },   /* and its crowns on BG1 sink below it */
{ 0x19, kRoughPost, 96, 416, 112, 464, 336 },
{ 0x19, kRoughPost, 0, 720, 48, 1056, 640 },
{ 0x19, kRoughPost, 48, 816, 112, 1056, 736 },
{ 0x19, kRoughPost, 112, 976, 176, 1056, 896 },
{ 0x19, kRoughPost, 1152, 720, 1184, 1056, 640 },
{ 0x19, kRoughPost, 1104, 944, 1152, 1056, 864 },
{ 0x19, kRoughDrop, 1088, 480, 1184, 556, 72 },   /* where the eastern bridge is missing; */
{ 0x19, kRoughFlat, 1088, 480, 1184, 556, 0, 1 << 4 },   /* its railings, once it is there */
{ 0x21, kRoughTall, 0, 0, 0, 0, 144 },   /* the cliff beside the waterfall, */
{ 0x21, kRoughFace, 176, 0, 272, 144, 0 },   /* the waterfall */
{ 0x21, kRoughFace, 160, 96, 176, 144, 0 },
{ 0x21, kRoughFace, 128, 112, 160, 192, 0 },   /* the rock's edge between the path and the pool */
{ 0x21, kRoughFlat, 208, 260, 272, 304, 0 },   /* the rocks in the southern corner */
{ 0x21, kRoughTree, 0, 112, 48, 224, 0, 1 << 2 },   /* the black trees at the western border stand upright: mist lay across the crown with a straight edge */
{ 0x21, kRoughTree, 0, 224, 112, 304, 0, 1 << 2 },
{ 0x21, kRoughHeaven, 64, 64, 112, 108, 0 },   /* the cave's dark: no mist and no lamp in it */
{ 0x27, kRoughFlat, 96, 224, 672, 656, 0 },   /* the ground between them */
{ 0x27, kRoughFlat, 624, 640, 704, 688, 0, 1 << 2 | 1 << 3 },   /* ribs half in the leaves */
{ 0x27, kRoughFlat, 368, 112, 432, 176, 0, 1 << 1 },   /* the dark under the great skull is ground, no pillar */
{ 0x27, kRoughPit, 96, 224, 672, 656, 56, 1 << 1 | 1 << 3 | 1 << 4 },   /* pits full of bones */
{ 0x27, kRoughGap, 384, 112, 416, 128, 0 },   /* the dark under the great skull is level ground: it stood up as black sheets. (The old Flat line there, with 1 << 1, never met it: its colour is on BG2) */
{ 0x27, kRoughGap, 368, 144, 384, 176, 0 },
{ 0x27, kRoughGap, 416, 144, 432, 176, 0 },
{ 0x27, kRoughTree, 352, 64, 448, 208, 0, 1 << 5 },   /* the great skull stands upright in one piece: long spikes ran out of its cheeks */
{ 0x2E, kRoughTall, 0, 0, 0, 0, 128 },   /* cave under a cliff */
{ 0x37, kRoughSky, 0, 0, 0, 0, 32 },   /* the wooden towers */
{ 0x37, kRoughHeaven, 0, 0, 0, 0, 0, 1 << 5 },   /* the painted sky: no lamp, no shadow on it */
{ 0x37, kRoughFlat, 0, 0, 0, 0, 0, 1 << 2 | 1 << 7 },   /* the frayed planks, the stairs, the ropes and the leaves of BG1 are level with the floors */
{ 0x37, kRoughSparks, 0, 1664, 144, 1808, 0 },   /* the wood's edge before the sky and the leaves at the towers' feet lie flat: they flew about as shreds */
{ 0x37, kRoughSparks, 288, 1712, 400, 1808, 0 },
{ 0x37, kRoughSparks, 560, 1712, 656, 1808, 0 },
{ 0x37, kRoughSparks, 832, 1712, 896, 1808, 0 },
{ 0x37, kRoughSparks, 176, 1824, 288, 1872, 0 },
{ 0x37, kRoughSparks, 400, 1824, 528, 1872, 0 },
{ 0x37, kRoughSparks, 704, 1840, 832, 1872, 0 },
{ 0x37, kRoughSparks, 464, 528, 528, 624, 0 },   /* the two walls with a door, half on BG1, half on BG2: level like the other walls here */
{ 0x37, kRoughSparks, 464, 1552, 544, 1648, 0 },
{ 0x39, kRoughFace, 0, 0, 704, 372, 0 },   /* the sky behind the wall */
{ 0x39, kRoughFace, 495, 0, 600, 500, 0 },   /* the tower */
{ 0x39, kRoughHeaven, 0, 0, 496, 372, 1 },   /* the painted sky and the plants before it: lamps turned them blue and yellow */
{ 0x39, kRoughHeaven, 600, 0, 704, 372, 1 },
{ 0x49, kRoughHall, 0, 0, 0, 0, 112 },   /* a hall with girders and pipes on the ground: even, whatever blocks the way */
{ 0x49, kRoughFlat, 32, 176, 928, 736, 0 },
{ 0x49, kRoughFlat, 80, 160, 432, 176, 0 },
{ 0x49, kRoughFlat, 560, 160, 912, 176, 0 },
{ 0x49, kRoughFlat, 96, 144, 224, 160, 0 },
{ 0x49, kRoughFlat, 288, 144, 416, 160, 0 },
{ 0x49, kRoughFlat, 576, 144, 704, 160, 0 },
{ 0x49, kRoughFlat, 768, 144, 896, 160, 0 },
{ 0x49, kRoughBeam, 480, 0, 512, 192, 0 },
{ 0x49, kRoughBlock, 208, 272, 288, 368, 80 },   /* three machines, */
{ 0x49, kRoughBlock, 288, 288, 336, 368, 64 },
{ 0x49, kRoughBlock, 656, 304, 784, 432, 80 },
{ 0x49, kRoughBlock, 96, 528, 176, 624, 80 },
{ 0x49, kRoughCard, 96, 512, 160, 528, 80 },
{ 0x49, kRoughTube, 192, 288, 224, 400, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 320, 288, 352, 400, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 624, 304, 656, 432, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 784, 304, 816, 432, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 720, 384, 752, 464, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 752, 384, 784, 464, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 80, 528, 96, 624, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 176, 528, 192, 624, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughTube, 448, 64, 464, 208, 0, 1 << 1 | 1 << 4 },   /* at the lifting beam */
{ 0x49, kRoughTube, 528, 64, 544, 208, 0, 1 << 1 | 1 << 4 },
{ 0x49, kRoughSide, 224, 48, 272, 144, 0 },   /* the plates of the northern wall: the side walls were black */
{ 0x49, kRoughCard, 528, 608, 560, 656, 0, 1 << 2 },   /* the rocket in its crater */
{ 0x50, kRoughPicture, 0, 0, 0, 0, 0 },   /* a sky and nothing else */
{ 0x52, kRoughHeaven, 0, 0, 0, 0, 1 },   /* a painted mountain country: no lamp, no shadow */
{ 0x52, kRoughBlock, 256, 156, 260, 160, 0 },   /* the peak in the east is one piece: it fell into hovering blocks. The dot of ground leaves the sky behind it as it is */
{ 0x52, kRoughCard, 256, 32, 416, 160, 1, 1 << 1 },   /* 1 high, so that the sky beside it goes on behind it, not the black filler of BG2 */
{ 0x52, kRoughGap, 256, 80, 320, 160, 160 },   /* the pieces of rock BG2 has behind it lie back like the sky: they stood before it as blocks */
{ 0x53, kRoughPicture, 0, 0, 0, 0, 0 },   /* a river that rushes by */
{ 0x5D, kRoughTall, 0, 0, 0, 0, 120 },   /* the gate */
{ 0x60, kRoughTall, 0, 0, 0, 0, 130 },   /* cellar */
{ 0x61, kRoughPicture, 0, 0, 0, 0, 0 },   /* a skyline */
{ 0x64, kRoughTall, 0, 0, 0, 0, 128 },   /* cave under a cliff */
{ 0x66, kRoughFlat, 290, 0, 768, 128, 0 },   /* swamp from here on: grass and water are even, only reeds stand */
{ 0x66, kRoughFlat, 304, 128, 768, 608, 0 },
{ 0x66, kRoughFlat, 272, 160, 304, 608, 0 },   /* a gourd stands north of it */
{ 0x66, kRoughFlat, 220, 130, 272, 608, 0 },   /* the meadows and the planks into them begin here; north of it are leaves */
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
{ 0x67, kRoughGap, 208, 236, 240, 276, 0 },   /* the mud goes on behind the north-western corner of the plateau: a black hole gaped there */
{ 0x67, kRoughGap, 1372, 76, 1376, 144, 48 },   /* the last column of the southern cliff in the north-east: it stood out into the strip beyond the border as black bars */
{ 0x68, kRoughTall, 0, 0, 0, 0, 128 },   /* ship before a cliff */
{ 0x68, kRoughFlat, 128, 160, 640, 180, 0 },   /* the ship's yard is the bridge between two ledges: a straight board one walks on */
{ 0x68, kRoughPost, 688, 372, 752, 432, 432 },   /* the pyramid of barrels in the east, */
{ 0x68, kRoughPost, 736, 316, 768, 372, 384 },   /* the window with its little roof beside the cave, */
{ 0x68, kRoughPost, 272, 264, 304, 336, 336 },   /* the deck's posts and rails, */
{ 0x68, kRoughPost, 304, 308, 336, 336, 336 },
{ 0x68, kRoughPost, 304, 288, 316, 308, 336 },
{ 0x68, kRoughPost, 432, 264, 456, 336, 336 },
{ 0x68, kRoughPost, 380, 308, 416, 336, 336 },
{ 0x68, kRoughPost, 404, 288, 416, 308, 336 },
{ 0x68, kRoughPost, 272, 384, 456, 400, 400 },
{ 0x68, kRoughFace, 304, 240, 364, 304, 0 },   /* the cabin's front */
{ 0x68, kRoughFace, 364, 240, 400, 260, 0 },
{ 0x68, kRoughFace, 400, 240, 412, 304, 0 },
{ 0x68, kRoughFlat, 304, 180, 412, 240, 64 },   /* and its roof */
{ 0x68, kRoughFlat, 256, 336, 288, 384, 0 },   /* the deck reaches to the side of the ship */
{ 0x68, kRoughFlat, 440, 336, 480, 384, 0 },
{ 0x6A, kRoughPicture, 0, 0, 0, 0, 0 },   /* a waterfall one falls down */
{ 0x6D, kRoughTall, 0, 0, 0, 0, 176 },   /* the bottom of a well, */
{ 0x6D, kRoughWell, 128, 276, 304, 452, 0 },   /* its mouth high above, */
{ 0x6D, kRoughGrate, 0, 216, 416, 656, 12, 1 << 3 },   /* a grating over the water, */
{ 0x6D, kRoughBody, 162, 320, 254, 378, 40, 1 << 1 },   /* and who lives there: the shell, */
{ 0x6D, kRoughBody, 174, 368, 242, 412, 22, 1 << 1 },   /* the neck, */
{ 0x6D, kRoughBody, 160, 394, 256, 442, 30, 1 << 1 },   /* the claws */
{ 0x6D, kRoughBody, 188, 398, 228, 440, 40, 1 << 1 },   /* and the head */
{ 0x6D, kRoughHall, 0, 0, 0, 0, 176 },   /* a shaft in the rock: its walls stand all round. They were a cloth over black fog */
{ 0x6D, kRoughSide, 80, 128, 176, 208, 0 },   /* its sides are rock like this, not the daylight painted in the north */
{ 0x6D, kRoughFlat, 0, 580, 100, 656, 0 },   /* black beyond the rim in the south */
{ 0x6D, kRoughFlat, 100, 640, 176, 656, 0 },
{ 0x6D, kRoughFlat, 160, 608, 272, 656, 0 },
{ 0x6D, kRoughFlat, 240, 580, 272, 656, 0 },
{ 0x6D, kRoughFlat, 272, 608, 416, 656, 0 },
{ 0x6D, kRoughFlat, 324, 588, 416, 608, 0 },
{ 0x75, kRoughDrop, 128, 144, 144, 450, 96 },   /* the shaft below the stairs, in steps as they go down: north of them is the wall */
{ 0x75, kRoughDrop, 144, 160, 160, 450, 96 },
{ 0x75, kRoughDrop, 160, 176, 176, 450, 96 },
{ 0x75, kRoughDrop, 176, 192, 192, 450, 96 },
{ 0x75, kRoughDrop, 192, 208, 208, 450, 96 },
{ 0x75, kRoughDrop, 208, 224, 288, 450, 96 },
{ 0x75, kRoughDrop, 288, 240, 304, 450, 96 },
{ 0x75, kRoughDrop, 304, 256, 320, 450, 96 },
{ 0x75, kRoughDrop, 320, 272, 336, 450, 96 },
{ 0x75, kRoughDrop, 336, 288, 352, 450, 96 },
/* Terraces (docs/renderer/terraces.md). A level is a point of the floor; a ramp climbs from its low end to its high end. */
{ 0x25, kRoughCliff, 0, 0, 0, 0, 64 },   /* the village on its hill: the lowest ground, the middle, the right-hand fire, the upper huts */
{ 0x25, kRoughLevel, 560, 700, 0, 0, 0 },
{ 0x25, kRoughLevel, 400, 545, 0, 0, 24 },
{ 0x25, kRoughRamp, 340, 392, 456, 440, 40 },
{ 0x25, kRoughRamp, 456, 432, 560, 484, 28 },
{ 0x25, kRoughPost, 624, 528, 688, 592, 604 },   /* the palm below the terrace stands upright: its crown hung between two levels. (A tree or a card there joins the two floors, and the whole terrace sinks) */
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
{ 0x59, kRoughFlat, 184, 476, 204, 500, 48 },   /* cracks at the edge of the path that stood up as towers */
{ 0x59, kRoughFlat, 96, 668, 116, 692, 48 },
{ 0x59, kRoughFlat, 284, 960, 308, 980, 48 },
{ 0x59, kRoughFlat, 588, 476, 596, 516, 48 },
{ 0x59, kRoughFlat, 588, 796, 612, 872, 48 },
{ 0x59, kRoughFlat, 544, 336, 608, 368, 48 },   /* the top of the rock beside the eastern path: it stood twice as high as the path */
{ 0x59, kRoughFlat, 376, 772, 396, 796, 0 },   /* pebbles at the foot of two rocks: they stood up as thin posts */
{ 0x59, kRoughFlat, 440, 996, 452, 1032, 0 },
{ 0x59, kRoughFlat, 576, 444, 608, 464, 0 },   /* the sand and the pebbles below it are no step of rock */
{ 0x59, kRoughFlat, 564, 464, 588, 508, 0 },
{ 0x59, kRoughFlat, 0, 304, 16, 320, 48 },   /* a cell of the western path stood twice as high as the rest */
{ 0x59, kRoughGap, 0, 356, 12, 396, 0 },   /* the ground hidden under the rims beside the paths is as high as the path: it lay deep below, and a board with sand painted on it stood in the hole */
{ 0x59, kRoughGap, 12, 380, 32, 416, 0 },
{ 0x07, kRoughCliff, 0, 0, 0, 0, 48 },   /* sand on both banks of the river, rock and jungle above it */
{ 0x07, kRoughLevel, 100, 304, 0, 0, 0 },
{ 0x07, kRoughLevel, 464, 184, 0, 0, 0 },
{ 0x07, kRoughLevel, 336, 0, 0, 0, 0 },   /* gaps of the path under the edge of the rock */
{ 0x07, kRoughLevel, 368, 240, 0, 0, 0 },
{ 0x07, kRoughLevel, 352, 272, 0, 0, 0 },
{ 0x07, kRoughLevel, 464, 192, 0, 0, 0 },
{ 0x07, kRoughLevel, 560, 160, 0, 0, 0 },
{ 0x07, kRoughFlat, 336, 368, 352, 400, 0 },   /* sand beside the rock's corner */
{ 0x07, kRoughTube, 112, 32, 416, 48, 64 },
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
{ 0x40, kRoughTall, 0, 380, 384, 672, 16 },   /* the rocks at the southern shore are low */
{ 0x40, kRoughFlat, 0, 380, 160, 480, 0 },   /* their peaks before the water, painted on both layers, */
{ 0x40, kRoughFlat, 192, 380, 384, 480, 0 },
{ 0x40, kRoughFlat, 0, 480, 112, 560, 16 },   /* and level tops behind: they were torn into squares */
{ 0x40, kRoughFlat, 0, 560, 144, 672, 16 },
{ 0x40, kRoughFlat, 240, 480, 384, 560, 16 },
{ 0x40, kRoughFlat, 272, 560, 384, 672, 16 },
{ 0x40, kRoughFlat, 192, 480, 240, 512, 0 },   /* a stump of the rim */
{ 0x40, kRoughFlat, 124, 244, 352, 300, 0 },   /* the floor of both islands and the bridge between them: a pit in the one, a box on the other */
{ 0x40, kRoughPost, 128, 104, 224, 160, 160 },   /* the pointed rocks of the northern shore stand upright in the water: they were crushed into flat scraps */
{ 0x40, kRoughPost, 224, 104, 288, 112, 176 },
{ 0x40, kRoughFace, 224, 112, 288, 176, 0 },   /* its middle is painted on both layers */
{ 0x40, kRoughPost, 288, 104, 320, 160, 160 },
{ 0x40, kRoughPost, 356, 88, 384, 160, 160 },   /* the one east of the bridge */
{ 0x40, kRoughFace, 0, 32, 16, 160, 0 },   /* the great rock in the west: one front. Its two layers lay apart */
{ 0x40, kRoughFace, 16, 64, 32, 160, 0 },
{ 0x40, kRoughFace, 32, 96, 64, 160, 0 },
{ 0x40, kRoughFace, 64, 96, 80, 176, 0 },
{ 0x40, kRoughFace, 80, 96, 112, 176, 0 },
{ 0x40, kRoughFace, 112, 96, 128, 176, 0 },
{ 0x40, kRoughPost, 0, 0, 64, 96, 160 },
{ 0x40, kRoughPost, 64, 64, 128, 112, 176 },
{ 0x41, kRoughGrass, 0, 0, 0, 0, 29 },
{ 0x5B, kRoughGrass, 0, 0, 0, 0, 17 },
{ 0x69, kRoughGrass, 0, 0, 0, 0, 29 },
{ 0x69, kRoughFlat, 272, 364, 304, 384, 240 },   /* the terrace reaches to its rim, and the rock below it stands: dark holes bit into it */
{ 0x69, kRoughFlat, 304, 352, 352, 384, 240 },
{ 0x69, kRoughPost, 304, 384, 352, 416, 432 },
{ 0x69, kRoughGap, 272, 384, 320, 432, 48 },
{ 0x69, kRoughFlat, 400, 352, 432, 384, 240 },   /* the windows of the temple: the floor above and the front around each stood out as a square lid */
{ 0x69, kRoughPost, 400, 384, 432, 416, 432 },
{ 0x69, kRoughGap, 400, 384, 432, 416, 48 },
{ 0x69, kRoughFlat, 640, 304, 672, 336, 240 },
{ 0x69, kRoughPost, 640, 336, 672, 368, 384 },
{ 0x69, kRoughGap, 640, 336, 672, 384, 48 },
{ 0x69, kRoughFlat, 568, 400, 608, 440, 192 },
{ 0x69, kRoughPost, 576, 440, 608, 480, 496 },
{ 0x69, kRoughGap, 576, 440, 608, 480, 48 },
{ 0x69, kRoughFlat, 368, 448, 400, 476, 192 },
{ 0x69, kRoughPost, 368, 476, 400, 512, 528 },
{ 0x69, kRoughGap, 368, 476, 400, 512, 48 },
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
{ 0x3B, kRoughRock, 928, 0, 960, 64, 0, 1 << 1 },   /* the way out in the north lies as high as the plateau before it: it was a shaft with a smeared pillar in it */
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
{ 0x3C, kRoughFlat, 1632, 656, 1712, 704, 0 },   /* the crack where the lava of the northern channel goes under the floor */
{ 0x3C, kRoughFlat, 1648, 736, 1760, 1200, 0 },   /* the ravine south of it: its painted walls tore the floor */
{ 0x3C, kRoughFlat, 1632, 960, 1648, 1136, 0 },   /* the tips of its rim */
{ 0x3C, kRoughFlat, 0, 0, 0, 0, 0, 1 << 2 | 1 << 4 | 1 << 5 },   /* the edges of the darker floors, painted on BG1: they stood up as boxes and teeth */
{ 0x3C, kRoughFlat, 1744, 232, 1792, 320, 0 },   /* a side rim that was torn */
{ 0x3C, kRoughFlat, 1440, 992, 1472, 1056, 0 },   /* the rim beside the small lava pool */
{ 0x3C, kRoughFace, 1728, 592, 1744, 696, 0 },   /* the walls of the eastern cave: one front for each step of their foot. They stood in two rows, with floor and a black wedge between */
{ 0x3C, kRoughFace, 1744, 616, 1792, 704, 0 },
{ 0x3C, kRoughFace, 1792, 624, 1840, 720, 0 },
{ 0x3C, kRoughFace, 1840, 608, 1856, 696, 0 },
{ 0x3C, kRoughFace, 1856, 616, 1952, 704, 0 },
{ 0x3C, kRoughFace, 1952, 632, 1984, 720, 0 },
{ 0x3C, kRoughFace, 1488, 632, 1536, 720, 0 },
{ 0x3C, kRoughFace, 1536, 624, 1568, 708, 0 },
{ 0x3C, kRoughFace, 1568, 624, 1600, 720, 0 },
{ 0x3C, kRoughFace, 1600, 616, 1616, 712, 0 },
{ 0x3C, kRoughFace, 1616, 600, 1632, 696, 0 },
{ 0x3C, kRoughFlat, 1808, 720, 1984, 880, 0 },   /* its southern rim before the dark: shreds of it stood up */
{ 0x3C, kRoughFlat, 1488, 724, 1600, 744, 0 },
{ 0x3C, kRoughFlat, 1552, 744, 1600, 868, 0 },
{ 0x3C, kRoughFace, 128, 104, 144, 168, 0 },   /* the same in the other caves, wherever BG1's lower half of a wall stood before BG2's upper one */
{ 0x3C, kRoughFace, 176, 120, 192, 200, 0 },
{ 0x3C, kRoughFace, 192, 128, 224, 208, 0 },
{ 0x3C, kRoughFace, 224, 120, 240, 184, 0 },
{ 0x3C, kRoughFace, 240, 88, 256, 152, 0 },
{ 0x3C, kRoughFace, 304, 132, 320, 216, 0 },
{ 0x3C, kRoughFace, 480, 168, 496, 248, 0 },
{ 0x3C, kRoughFace, 496, 148, 512, 224, 0 },
{ 0x3C, kRoughFace, 544, 104, 560, 176, 0 },
{ 0x3C, kRoughFace, 560, 88, 576, 152, 0 },
{ 0x3C, kRoughFace, 592, 88, 624, 152, 0 },
{ 0x3C, kRoughFace, 656, 56, 672, 120, 0 },
{ 0x3C, kRoughFace, 704, 88, 720, 168, 0 },
{ 0x3C, kRoughFace, 720, 120, 752, 200, 0 },
{ 0x3C, kRoughFace, 752, 136, 768, 204, 0 },
{ 0x3C, kRoughFace, 768, 136, 784, 212, 0 },
{ 0x3C, kRoughFace, 1344, 200, 1360, 272, 0 },
{ 0x3C, kRoughFace, 1584, 184, 1600, 264, 0 },
{ 0x3C, kRoughFace, 1696, 104, 1712, 200, 0 },
{ 0x3C, kRoughFace, 1712, 136, 1728, 216, 0 },
{ 0x3C, kRoughFace, 1920, 232, 1936, 304, 0 },
{ 0x3C, kRoughFace, 96, 648, 112, 744, 0 },
{ 0x3C, kRoughFace, 112, 616, 128, 712, 0 },
{ 0x3C, kRoughFace, 128, 596, 144, 656, 0 },
{ 0x3C, kRoughFace, 240, 548, 256, 600, 0 },
{ 0x3C, kRoughFace, 272, 584, 288, 664, 0 },
{ 0x3C, kRoughFace, 288, 616, 304, 680, 0 },
{ 0x3C, kRoughFace, 336, 664, 352, 744, 0 },
{ 0x3C, kRoughFace, 352, 696, 368, 776, 0 },
{ 0x3C, kRoughFace, 528, 648, 544, 744, 0 },
{ 0x3C, kRoughFace, 624, 572, 640, 624, 0 },
{ 0x3C, kRoughFace, 640, 536, 656, 616, 0 },
{ 0x3C, kRoughFace, 656, 552, 672, 648, 0 },
{ 0x3C, kRoughFace, 672, 584, 688, 656, 0 },
{ 0x3C, kRoughFace, 688, 568, 704, 648, 0 },
{ 0x3C, kRoughFace, 704, 552, 720, 632, 0 },
{ 0x3C, kRoughFace, 720, 520, 736, 600, 0 },
{ 0x3C, kRoughFace, 1632, 568, 1648, 664, 0 },
{ 0x3C, kRoughFace, 1648, 604, 1664, 656, 0 },
{ 0x3C, kRoughFace, 128, 1112, 144, 1176, 0 },
{ 0x3C, kRoughFace, 176, 1128, 192, 1208, 0 },
{ 0x3C, kRoughFace, 192, 1140, 224, 1216, 0 },
{ 0x3C, kRoughFace, 224, 1140, 240, 1192, 0 },
{ 0x3C, kRoughFace, 304, 1140, 320, 1224, 0 },
{ 0x3C, kRoughFace, 1440, 932, 1456, 992, 0 },
{ 0x3C, kRoughFace, 1472, 920, 1488, 984, 0 },
{ 0x3C, kRoughFace, 1520, 920, 1536, 1016, 0 },
{ 0x3C, kRoughFace, 1536, 948, 1552, 1024, 0 },
/* Gutters and tanks on one level over lava rock, and round pipes that dive under them where two cross. */
{ 0x7A, kRoughFlat, 16, 144, 112, 192, 26, 0 },   /* gutters: rim and water level with the floor */
{ 0x7A, kRoughFlat, 160, 272, 192, 320, 0, 0 },
{ 0x74, kRoughFlat, 192, 896, 480, 944, 0, 0 },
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
{ 0x3D, kRoughLow, 448, 1104, 576, 1120, 0, 1 << 3 },   /* the speckled shade below both southern basins lies on the rock: it stood as high as the basin, with a row of black bars at its foot */
{ 0x3D, kRoughLow, 1072, 1104, 1200, 1120, 0, 1 << 3 },
{ 0x3D, kRoughLow, 96, 152, 144, 192, 0, 1 << 3 },   /* the last row of each channel's front has holes, and the lava behind shone through them in upright slits: it lies on the ground, and so does the shadow painted below */
{ 0x3D, kRoughLow, 192, 152, 240, 192, 0, 1 << 3 },
{ 0x3D, kRoughLow, 288, 152, 384, 192, 0, 1 << 3 },
{ 0x3D, kRoughLow, 432, 152, 608, 192, 0, 1 << 3 },
{ 0x3D, kRoughLow, 848, 152, 1136, 192, 0, 1 << 3 },
{ 0x3D, kRoughLow, 464, 280, 496, 320, 0, 1 << 3 },
{ 0x3D, kRoughLow, 544, 280, 576, 284, 0, 1 << 3 },
{ 0x3D, kRoughLow, 544, 328, 592, 352, 0, 1 << 3 },
{ 0x3D, kRoughLow, 592, 328, 704, 368, 0, 1 << 3 },
{ 0x3D, kRoughLow, 288, 408, 384, 448, 0, 1 << 3 },
{ 0x3D, kRoughLow, 416, 408, 432, 432, 0, 1 << 3 },
{ 0x3D, kRoughLow, 432, 408, 496, 448, 0, 1 << 3 },
{ 0x3D, kRoughLow, 544, 408, 704, 448, 0, 1 << 3 },
{ 0x3D, kRoughLow, 736, 408, 752, 416, 0, 1 << 3 },
{ 0x3D, kRoughLow, 848, 488, 944, 528, 0, 1 << 3 },
{ 0x3D, kRoughLow, 992, 488, 1088, 528, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1136, 488, 1312, 528, 0, 1 << 3 },
{ 0x3D, kRoughLow, 96, 520, 144, 560, 0, 1 << 3 },
{ 0x3D, kRoughLow, 192, 520, 240, 560, 0, 1 << 3 },
{ 0x3D, kRoughLow, 288, 520, 432, 560, 0, 1 << 3 },
{ 0x3D, kRoughLow, 848, 632, 960, 672, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1008, 632, 1088, 672, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1136, 632, 1280, 672, 0, 1 << 3 },
{ 0x3D, kRoughLow, 144, 648, 176, 652, 0, 1 << 3 },
{ 0x3D, kRoughLow, 176, 648, 208, 688, 0, 1 << 3 },
{ 0x3D, kRoughLow, 320, 648, 336, 652, 0, 1 << 3 },
{ 0x3D, kRoughLow, 336, 648, 416, 688, 0, 1 << 3 },
{ 0x3D, kRoughLow, 416, 648, 432, 652, 0, 1 << 3 },
{ 0x3D, kRoughLow, 432, 648, 496, 688, 0, 1 << 3 },
{ 0x3D, kRoughLow, 528, 648, 544, 656, 0, 1 << 3 },
{ 0x3D, kRoughLow, 656, 664, 672, 704, 0, 1 << 3 },
{ 0x3D, kRoughLow, 672, 664, 752, 688, 0, 1 << 3 },
{ 0x3D, kRoughLow, 48, 760, 80, 764, 0, 1 << 3 },
{ 0x3D, kRoughLow, 80, 760, 240, 800, 0, 1 << 3 },
{ 0x3D, kRoughLow, 272, 760, 288, 784, 0, 1 << 3 },
{ 0x3D, kRoughLow, 288, 760, 496, 800, 0, 1 << 3 },
{ 0x3D, kRoughLow, 528, 760, 544, 784, 0, 1 << 3 },
{ 0x3D, kRoughLow, 544, 760, 608, 800, 0, 1 << 3 },
{ 0x3D, kRoughLow, 640, 760, 656, 784, 0, 1 << 3 },
{ 0x3D, kRoughLow, 656, 760, 672, 800, 0, 1 << 3 },
{ 0x3D, kRoughLow, 288, 872, 496, 912, 0, 1 << 3 },
{ 0x3D, kRoughLow, 528, 872, 544, 880, 0, 1 << 3 },
{ 0x3D, kRoughLow, 608, 872, 640, 876, 0, 1 << 3 },
{ 0x3D, kRoughLow, 640, 872, 704, 912, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1008, 904, 1088, 944, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1136, 904, 1216, 944, 0, 1 << 3 },
{ 0x3D, kRoughLow, 240, 1048, 272, 1052, 0, 1 << 3 },
{ 0x3D, kRoughLow, 272, 1048, 448, 1088, 0, 1 << 3 },
{ 0x3D, kRoughLow, 448, 1048, 464, 1052, 0, 1 << 3 },
{ 0x3D, kRoughLow, 576, 1048, 592, 1052, 0, 1 << 3 },
{ 0x3D, kRoughLow, 592, 1048, 704, 1088, 0, 1 << 3 },
{ 0x3D, kRoughLow, 736, 1048, 752, 1056, 0, 1 << 3 },
{ 0x3D, kRoughLow, 848, 1048, 1008, 1088, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1152, 1048, 1168, 1056, 0, 1 << 3 },
{ 0x3D, kRoughLow, 1184, 1048, 1264, 1088, 0, 1 << 3 },
{ 0x3D, kRoughLow, 944, 488, 992, 528, 0, 1 << 3 },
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
{ 0x24, kRoughCard, 784, 1088, 800, 1164, 1, 1 << 7 },   /* a column at the wall's end in one piece: its foot stood beside the shaft */
{ 0x24, kRoughCard, 800, 576, 832, 600, 0, 1 << 7 },   /* a stone plate, as in 0x29: it was a box with a curled rim */
{ 0x24, kRoughFlat, 800, 608, 832, 624, 0 },   /* and the edge of the floor before it */
{ 0x24, kRoughCard, 384, 320, 400, 414, 1, 1 << 7 },   /* five more columns that stand free */
{ 0x24, kRoughCard, 448, 320, 464, 414, 1, 1 << 7 },
{ 0x24, kRoughCard, 736, 832, 752, 910, 1, 1 << 7 },
{ 0x24, kRoughCard, 864, 832, 880, 910, 1, 1 << 7 },
{ 0x24, kRoughCard, 864, 1456, 880, 1550, 1, 1 << 7 },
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
{ 0x1B, kRoughFace, 480, 144, 528, 240, 0 },   /* the great pyramid's western wall, whole round its door */
{ 0x1B, kRoughFace, 320, 16, 448, 112, 0 },   /* the smaller pyramid's front */
{ 0x1B, kRoughSparks, 64, 192, 96, 224, 0 },   /* gravel beside the rocks, no blocks */
{ 0x1B, kRoughSparks, 1120, 192, 1152, 224, 0 },
{ 0x1B, kRoughSparks, 96, 576, 128, 608, 0 },
{ 0x1B, kRoughSparks, 1120, 576, 1152, 608, 0 },
{ 0x1B, kRoughSparks, 320, 640, 352, 672, 0 },
{ 0x1B, kRoughSparks, 704, 720, 736, 736, 0 },
{ 0x1B, kRoughSparks, 720, 736, 736, 752, 0 },
{ 0x1B, kRoughSparks, 864, 784, 896, 800, 0 },
{ 0x1B, kRoughSparks, 528, 800, 544, 864, 0 },
{ 0x1B, kRoughSparks, 880, 800, 896, 816, 0 },
{ 0x1B, kRoughSparks, 160, 832, 192, 848, 0 },
{ 0x1B, kRoughSparks, 480, 832, 512, 848, 0 },
{ 0x1B, kRoughSparks, 1184, 832, 1216, 848, 0 },
{ 0x1B, kRoughSparks, 176, 848, 192, 864, 0 },
{ 0x1B, kRoughSparks, 416, 848, 496, 880, 0 },
{ 0x1B, kRoughSparks, 1200, 848, 1216, 864, 0 },
{ 0x1B, kRoughSparks, 880, 944, 912, 960, 0 },
{ 0x1B, kRoughSparks, 896, 960, 912, 976, 0 },
{ 0x1B, kRoughSparks, 592, 1040, 624, 1056, 0 },
{ 0x1B, kRoughSparks, 128, 1184, 160, 1216, 0 },
{ 0x1B, kRoughSparks, 1152, 1184, 1184, 1216, 0 },
{ 0x1B, kRoughSparks, 320, 1232, 352, 1248, 0 },
{ 0x1B, kRoughSparks, 336, 1248, 368, 1264, 0 },
{ 0x1B, kRoughSparks, 640, 1376, 672, 1392, 0 },
{ 0x1B, kRoughSparks, 672, 1392, 704, 1408, 0 },
{ 0x1B, kRoughSparks, 896, 1392, 928, 1408, 0 },
{ 0x1B, kRoughSparks, 96, 1584, 128, 1616, 0 },
{ 0x1B, kRoughSparks, 1120, 1584, 1152, 1616, 0 },
{ 0x1B, kRoughSparks, 320, 1648, 352, 1680, 0 },
{ 0x1F, kRoughFlat, 624, 0, 736, 64, 0 },   /* the rocky banks: painted cliffs down to the river, */
{ 0x1F, kRoughFlat, 640, 64, 720, 224, 0 },
{ 0x1F, kRoughFlat, 352, 32, 464, 208, 0 },
{ 0x1F, kRoughFlat, 256, 288, 352, 400, 0 },
{ 0x1F, kRoughFlat, 352, 208, 736, 400, 0 },   /* and the bridge between them, */
{ 0x1F, kRoughPost, 368, 208, 672, 224, 224 },   /* its two railings upright */
{ 0x1F, kRoughPost, 368, 240, 672, 256, 256 },
{ 0x1F, kRoughBlock, 288, 208, 352, 288, -16 },   /* the pale slab before the bridge */
{ 0x1F, kRoughTube, 80, 128, 128, 208, 0, 1 << 4 },   /* the six stumps of rock, round and upright: on the sheets they buckled */
{ 0x1F, kRoughTube, 144, 128, 192, 208, 0, 1 << 4 },
{ 0x1F, kRoughTube, 208, 128, 256, 208, 0, 1 << 4 },
{ 0x1F, kRoughTube, 80, 240, 128, 320, 0, 1 << 4 },
{ 0x1F, kRoughTube, 144, 240, 192, 320, 0, 1 << 4 },
{ 0x1F, kRoughTube, 208, 240, 256, 320, 0, 1 << 4 },
{ 0x0E, kRoughBlock, 192, 240, 352, 304, 16 },   /* the table, */
{ 0x19, kRoughBlock, 400, 480, 480, 528, 24 },   /* two statues, each on its plinth */
{ 0x19, kRoughCard, 408, 400, 468, 503, 24, 1 << 4 },
{ 0x19, kRoughBlock, 720, 576, 800, 624, 24 },
{ 0x19, kRoughCard, 732, 496, 788, 599, 24, 1 << 5 },
{ 0x29, kRoughCard, 528, 768, 577, 844, 0, 1 << 1 },   /* two more, one behind the other */
{ 0x29, kRoughCard, 528, 848, 577, 924, 0, 1 << 1 },
{ 0x2B, kRoughBlock, 384, 272, 416, 320, 18 },   /* at the foot of the stairs */
{ 0x2B, kRoughCard, 384, 224, 416, 276, 18, 1 << 4 },
{ 0x2B, kRoughBlock, 640, 272, 672, 320, 18 },
{ 0x2B, kRoughCard, 640, 224, 672, 276, 18, 1 << 4 },
{ 0x2B, kRoughTree, 0, 288, 64, 336, 0, 1 << 7 },   /* the autumn trees at both borders, one line for each crown: on the two sheets they were folded blocks with straight cuts */
{ 0x2B, kRoughTree, 0, 336, 48, 416, 0, 1 << 7 },
{ 0x2B, kRoughTree, 16, 384, 112, 448, 0, 1 << 7 },
{ 0x2B, kRoughTree, 0, 448, 112, 528, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1040, 48, 1104, 112, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1040, 112, 1104, 160, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1040, 160, 1104, 288, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1024, 288, 1104, 352, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1024, 352, 1104, 432, 0, 1 << 7 },
{ 0x2B, kRoughTree, 1056, 496, 1104, 528, 0, 1 << 7 },
{ 0x2D, kRoughCard, 288, 1264, 306, 1328, 0, 1 << 6 | 1 << 7 },   /* a warrior beside the passage, */
{ 0x2D, kRoughCard, 1360, 1200, 1392, 1264, 0, 1 << 3 },   /* a woman behind the balustrade */
{ 0x37, kRoughCard, 176, 912, 208, 969, 0, 1 << 6 },   /* prisoners under the planks */
{ 0x37, kRoughCard, 224, 912, 256, 969, 0, 1 << 6 },
{ 0x37, kRoughCard, 800, 1296, 832, 1354, 0, 1 << 6 },
{ 0x37, kRoughCard, 448, 672, 512, 752, 0, 1 << 6 },   /* columns: they had a knee */
{ 0x37, kRoughCard, 464, 1168, 496, 1263, 0, 1 << 6 },
{ 0x37, kRoughCard, 144, 1456, 176, 1536, 0, 1 << 6 },
{ 0x37, kRoughCard, 688, 1424, 720, 1504, 0, 1 << 6 },
{ 0x37, kRoughFlat, 816, 1808, 832, 1888, 0 },   /* the post under the last platform: its lower half hung behind, with a knee */
{ 0x19, kRoughTree, 384, 64, 560, 180, 0, 1 << 3 },   /* the garden's purple trees */
{ 0x19, kRoughTree, 608, 64, 752, 180, 0, 1 << 3 },
{ 0x19, kRoughTree, 784, 128, 880, 236, 0, 1 << 3 },
{ 0x19, kRoughTree, 176, 144, 272, 250, 0, 1 << 3 },
{ 0x19, kRoughTree, 432, 192, 528, 298, 0, 1 << 3 },
{ 0x19, kRoughTree, 1024, 256, 1122, 378, 0, 1 << 3 },
{ 0x19, kRoughTree, 192, 656, 256, 746, 0, 1 << 3 },
{ 0x19, kRoughTree, 736, 768, 864, 874, 0, 1 << 3 },
{ 0x19, kRoughTree, 560, 896, 688, 1003, 0, 1 << 3 },
{ 0x19, kRoughDrop, 1040, 0, 1184, 336, 72 },   /* the north-eastern rim falls away like the others: the black round the grass stood up as boxes, the cliff was a black wedge */
{ 0x19, kRoughGap, 1088, 72, 1184, 224, 0 },   /* the red leaves there lie at the foot of the rock too, */
{ 0x19, kRoughGap, 1072, 72, 1088, 208, 0 },
{ 0x19, kRoughPost, 1072, 0, 1184, 224, 0 },
{ 0x19, kRoughFlat, 1056, 176, 1072, 208, 0 },   /* and the ragged edge of the grass is level with it: its squares stood up as boxes */
{ 0x19, kRoughFlat, 1072, 208, 1088, 224, 0 },
{ 0x19, kRoughFlat, 1088, 224, 1104, 256, 0 },
{ 0x19, kRoughFlat, 1104, 256, 1120, 272, 0 },
{ 0x19, kRoughFlat, 1120, 224, 1136, 256, 0 },
{ 0x19, kRoughFlat, 1136, 224, 1152, 240, 0 },
{ 0x19, kRoughFlat, 1152, 224, 1168, 288, 0 },
{ 0x19, kRoughFlat, 1024, 800, 1040, 832, 0 },
{ 0x19, kRoughSparks, 96, 496, 112, 560, 0 },   /* a square of grass beside the western bridge */
{ 0x2F, kRoughTree, 192, 576, 368, 684, 0, 1 << 3 },   /* autumn trees, and the woods round the camp */
{ 0x2F, kRoughTree, 768, 608, 944, 700, 0, 1 << 3 },
{ 0x2F, kRoughTree, 688, 288, 880, 428, 0, 1 << 3 },
{ 0x2F, kRoughTree, 752, 496, 816, 568, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 224, 600, 912, 64, 1 << 3 },
{ 0x2F, kRoughTree, 704, 360, 1040, 912, 64, 1 << 3 },
{ 0x76, kRoughTree, 112, 272, 208, 330, 0, 1 << 4 },
{ 0x76, kRoughTree, 64, 544, 160, 586, 0, 1 << 4 },
{ 0x76, kRoughTree, 160, 752, 240, 792, 0, 1 << 4 },
{ 0x76, kRoughTree, 336, 960, 432, 1002, 0, 1 << 4 },
{ 0x76, kRoughTree, 352, 272, 496, 362, 0, 1 << 4 },   /* the wood before the castle */
{ 0x76, kRoughTree, 336, 336, 432, 462, 0, 1 << 4 },
{ 0x76, kRoughTree, 480, 640, 544, 746, 0, 1 << 4 },
{ 0x76, kRoughTree, 544, 624, 624, 762, 0, 1 << 4 },
{ 0x76, kRoughTree, 0, 64, 832, 1120, 64, 1 << 4 },
{ 0x76, kRoughFlat, 624, 0, 832, 144, 0 },   /* the black in the east lies low: it stood as black walls */
{ 0x76, kRoughFlat, 544, 144, 832, 480, 0 },   /* the cliff and the black behind it: torn into wedges, with grass standing up from it */
{ 0x76, kRoughFlat, 608, 480, 832, 800, 0 },
{ 0x76, kRoughFace, 400, 0, 624, 128, 0 },   /* the castle's wall stands: it lay on the ground like paving */
{ 0x76, kRoughFace, 0, 0, 304, 128, 0 },
{ 0x76, kRoughCard, 304, 0, 400, 80, 48, 1 << 5 | 1 << 6 },   /* the wall over the gate, one piece on the row of its foot */
{ 0x05, kRoughTree, 416, 256, 544, 380, 0, 1 << 4 },
{ 0x05, kRoughTree, 544, 0, 672, 90, 0, 1 << 4 },
{ 0x05, kRoughTree, 704, 0, 768, 80, 0, 1 << 4 },
{ 0x05, kRoughTree, 560, 192, 640, 280, 0, 1 << 4 },
{ 0x05, kRoughTree, 656, 320, 768, 428, 0, 1 << 4 },
{ 0x05, kRoughTree, 624, 176, 768, 320, 0, 1 << 4 },
{ 0x05, kRoughTree, 0, 400, 92, 522, 0, 1 << 4 },
{ 0x05, kRoughTree, 144, 416, 272, 538, 0, 1 << 4 },
{ 0x05, kRoughTree, 368, 592, 500, 712, 0, 1 << 4 },
{ 0x05, kRoughTree, 0, 656, 110, 826, 0, 1 << 4 },
{ 0x05, kRoughTree, 110, 704, 210, 810, 0, 1 << 4 },
{ 0x05, kRoughTree, 608, 688, 768, 872, 0, 1 << 4 },
{ 0x05, kRoughTree, 704, 432, 768, 546, 0, 1 << 4 },
{ 0x5D, kRoughTree, 16, 288, 112, 408, 0, 1 << 7 },   /* four trees at the gate */
{ 0x5D, kRoughTree, 224, 288, 310, 408, 0, 1 << 7 },
{ 0x5D, kRoughTree, 32, 432, 112, 512, 0, 1 << 7 },
{ 0x5D, kRoughTree, 208, 432, 310, 512, 0, 1 << 7 },
{ 0x4F, kRoughTree, 156, 284, 260, 368, 0, 1 << 3 },   /* the lone tree south of the ravine */
{ 0x4F, kRoughCliff, 0, 0, 0, 0, 64 },
{ 0x4F, kRoughLevel, 320, 10, 0, 0, 0 },
{ 0x4F, kRoughLevel, 300, 230, 0, 0, 0 },
{ 0x4F, kRoughLevel, 300, 610, 0, 0, 0 },
{ 0x4F, kRoughLevel, 460, 370, 0, 0, 48 },
{ 0x4F, kRoughFlat, 200, 144, 440, 192, 0 },
{ 0x4F, kRoughFlat, 144, 256, 288, 400, 0 },
{ 0x4F, kRoughSide, 8, 56, 72, 120, 0 },
{ 0x4F, kRoughFlat, 272, 272, 312, 304, 0 },   /* under a flower */
{ 0x4F, kRoughFlat, 384, 256, 416, 288, 0 },   /* a dry bush at the foot of the ledge */
{ 0x4F, kRoughFlat, 408, 200, 432, 224, 0 },
{ 0x4F, kRoughBlock, 192, 144, 448, 160, 0 },   /* the near rim of the ravine and a strip of the dark before it lie level: so the drop begins in the black and no longer pulls the ground into folds */
{ 0x4F, kRoughBlock, 304, 160, 336, 168, 0 },
{ 0x4F, kRoughBlock, 352, 160, 376, 168, 0 },
{ 0x6B, kRoughTree, 16, 0, 112, 58, 0, 1 << 2 },   /* crowns over the ravine */
{ 0x6B, kRoughTree, 160, 50, 232, 126, 0, 1 << 2 },
{ 0x6B, kRoughTree, 224, 80, 304, 170, 0, 1 << 2 },
{ 0x6B, kRoughTree, 128, 0, 368, 60, 0, 1 << 2 },
{ 0x6B, kRoughTree, 0, 96, 48, 172, 0, 1 << 2 },
{ 0x6B, kRoughTree, 0, 272, 64, 380, 0, 1 << 2 },
{ 0x6B, kRoughTree, 320, 208, 416, 282, 0, 1 << 2 },
{ 0x6B, kRoughTree, 352, 256, 416, 316, 0, 1 << 2 },
{ 0x6B, kRoughTree, 416, 160, 480, 282, 0, 1 << 2 },
{ 0x6B, kRoughTree, 304, 336, 416, 444, 0, 1 << 2 },
{ 0x6B, kRoughTree, 240, 432, 352, 528, 0, 1 << 2 },
{ 0x6B, kRoughLow, 0, 176, 480, 544, 0 },   /* the rock on both sides of the ravine's path is level, only its boulders stand: it was torn into slabs and black slits */
{ 0x6B, kRoughFlat, 228, 366, 248, 440, 0 },   /* seams of the side path, painted on BG1 */
{ 0x6B, kRoughFlat, 224, 476, 244, 544, 0 },
{ 0x6B, kRoughFlat, 12, 460, 32, 544, 0 },
{ 0x6B, kRoughFlat, 32, 436, 64, 480, 0 },
{ 0x6B, kRoughPost, 64, 300, 96, 336, 336 },   /* boulders without an even foot */
{ 0x6B, kRoughPost, 192, 336, 248, 368, 368 },
{ 0x6B, kRoughPost, 256, 336, 316, 396, 396 },
{ 0x6B, kRoughPost, 48, 480, 80, 512, 512 },
{ 0x6B, kRoughPost, 48, 512, 100, 544, 540 },
{ 0x6B, kRoughPost, 176, 368, 208, 416, 416 },
{ 0x6B, kRoughPost, 160, 500, 208, 544, 540 },
{ 0x6B, kRoughFlat, 224, 160, 256, 192, 0 },   /* a loose scrap over the abyss */
{ 0x04, kRoughTree, 144, 32, 368, 112, 80, 1 << 2 },   /* the wood round the ring of stone: one row for each cluster of the drawing, cut where a wider one begins below */
{ 0x04, kRoughTree, 144, 112, 368, 176, 64, 1 << 2 },
{ 0x04, kRoughTree, 144, 176, 336, 240, 64, 1 << 2 },
{ 0x04, kRoughTree, 144, 240, 336, 304, 64, 1 << 2 },
{ 0x04, kRoughTree, 336, 224, 368, 256, 32, 1 << 2 },
{ 0x04, kRoughTree, 144, 304, 368, 400, 96, 1 << 2 },
{ 0x04, kRoughSparks, 336, 176, 368, 224, 0 },   /* the two ways out to the east lead over the leaves: they lie flat */
{ 0x04, kRoughSparks, 336, 256, 368, 304, 0 },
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
// Castles of act 3 and the station of act 4: halls between upright walls, v = the wall's height in px.
{ 0x71, kRoughHall, 0, 0, 0, 0, 112 },
{ 0x72, kRoughHall, 0, 0, 0, 0, 160 },
{ 0x73, kRoughHall, 0, 0, 0, 0, 40 },
{ 0x7D, kRoughHall, 0, 0, 0, 0, 56 },   /* as high as its walls are painted, with their rim */
{ 0x42, kRoughHall, 0, 0, 0, 0, 64 },
{ 0x43, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x45, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x46, kRoughHall, 0, 0, 0, 0, 144 },
{ 0x47, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x12, kRoughHall, 0, 0, 0, 0, 48 },    /* one walks in the pipes, between blocks of stone */
{ 0x12, kRoughFlat, 0, 0, 0x710, 0x5A0, 0, 1 << 3 },
{ 0x12, kRoughFlat, 976, 272, 1056, 304, 0 },    /* where a pipe has caved in */
{ 0x12, kRoughFlat, 1424, 272, 1504, 304, 0 },
{ 0x12, kRoughFlat, 672, 608, 752, 640, 0 },
{ 0x12, kRoughFlat, 1248, 608, 1376, 640, 0 },
{ 0x12, kRoughFlat, 544, 896, 624, 928, 0 },
{ 0x12, kRoughFlat, 1488, 896, 1568, 928, 0 },
{ 0x12, kRoughCard, 208, 800, 256, 864, 0, 1 << 4 },    /* barricades */
{ 0x12, kRoughCard, 896, 320, 944, 384, 0, 1 << 4 },
{ 0x12, kRoughCard, 1600, 496, 1648, 560, 0, 1 << 4 },
{ 0x12, kRoughCard, 480, 640, 528, 704, 0, 1 << 4 },
{ 0x12, kRoughCard, 896, 672, 944, 736, 0, 1 << 4 },
{ 0x12, kRoughCard, 1168, 768, 1216, 832, 0, 1 << 4 },
{ 0x12, kRoughCard, 1600, 944, 1648, 1008, 0, 1 << 4 },
{ 0x12, kRoughCard, 896, 1104, 944, 1168, 0, 1 << 4 },
{ 0x7E, kRoughHall, 0, 0, 0, 0, 80 },
{ 0x7E, kRoughLow, 192, 240, 960, 416, 10 },   /* the lake: no block of stone, a little below its edge */
{ 0x79, kRoughHall, 0, 0, 0, 0, 48 },   /* sewer: blocks of stone, */
{ 0x79, kRoughFlat, 0, 256, 0x700, 0x590, 0, 1 << 3 },   /* and gutters as floors between them */
{ 0x79, kRoughFlat, 288, 272, 368, 304, 0 },   /* where the gutters have fallen in: the black lies on them, or bright water showed through */
{ 0x79, kRoughFlat, 736, 272, 816, 304, 0 },
{ 0x79, kRoughFlat, 400, 608, 544, 640, 0 },
{ 0x79, kRoughFlat, 1040, 608, 1120, 640, 0 },
{ 0x79, kRoughFlat, 224, 896, 304, 928, 0 },
{ 0x79, kRoughFlat, 1168, 896, 1248, 928, 0 },
{ 0x79, kRoughCard, 560, 48, 608, 148, 12, 1 << 3 },   /* the great pipe one comes out of: its middle hung behind it */
{ 0x79, kRoughFlat, 1040, 576, 1120, 608, 0 },
{ 0x42, kRoughBeam, 336, 0, 368, 112, 0 },   /* lifting beams */
{ 0x42, kRoughBeam, 640, 0, 672, 112, 0 },
{ 0x42, kRoughBeam, 480, 352, 512, 480, 0 },
{ 0x43, kRoughTube, 624, 16, 640, 158, 0, 1 << 1 },   /* the outer pipes beside the beam: they were cut above their feet */
{ 0x43, kRoughSide, 592, 72, 624, 128, 0 },   /* plain metal for the sides nobody painted, no ribs of a machine */
{ 0x43, kRoughTube, 704, 16, 720, 158, 0, 1 << 1 },
{ 0x43, kRoughBeam, 656, 0, 688, 160, 0 },   /* lifting beams */
{ 0x44, kRoughBeam, 592, 0, 624, 176, 0 },
{ 0x44, kRoughBeam, 96, 656, 128, 848, 0 },
{ 0x45, kRoughBeam, 448, 464, 480, 640, 0 },
{ 0x46, kRoughBeam, 688, 560, 720, 704, 0 },
{ 0x47, kRoughBeam, 112, 0, 144, 224, 0 },
{ 0x7E, kRoughBeam, 1568, 0, 1600, 176, 0 },
{ 0x00, kRoughBeam, 432, 0, 464, 144, 0 },
{ 0x00, kRoughBeam, 96, 848, 128, 992, 0 },
{ 0x54, kRoughBeam, 864, 0, 896, 160, 0 },
{ 0x54, kRoughBeam, 64, 432, 96, 656, 0 },
{ 0x42, kRoughShine, 32, 144, 64, 176, 144 },
{ 0x42, kRoughShine, 96, 144, 128, 176, 144 },
{ 0x42, kRoughShine, 160, 144, 192, 176, 144 },
{ 0x42, kRoughShine, 240, 144, 272, 176, 144 },
{ 0x42, kRoughShine, 304, 144, 336, 176, 144 },
{ 0x42, kRoughShine, 32, 256, 64, 288, 144 },
{ 0x42, kRoughShine, 112, 256, 144, 288, 144 },
{ 0x42, kRoughShine, 176, 256, 208, 288, 144 },
{ 0x42, kRoughShine, 240, 256, 272, 288, 144 },
{ 0x42, kRoughShine, 32, 368, 64, 400, 144 },
{ 0x42, kRoughShine, 96, 368, 128, 400, 144 },
{ 0x42, kRoughShine, 160, 368, 192, 400, 144 },
{ 0x42, kRoughShine, 224, 368, 256, 400, 144 },
{ 0x42, kRoughShine, 32, 480, 64, 512, 144 },
{ 0x42, kRoughShine, 96, 480, 128, 512, 144 },
{ 0x42, kRoughShine, 160, 480, 192, 512, 144 },
{ 0x42, kRoughShine, 512, 192, 528, 208, 0 },   /* the display of the great machine: so its parts stand on one foot */
{ 0x42, kRoughShine, 272, 464, 288, 480, 0 },   /* that of the console: so the bottles beside it stand in one piece */
{ 0x42, kRoughPost, 480, 96, 608, 104, 164 },   /* its topmost rows: they floated above it */
{ 0x42, kRoughCard, 64, 48, 80, 112, 0, 1 << 7 },   /* the barrel behind the first heater */
{ 0x42, kRoughCard, 64, 112, 96, 128, 52, 1 << 1 },   /* the pipe from this heater to the next; */
{ 0x42, kRoughFlat, 64, 112, 76, 124, 0 },   /* below it is floor, no thin wall */
{ 0x42, kRoughCard, 32, 432, 64, 456, 56, 1 << 1 | 1 << 3 },   /* the fan on the heater in the southern corner */
{ 0x42, kRoughFlat, 464, 448, 528, 512, 0 },   /* the grating under the beam lies on the floor */
{ 0x42, kRoughCard, 32, 320, 64, 344, 56, 1 << 1 | 1 << 3 },   /* the fan on the heater by the western wall: it lay on the floor behind it */
{ 0x42, kRoughCard, 64, 352, 80, 384, 16, 1 << 4 },   /* the bars on the eastern side of the heaters in that column: they lay on the floor */
{ 0x42, kRoughCard, 64, 240, 80, 272, 16, 1 << 4 },
{ 0x42, kRoughCard, 64, 128, 80, 160, 16, 1 << 4 },
{ 0x42, kRoughCard, 288, 240, 304, 272, 16, 1 << 4 },   /* and those of the heater by the eastern wall, with its fan */
{ 0x42, kRoughCard, 304, 208, 336, 232, 56, 1 << 1 | 1 << 3 },
{ 0x42, kRoughPost, 224, 448, 240, 480, 512 },   /* the upper half of the gas bottles stands on the lower one's foot */
{ 0x73, kRoughShine, 272, 80, 304, 112, -88 },
{ 0x73, kRoughShine, 784, 80, 816, 112, -88 },
{ 0x73, kRoughShine, 784, 368, 816, 400, -88 },
{ 0x73, kRoughShine, 944, 368, 976, 400, -88 },
{ 0x73, kRoughShine, 1744, 368, 1776, 400, -88 },
{ 0x73, kRoughShine, 48, 416, 80, 448, -88 },
{ 0x73, kRoughShine, 32, 640, 64, 672, -88 },
{ 0x73, kRoughShine, 688, 640, 720, 672, -88 },
{ 0x73, kRoughShine, 944, 640, 976, 672, -88 },
{ 0x73, kRoughShine, 48, 864, 80, 896, -88 },
{ 0x73, kRoughShine, 1168, 304, 1200, 336, -88 },
{ 0x73, kRoughShine, 1232, 128, 1264, 160, -88 },
{ 0x73, kRoughShine, 1376, 128, 1408, 160, -88 },
{ 0x73, kRoughShine, 1488, 320, 1520, 352, -88 },
{ 0x73, kRoughShine, 1648, 48, 1680, 80, -88 },
{ 0x73, kRoughShine, 1984, 400, 2016, 432, -88 },
{ 0x73, kRoughShine, 1184, 608, 1216, 640, -88 },
{ 0x73, kRoughShine, 1440, 672, 1472, 704, -88 },
{ 0x73, kRoughShine, 1984, 848, 2016, 880, -88 },
{ 0x73, kRoughShine, 976, 1040, 1008, 1072, -88 },
{ 0x16, kRoughShine, 0, 0, 832, 1360, 0, 1 },   /* white claws and bubbles, no lamp */
{ 0x45, kRoughShine, 144, 64, 176, 96, 0 },
{ 0x45, kRoughShine, 208, 64, 240, 96, 0 },
{ 0x45, kRoughShine, 96, 80, 128, 112, 0 },
{ 0x45, kRoughShine, 256, 80, 288, 112, 0 },
{ 0x45, kRoughShine, 48, 128, 96, 160, 0 },   /* green lamps */
{ 0x45, kRoughShine, 288, 128, 336, 160, 0 },
{ 0x45, kRoughShine, 160, 480, 224, 544, 0 },   /* a laser gate */
{ 0x7E, kRoughShine, 1424, 224, 1472, 288, 0 },   /* laser gates */
{ 0x7E, kRoughShine, 1248, 336, 1296, 400, 0 },
{ 0x7E, kRoughShine, 1424, 336, 1472, 400, 0 },
{ 0x7E, kRoughShine, 1280, 96, 1312, 128, 0 },   /* a display */
{ 0x43, kRoughShine, 96, 32, 192, 64, 120 },   /* displays */
{ 0x43, kRoughShine, 256, 32, 384, 64, 120 },
{ 0x43, kRoughShine, 64, 32, 96, 64, 0 },
{ 0x43, kRoughShine, 384, 32, 416, 64, 0 },
{ 0x43, kRoughShine, 208, 16, 240, 48, 0 },
{ 0x43, kRoughShine, 144, 192, 176, 224, 0 },
{ 0x43, kRoughShine, 288, 192, 320, 224, 0 },
{ 0x43, kRoughShine, 384, 192, 416, 224, 0 },
{ 0x43, kRoughShine, 112, 192, 144, 224, 0 },
{ 0x43, kRoughShine, 256, 192, 288, 224, 0 },
{ 0x46, kRoughShine, 352, 608, 432, 640, 0 },   /* displays */
{ 0x46, kRoughShine, 400, 640, 432, 672, 0 },
{ 0x47, kRoughShine, 464, 208, 496, 240, 0 },
{ 0x47, kRoughShine, 656, 208, 688, 240, 0 },
{ 0x47, kRoughFlat, 288, 272, 672, 384, 0 },   /* gratings in the floor: they stood up like gravestones */
{ 0x47, kRoughFlat, 32, 240, 256, 288, 0 },
{ 0x47, kRoughFace, 800, 176, 864, 256, 0 },   /* the heap of broken pipes in the corner */
{ 0x00, kRoughShine, 336, 352, 400, 432, 0 },   /* laser gates */
{ 0x00, kRoughShine, 336, 784, 400, 862, 0 },
{ 0x71, kRoughShine, 464, 224, 496, 256, 0 },
{ 0x71, kRoughShine, 1136, 224, 1168, 256, 0 },
{ 0x71, kRoughShine, 640, 624, 672, 656, 0 },
{ 0x71, kRoughShine, 1184, 624, 1216, 656, 0 },
{ 0x71, kRoughShine, 416, 1024, 448, 1056, 0 },
{ 0x71, kRoughShine, 1408, 1024, 1440, 1056, 0 },
{ 0x71, kRoughWindow, 320, 48, 368, 96, 0 },
{ 0x71, kRoughWindow, 400, 48, 448, 96, 0 },
{ 0x71, kRoughWindow, 544, 48, 592, 96, 0 },
{ 0x71, kRoughWindow, 624, 48, 672, 96, 0 },
{ 0x71, kRoughWindow, 1216, 48, 1264, 96, 0 },
{ 0x71, kRoughWindow, 1296, 48, 1344, 96, 0 },
{ 0x71, kRoughWindow, 1440, 48, 1488, 96, 0 },
{ 0x71, kRoughWindow, 1520, 48, 1568, 96, 0 },
{ 0x71, kRoughWindow, 784, 32, 832, 80, 0 },
{ 0x71, kRoughWindow, 832, 32, 880, 80, 0 },
{ 0x71, kRoughWindow, 1008, 32, 1056, 80, 0 },
{ 0x71, kRoughWindow, 1056, 32, 1104, 80, 0 },
{ 0x72, kRoughWindow, 96, 64, 192, 112, 0 },
{ 0x72, kRoughWindow, 784, 64, 880, 112, 0 },
{ 0x72, kRoughWindow, 320, 30, 352, 148, 0 },
{ 0x72, kRoughWindow, 624, 30, 656, 148, 0 },
{ 0x75, kRoughWindow, 64, 16, 96, 64, 0 },
{ 0x75, kRoughWindow, 240, 96, 272, 144, 0 },
{ 0x75, kRoughWindow, 384, 176, 416, 224, 0 },
{ 0x7E, kRoughAcid, 192, 240, 960, 416, 0 },   /* the lake of acid */
{ 0x7E, kRoughCard, 304, 256, 368, 288, 73, 1 << 1 | 1 << 4 },   /* the first machine in the lake: its eyes are painted on BG2, */
{ 0x7E, kRoughCard, 224, 208, 416, 272, 89, 1 << 1 },   /* it stands upright, one piece on one foot, */
{ 0x7E, kRoughCard, 224, 272, 448, 352, 9, 1 << 1 | 1 << 3 },
{ 0x7E, kRoughFlat, 224, 352, 448, 400, 0, 1 << 1 | 1 << 3 },   /* and what goes down into the acid lies level */
{ 0x7E, kRoughCard, 528, 256, 592, 288, 73, 1 << 1 | 1 << 4 },   /* the second */
{ 0x7E, kRoughCard, 448, 208, 640, 272, 89, 1 << 1 },
{ 0x7E, kRoughCard, 448, 272, 672, 352, 9, 1 << 1 | 1 << 3 },
{ 0x7E, kRoughFlat, 448, 352, 672, 400, 0, 1 << 1 | 1 << 3 },
{ 0x7E, kRoughCard, 752, 256, 816, 288, 73, 1 << 1 | 1 << 4 },   /* the third */
{ 0x7E, kRoughCard, 672, 208, 864, 272, 89, 1 << 1 },
{ 0x7E, kRoughCard, 672, 272, 896, 352, 9, 1 << 1 | 1 << 3 },
{ 0x7E, kRoughFlat, 672, 352, 896, 400, 0, 1 << 1 | 1 << 3 },
{ 0x7E, kRoughSide, 1216, 224, 1248, 288, 0 },   /* plain plates for all sides: the vents of the wall ran round the corners */
{ 0x7E, kRoughPost, 1296, 208, 1344, 224, 288 },   /* the gratings on top of the inner walls: half of each lay on the floor behind them */
{ 0x7E, kRoughPost, 1376, 208, 1424, 224, 288 },
{ 0x7E, kRoughPost, 1472, 208, 1520, 224, 288 },
{ 0x7E, kRoughPost, 1200, 336, 1248, 352, 416 },
{ 0x7E, kRoughPost, 1296, 336, 1344, 352, 416 },
{ 0x7E, kRoughPost, 1376, 336, 1424, 352, 416 },
{ 0x7E, kRoughPost, 1472, 336, 1520, 352, 416 },
{ 0x6E, kRoughCard, 208, 544, 240, 592, -1, 1 << 4 },   /* flags, just before the wall */
{ 0x6E, kRoughCard, 320, 544, 352, 592, -1, 1 << 4 },
{ 0x6E, kRoughCard, 368, 544, 400, 592, -1, 1 << 4 },
{ 0x6E, kRoughCard, 480, 544, 512, 592, -1, 1 << 4 },
{ 0x71, kRoughCard, 1264, 48, 1296, 96, -1, 0 },   /* flags, just before the wall */
{ 0x71, kRoughCard, 704, 240, 736, 288, -1, 0 },
{ 0x71, kRoughCard, 1376, 240, 1408, 288, -1, 0 },
{ 0x71, kRoughCard, 256, 240, 288, 304, -1, 0 },
{ 0x71, kRoughCard, 928, 240, 960, 304, -1, 0 },
{ 0x71, kRoughCard, 1600, 240, 1632, 304, -1, 0 },
{ 0x71, kRoughCard, 928, 432, 960, 480, -1, 0 },
{ 0x71, kRoughCard, 1344, 432, 1376, 480, -1, 0 },
{ 0x71, kRoughCard, 928, 608, 960, 656, -1, 0 },
{ 0x71, kRoughCard, 432, 640, 464, 688, -1, 0 },
{ 0x71, kRoughCard, 1424, 640, 1456, 688, -1, 0 },
{ 0x71, kRoughCard, 512, 832, 544, 880, -1, 0 },
{ 0x71, kRoughCard, 576, 832, 608, 880, -1, 0 },
{ 0x71, kRoughCard, 928, 832, 960, 880, -1, 0 },
{ 0x71, kRoughCard, 1264, 832, 1296, 896, -1, 0 },
{ 0x71, kRoughCard, 1360, 832, 1392, 896, -1, 0 },
{ 0x71, kRoughCard, 928, 1008, 960, 1056, -1, 0 },
{ 0x71, kRoughCard, 656, 1040, 688, 1088, -1, 0 },
{ 0x71, kRoughCard, 1200, 1040, 1232, 1088, -1, 0 },
{ 0x72, kRoughCard, 128, 608, 160, 656, -1, 0 },   /* flags, just before the wall */
{ 0x6E, kRoughCard, 176, 608, 208, 656, 0 },   /* suits of armour */
{ 0x6E, kRoughCard, 240, 608, 272, 656, 0 },
{ 0x6E, kRoughCard, 448, 608, 480, 656, 0 },
{ 0x6E, kRoughCard, 512, 608, 544, 656, 0 },
{ 0x6E, kRoughCard, 80, 128, 112, 176, 0 },
{ 0x6E, kRoughCard, 176, 128, 208, 176, 0 },
{ 0x6E, kRoughCard, 304, 752, 336, 800, 0 },
{ 0x6E, kRoughCard, 384, 752, 416, 800, 0 },
{ 0x71, kRoughCard, 688, 1424, 704, 1456, 56, 1 << 4 | 1 << 5 },   /* torches at the two free pillars, holder and flame */
{ 0x71, kRoughCard, 736, 1424, 752, 1456, 56, 1 << 4 | 1 << 5 },
{ 0x71, kRoughCard, 816, 1424, 832, 1456, 56, 1 << 4 | 1 << 5 },
{ 0x71, kRoughCard, 864, 1424, 880, 1456, 56, 1 << 4 | 1 << 5 },
{ 0x72, kRoughCard, 288, 304, 304, 336, 104, 1 << 3 | 1 << 4 },   /* and at the pillars of the two corridors */
{ 0x72, kRoughCard, 368, 304, 384, 336, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 592, 304, 608, 336, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 672, 304, 688, 336, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 288, 576, 304, 608, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 368, 576, 384, 608, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 592, 576, 608, 608, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughCard, 672, 576, 688, 608, 104, 1 << 3 | 1 << 4 },
{ 0x72, kRoughFlat, 56, 256, 232, 288, 0 },   /* as in 0x71: the southern rims lie on the floor, the black behind them a little lower */
{ 0x72, kRoughFlat, 56, 288, 232, 312, -2 },
{ 0x72, kRoughFlat, 744, 256, 920, 288, 0 },
{ 0x72, kRoughFlat, 744, 288, 920, 312, -2 },
{ 0x72, kRoughFlat, 56, 528, 232, 560, 18 },
{ 0x72, kRoughFlat, 56, 560, 232, 584, 16 },
{ 0x72, kRoughFlat, 744, 528, 920, 560, 18 },
{ 0x72, kRoughFlat, 744, 560, 920, 584, 16 },
{ 0x72, kRoughFlat, 56, 800, 232, 832, 0 },
{ 0x72, kRoughFlat, 744, 800, 920, 832, 0 },
{ 0x72, kRoughFlat, 240, 784, 432, 880, 18 },
{ 0x72, kRoughFlat, 544, 784, 736, 880, 18 },
{ 0x72, kRoughFlat, 0, 832, 240, 928, -2 },
{ 0x72, kRoughFlat, 240, 880, 736, 928, 16 },
{ 0x72, kRoughFlat, 432, 832, 544, 880, 16 },
{ 0x72, kRoughFlat, 736, 832, 976, 928, -2 },
{ 0x72, kRoughFlat, 32, 184, 64, 288, 0 },   /* the dark behind the side doors, down to the southern rim: a block stood there, and south of it lay a second carpet */
{ 0x72, kRoughFlat, 32, 288, 56, 312, -2 },
{ 0x72, kRoughFlat, 32, 456, 64, 560, 18 },
{ 0x72, kRoughFlat, 32, 560, 56, 584, 16 },
{ 0x72, kRoughFlat, 32, 728, 64, 832, 0 },
{ 0x72, kRoughFlat, 912, 184, 944, 288, 0 },
{ 0x72, kRoughFlat, 920, 288, 944, 312, -2 },
{ 0x72, kRoughFlat, 912, 456, 944, 560, 18 },
{ 0x72, kRoughFlat, 920, 560, 944, 584, 16 },
{ 0x72, kRoughFlat, 912, 728, 944, 832, 0 },
{ 0x72, kRoughCard, 864, 224, 880, 272, 0, 0 },   /* a candlestick beside the pillar: with the dark behind the door level it was torn in two */
{ 0x71, kRoughCard, 704, 288, 736, 336, 0 },   /* suits of armour */
{ 0x71, kRoughCard, 1376, 288, 1408, 336, 0 },
{ 0x71, kRoughCard, 432, 688, 464, 736, 0 },
{ 0x71, kRoughCard, 1424, 688, 1456, 736, 0 },
{ 0x71, kRoughCard, 496, 880, 528, 928, 0 },
{ 0x71, kRoughCard, 592, 880, 624, 928, 0 },
{ 0x71, kRoughCard, 656, 1088, 688, 1136, 0 },
{ 0x71, kRoughCard, 1200, 1088, 1232, 1136, 0 },
{ 0x71, kRoughFlat, 280, 180, 1616, 208, 26 },   /* the southern rims of chambers and corridors lie on the floor, as painted, */
{ 0x71, kRoughFlat, 280, 208, 1616, 216, 24 },   /* and the black behind them a little lower: at the floor's own height the floor was mirrored behind the rim */
{ 0x71, kRoughFlat, 208, 384, 1680, 392, 26 },
{ 0x71, kRoughFlat, 896, 392, 992, 416, 26 },
{ 0x71, kRoughFlat, 208, 392, 896, 416, 24 },
{ 0x71, kRoughFlat, 992, 392, 1680, 416, 24 },
{ 0x71, kRoughFlat, 912, 416, 976, 424, 24 },
{ 0x71, kRoughFlat, 232, 576, 896, 608, 16 },
{ 0x71, kRoughFlat, 232, 608, 896, 616, 14 },
{ 0x71, kRoughFlat, 992, 576, 1656, 608, 16 },
{ 0x71, kRoughFlat, 992, 608, 1656, 616, 14 },
{ 0x71, kRoughFlat, 208, 784, 1680, 792, 26 },
{ 0x71, kRoughFlat, 896, 792, 992, 816, 26 },
{ 0x71, kRoughFlat, 208, 792, 896, 816, 24 },
{ 0x71, kRoughFlat, 992, 792, 1680, 816, 24 },
{ 0x71, kRoughFlat, 912, 816, 976, 824, 24 },
{ 0x71, kRoughFlat, 232, 976, 896, 1008, 16 },
{ 0x71, kRoughFlat, 232, 1008, 896, 1016, 14 },
{ 0x71, kRoughFlat, 992, 976, 1656, 1008, 16 },
{ 0x71, kRoughFlat, 992, 1008, 1656, 1016, 14 },
{ 0x71, kRoughFlat, 0, 1184, 1888, 1200, 26 },
{ 0x71, kRoughFlat, 736, 1200, 832, 1216, 26 },
{ 0x71, kRoughFlat, 0, 1200, 620, 1568, 24 },
{ 0x71, kRoughFlat, 948, 1200, 1888, 1568, 24 },
{ 0x71, kRoughFlat, 620, 1200, 736, 1224, 24 },
{ 0x71, kRoughFlat, 832, 1200, 948, 1224, 24 },
{ 0x71, kRoughFlat, 736, 1216, 832, 1224, 24 },
{ 0x75, kRoughTube, 176, 272, 224, 432, -110, 1 << 2 },   /* the giant pipes */
{ 0x75, kRoughTube, 288, 336, 336, 432, -110, 1 << 2 },
{ 0x75, kRoughFlat, 352, 320, 368, 464, 0 },   /* the rails of the southern stairs: straight, on the level of the steps */
{ 0x75, kRoughFlat, 416, 320, 432, 464, 0 },
{ 0x75, kRoughBlock, 352, 320, 368, 464, 14 },
{ 0x75, kRoughBlock, 416, 352, 432, 384, 14 },   /* the piece with the torch */
{ 0x75, kRoughBlock, 416, 320, 432, 464, 14 },
{ 0x75, kRoughBlock, 112, 144, 128, 256, 12 },   /* the rail of the upper floor */
{ 0x75, kRoughCard, 320, 160, 336, 192, -1, 0 },   /* torches on the wall */
{ 0x75, kRoughCard, 176, 80, 192, 112, -1, 0 },
{ 0x46, kRoughTube, 352, 32, 368, 208, 0, 1 << 1 },   /* pipes before the wall */
{ 0x46, kRoughTube, 368, 16, 384, 112, 72, 1 << 1 },
{ 0x46, kRoughTube, 384, 16, 400, 112, 72, 1 << 1 },
{ 0x46, kRoughTube, 400, 32, 416, 208, 0, 1 << 1 },
{ 0x46, kRoughTube, 416, 64, 432, 176, 8, 1 << 1 },
{ 0x46, kRoughTube, 560, 64, 576, 176, 8, 1 << 1 },
{ 0x46, kRoughTube, 576, 32, 592, 208, 0, 1 << 1 },
{ 0x46, kRoughTube, 592, 16, 608, 112, 72, 1 << 1 },
{ 0x46, kRoughTube, 608, 16, 624, 112, 72, 1 << 1 },
{ 0x46, kRoughTube, 624, 32, 640, 208, 0, 1 << 1 },
{ 0x46, kRoughBlock, 464, 144, 528, 208, -16 },   /* the lift's platform */
{ 0x46, kRoughFlat, 464, 320, 480, 368, 36 },   /* the corridor's sides, as low as the southern wall */
{ 0x46, kRoughFlat, 512, 320, 528, 368, 36 },
{ 0x46, kRoughFlat, 480, 336, 512, 368, 8 },
{ 0x46, kRoughFlat, 256, 704, 296, 768, 8 },   /* a cable on the floor */
{ 0x46, kRoughFlat, 96, 704, 144, 768, 8 },
{ 0x46, kRoughFlat, 448, 384, 544, 544, 8 },   /* the front below it lies as in the flat picture: as a tower it was two planks 152 high */
{ 0x46, kRoughFlat, 464, 368, 528, 384, 36 },
{ 0x46, kRoughCard, 480, 560, 512, 640, 48 },   /* the vent over the way out, one front with its frame */
{ 0x46, kRoughTree, 272, 608, 352, 704, 0, 1 << 7 },   /* the two heaps of crates, painted on both layers: a tree takes them from both */
{ 0x46, kRoughTree, 96, 656, 144, 720, 0, 1 << 7 },
{ 0x46, kRoughCard, 64, 688, 96, 768, 0, 1 << 3 },   /* the bushes on the floor: they rose as black bars. The cables between them stay on the floor */
{ 0x46, kRoughCard, 96, 736, 144, 768, 0, 1 << 3 },
{ 0x46, kRoughCard, 288, 700, 352, 768, 0, 1 << 3 },
{ 0x46, kRoughCard, 64, 768, 352, 816, 0, 1 << 3 },
{ 0x46, kRoughFlat, 144, 720, 176, 752, 8 },   /* the plate with the fan west of the stairs lies level like the eastern one: it was broken in two */
{ 0x45, kRoughCard, 48, 128, 96, 160, 0 },   /* green light before the wall */
{ 0x45, kRoughCard, 288, 128, 336, 160, 0 },
{ 0x45, kRoughCard, 144, 64, 176, 96, -1, 0xFF },   /* displays */
{ 0x45, kRoughCard, 208, 64, 240, 96, -1, 0xFF },
{ 0x45, kRoughCard, 96, 80, 128, 112, -1, 0xFF },
{ 0x45, kRoughCard, 256, 80, 288, 112, -1, 0xFF },
{ 0x0D, kRoughTree, 256, 608, 336, 800, 0, 1 << 7 },   /* the great pillar, on both layers as a tree is, */
{ 0x0D, kRoughTree, 64, 672, 112, 848, 0, 1 << 7 },   /* the pillars at the sides */
{ 0x0D, kRoughTree, 480, 672, 528, 848, 0, 1 << 7 },
{ 0x0D, kRoughCard, 240, 752, 272, 800, 0, 1 << 2 },   /* and the armour before it */
{ 0x0D, kRoughCard, 144, 544, 176, 592, -1 },
{ 0x0D, kRoughCard, 256, 544, 288, 592, -1 },
{ 0x0D, kRoughCard, 304, 544, 336, 592, -1 },
{ 0x0D, kRoughCard, 416, 544, 448, 592, -1 },
{ 0x0F, kRoughCard, 224, 16, 256, 64, -1 },
{ 0x0F, kRoughCard, 880, 208, 912, 256, -1 },
{ 0x11, kRoughCard, 240, 320, 272, 368, -1 },
{ 0x78, kRoughCard, 192, 320, 224, 368, -1 },
{ 0x78, kRoughCard, 272, 320, 304, 368, -1 },
{ 0x0D, kRoughCard, 112, 608, 144, 656, 0 },
{ 0x0D, kRoughCard, 384, 608, 416, 656, 0 },
{ 0x0D, kRoughCard, 448, 608, 480, 656, 0 },
{ 0x0F, kRoughCard, 96, 240, 128, 288, 0 },
{ 0x0F, kRoughCard, 128, 240, 160, 288, 0 },
{ 0x0F, kRoughBlock, 160, 608, 176, 640, 0 },   /* the four torches on the side walls in the south: a piece of paving stood upright behind each, */
{ 0x0F, kRoughBlock, 304, 608, 320, 640, 0 },
{ 0x0F, kRoughBlock, 432, 608, 448, 640, 0 },
{ 0x0F, kRoughBlock, 832, 608, 848, 640, 0 },
{ 0x0F, kRoughCard, 160, 608, 176, 624, 16, 1 << 4 },   /* the flame is on BG2, before it BG1 paints the floor once more, */
{ 0x0F, kRoughCard, 304, 608, 320, 624, 16, 1 << 4 },
{ 0x0F, kRoughCard, 432, 608, 448, 624, 16, 1 << 4 },
{ 0x0F, kRoughCard, 832, 608, 848, 624, 16, 1 << 4 },
{ 0x0F, kRoughCard, 160, 624, 176, 636, 4, 1 << 5 },   /* and the bracket is on BG1 */
{ 0x0F, kRoughCard, 304, 624, 320, 636, 4, 1 << 5 },
{ 0x0F, kRoughCard, 432, 624, 448, 636, 4, 1 << 5 },
{ 0x0F, kRoughCard, 832, 624, 848, 636, 4, 1 << 5 },
{ 0x10, kRoughCard, 176, 208, 208, 256, 0 },
{ 0x10, kRoughCard, 272, 208, 304, 256, 0 },
{ 0x11, kRoughCard, 160, 464, 192, 512, 0 },
{ 0x11, kRoughCard, 304, 496, 320, 512, -1, 1 << 4 },   /* the green flame on the wall below the stairs: it was missing */
{ 0x78, kRoughCard, 192, 464, 224, 512, 0 },
{ 0x78, kRoughCard, 272, 464, 304, 512, 0 },
{ 0x7D, kRoughWindow, 576, 64, 608, 96, 0 },
{ 0x7D, kRoughWindow, 672, 64, 704, 96, 0 },
{ 0x7D, kRoughWindow, 64, 96, 96, 128, 0 },
{ 0x7D, kRoughWindow, 112, 96, 144, 128, 0 },
{ 0x7D, kRoughWindow, 832, 96, 864, 128, 0 },
{ 0x7D, kRoughWindow, 880, 96, 912, 128, 0 },
{ 0x7D, kRoughWindow, 928, 96, 960, 128, 0 },
{ 0x7D, kRoughWindow, 1056, 96, 1088, 128, 0 },
{ 0x7D, kRoughWindow, 1152, 96, 1184, 128, 0 },
{ 0x7D, kRoughWindow, 1344, 96, 1376, 128, 0 },
{ 0x7D, kRoughWindow, 1472, 96, 1504, 128, 0 },
{ 0x7D, kRoughWindow, 1568, 96, 1600, 128, 0 },
{ 0x7D, kRoughWindow, 1616, 96, 1648, 128, 0 },
{ 0x7D, kRoughWindow, 384, 240, 416, 272, 0 },
{ 0x7D, kRoughWindow, 224, 304, 256, 336, 0 },
{ 0x7D, kRoughWindow, 272, 304, 304, 336, 0 },
{ 0x7D, kRoughWindow, 320, 304, 352, 336, 0 },
{ 0x7D, kRoughWindow, 992, 304, 1024, 336, 0 },
{ 0x7D, kRoughWindow, 1552, 336, 1584, 368, 0 },
{ 0x7D, kRoughWindow, 1600, 336, 1632, 368, 0 },
{ 0x7D, kRoughWindow, 1344, 352, 1376, 384, 0 },
{ 0x7D, kRoughWindow, 1392, 352, 1424, 384, 0 },
{ 0x7D, kRoughWindow, 1440, 352, 1472, 384, 0 },
{ 0x7D, kRoughWindow, 64, 640, 96, 672, 0 },
{ 0x7D, kRoughWindow, 112, 640, 144, 672, 0 },
{ 0x7D, kRoughWindow, 384, 640, 416, 672, 0 },
{ 0x7D, kRoughWindow, 848, 640, 880, 672, 0 },
{ 0x7D, kRoughWindow, 896, 640, 928, 672, 0 },
{ 0x7D, kRoughWindow, 1088, 640, 1120, 672, 0 },
{ 0x7D, kRoughWindow, 1152, 640, 1184, 672, 0 },
{ 0x7D, kRoughWindow, 1008, 704, 1040, 736, 0 },
{ 0x7D, kRoughWindow, 224, 848, 256, 880, 0 },
{ 0x7D, kRoughWindow, 272, 848, 304, 880, 0 },
{ 0x7D, kRoughWindow, 320, 848, 352, 880, 0 },
{ 0x7D, kRoughFlat, 832, 688, 944, 704, 0 },   /* a kitchen: the floor begins at the foot of the wall, */
{ 0x7D, kRoughCard, 832, 672, 864, 692, 12, 0 },   /* a crate */
{ 0x7D, kRoughCard, 912, 672, 944, 692, 12, 0 },   /* and barrels stand on it: the wall bent round them and tore its windows */
{ 0x7D, kRoughCard, 944, 592, 1008, 640, 80, 1 << 6 },   /* four of the chimneys, each one piece on the foot of its fire */
{ 0x7D, kRoughCard, 944, 640, 992, 672, 48, 1 << 6 },
{ 0x7D, kRoughCard, 944, 672, 992, 708, 12, 1 << 6 },
{ 0x7D, kRoughCard, 480, 192, 544, 240, 80, 1 << 6 },
{ 0x7D, kRoughCard, 480, 240, 528, 272, 48, 1 << 6 },
{ 0x7D, kRoughCard, 480, 272, 528, 308, 12, 1 << 6 },
{ 0x7D, kRoughCard, 1648, 288, 1712, 336, 80, 1 << 6 },
{ 0x7D, kRoughCard, 1648, 336, 1696, 368, 48, 1 << 6 },
{ 0x7D, kRoughCard, 1648, 368, 1696, 404, 12, 1 << 6 },
{ 0x7D, kRoughCard, 480, 592, 544, 640, 80, 1 << 6 },
{ 0x7D, kRoughCard, 480, 640, 528, 672, 48, 1 << 6 },
{ 0x7D, kRoughCard, 480, 672, 528, 708, 12, 1 << 6 },
{ 0x7D, kRoughGap, 216, 368, 360, 384, -56 },   /* the rims south of the corridors: they lay on the floor, and more floor came behind them */
{ 0x7D, kRoughGap, 984, 368, 1032, 384, -56 },
{ 0x7D, kRoughGap, 216, 912, 360, 928, -56 },
{ 0x7D, kRoughGap, 1000, 768, 1048, 784, -56 },
{ 0x7D, kRoughGap, 776, 496, 816, 512, -56 },
{ 0x7D, kRoughGap, 1488, 592, 1536, 608, -56 },
{ 0x7D, kRoughBlock, 608, 32, 672, 112, 56 },   /* wherever a door, a flight of stairs or a chimney goes through a wall, the stone behind it fell away to the floor and the stone beside it rose there as pale spikes:
{ 0x7D, kRoughBlock, 1088, 32, 1152, 144, 56 },
{ 0x7D, kRoughBlock, 656, 176, 704, 448, 56 },   /* two flights of stairs, */
{ 0x7D, kRoughBlock, 672, 528, 720, 848, 56 },
{ 0x7D, kRoughBlock, 480, 32, 528, 288, 56 },   /* four chimneys, each with the rim to its right */
{ 0x7D, kRoughBlock, 480, 520, 528, 688, 56 },
{ 0x7D, kRoughBlock, 528, 32, 544, 1120, 56 },
{ 0x7D, kRoughBlock, 944, 512, 976, 688, 56 },
{ 0x7D, kRoughBlock, 976, 368, 992, 688, 56 },
{ 0x7D, kRoughBlock, 992, 368, 1008, 760, 56 },
{ 0x7D, kRoughBlock, 1648, 240, 1664, 384, 56 },
{ 0x7D, kRoughBlock, 1664, 32, 1696, 384, 56 },
{ 0x7D, kRoughBlock, 1696, 32, 1712, 688, 56 },
{ 0x7D, kRoughBlock, 48, 976, 128, 1020, 12 },   /* laid tables, with the chairs round them: the tables stood as high as the walls, with pale splinters for legs */
{ 0x7D, kRoughCard, 64, 960, 80, 976, 0, 0 },
{ 0x7D, kRoughCard, 96, 960, 112, 976, 0, 0 },
{ 0x7D, kRoughCard, 64, 992, 80, 1024, 0, 1 << 1 },
{ 0x7D, kRoughCard, 96, 992, 112, 1024, 0, 1 << 1 },
{ 0x7D, kRoughCard, 128, 976, 144, 1008, 0, 0 },
{ 0x7D, kRoughBlock, 48, 432, 128, 476, 12 },
{ 0x7D, kRoughCard, 64, 416, 80, 432, 0, 0 },
{ 0x7D, kRoughCard, 96, 416, 112, 432, 0, 0 },
{ 0x7D, kRoughCard, 64, 448, 80, 480, 0, 1 << 1 },
{ 0x7D, kRoughCard, 96, 448, 112, 480, 0, 1 << 1 },
{ 0x7D, kRoughCard, 128, 432, 144, 464, 0, 0 },
{ 0x7D, kRoughBlock, 384, 992, 432, 1036, 12 },   /* and two tables with weapons */
{ 0x7D, kRoughBlock, 464, 992, 512, 1036, 12 },
{ 0x54, kRoughHall, 0, 0, 0, 0, 72 },
{ 0x54, kRoughFlat, 0, 0, 96, 528, 0 },   /* the black outside is as low as the halls: it lay at 26 and lifted the walls beside it */
{ 0x54, kRoughFlat, 96, 288, 640, 464, 0 },
{ 0x54, kRoughFlat, 96, 464, 256, 480, 0 },
{ 0x54, kRoughFlat, 512, 464, 624, 480, 0 },
{ 0x54, kRoughFlat, 704, 288, 960, 528, 0 },
{ 0x54, kRoughFlat, 752, 528, 960, 752, 0 },
{ 0x54, kRoughFlat, 864, 256, 960, 288, 0 },
{ 0x54, kRoughFlat, 624, 336, 720, 528, 0 },   /* the front below the way out lies as in the flat picture */
{ 0x54, kRoughFlat, 656, 256, 688, 320, 0 },   /* the way out in the south */
{ 0x54, kRoughFlat, 640, 256, 656, 320, 28 },   /* between sides as low as the southern wall */
{ 0x54, kRoughFlat, 688, 256, 704, 320, 28 },
{ 0x54, kRoughFlat, 640, 320, 704, 336, 28 },
{ 0x54, kRoughSide, 132, 496, 188, 556, 0 },   /* plain metal: pipes were painted on the sides */
{ 0x54, kRoughTube, 32, 640, 48, 688, 0, 1 << 1 | 1 << 4 },   /* the feet of the pipes beside the stairs: round */
{ 0x54, kRoughTube, 112, 640, 128, 688, 0, 1 << 1 | 1 << 4 },
{ 0x54, kRoughTube, 624, 640, 640, 688, 0, 1 << 1 | 1 << 4 },
{ 0x54, kRoughTube, 704, 640, 720, 688, 0, 1 << 1 | 1 << 4 },
{ 0x54, kRoughTube, 832, 144, 848, 192, 0, 1 << 1 | 1 << 4 },
{ 0x54, kRoughTube, 912, 144, 928, 192, 0, 1 << 1 | 1 << 4 },
{ 0x44, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x44, kRoughSide, 576, 248, 672, 320, 0 },   /* the sides of the halls are of the riveted plates in the south: they were black boards with blue teeth */
{ 0x44, kRoughBlock, 544, 172, 548, 176, 0 },   /* the two pairs of pipes beside the lifting beam, each one piece down to its foot. The dots of ground leave the wall behind them as it is */
{ 0x44, kRoughBlock, 640, 172, 644, 176, 0 },
{ 0x44, kRoughCard, 544, 48, 576, 176, 0, 1 << 2 },
{ 0x44, kRoughCard, 640, 48, 672, 176, 0, 1 << 2 },
{ 0x44, kRoughPost, 576, 224, 688, 232, 320 },   /* the front edge of the southern wall is as high as the wall: as a rail of its own it stood loose before it */
{ 0x00, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x45, kRoughSide, 304, 544, 384, 640, 0 },   /* metal, not the planks of the throne */
{ 0x45, kRoughFlat, 384, 448, 544, 496, 0 },   /* the black outside north of the lifting beam: a tower stood there */
{ 0x45, kRoughPost, 128, 432, 160, 448, 532 },   /* the corners of the southern wall at the corridor */
{ 0x45, kRoughPost, 224, 432, 256, 448, 532 },
{ 0x45, kRoughFace, 160, 240, 224, 304, 0 },   /* the foot of the throne is one front: its emblem was buried in it */
{ 0x4C, kRoughSide, 72, 40, 104, 104, 0 },   /* the masonry beside the gate: the sides of the walls along the court */
{ 0x4C, kRoughBlock, 16, 140, 20, 144, 0 },   /* a dot of ground under a corner of each buttress: a cutout that stands on a block leaves the wall behind it as it is, */
{ 0x4C, kRoughBlock, 272, 140, 276, 144, 0 },
{ 0x4C, kRoughBlock, 16, 252, 20, 256, 0 },
{ 0x4C, kRoughBlock, 272, 252, 276, 256, 0 },
{ 0x4C, kRoughCard, 16, 32, 80, 144, 0, 1 << 2 },   /* and the four slanting buttresses stand upright on their southern edge: on the sheets they were torn into shards */
{ 0x4C, kRoughCard, 272, 32, 336, 144, 0, 1 << 2 },
{ 0x4C, kRoughCard, 16, 144, 80, 256, 0, 1 << 2 },
{ 0x4C, kRoughCard, 272, 144, 336, 256, 0, 1 << 2 },
{ 0x51, kRoughSide, 148, 56, 196, 100, 0 },   /* the hut's wall; further east a ninth of it is black */
{ 0x2D, kRoughSide, 1456, 1084, 1520, 1148, 0 },   /* dark masonry, not the green of the pillars */
/* Black between and round the rooms is stone here too; the depth is that of the tallest wall that faces us. */
{ 0x0E, kRoughHall, 0, 0, 0, 0, 160 },
{ 0x10, kRoughHall, 0, 0, 0, 0, 176 },
{ 0x14, kRoughHall, 0, 0, 0, 0, 144 },
{ 0x14, kRoughFlat, 128, 316, 384, 560, 48 },   /* the sunken part with its stairs, niches and shelves is level with the gallery round it: as steps its slanting rails were splinters */
{ 0x14, kRoughCard, 224, 444, 288, 510, 9, 1 << 4 },   /* the iron globe before it */
{ 0x14, kRoughCard, 160, 476, 176, 512, 9, 1 << 3 },   /* the candlestick beside the desk */
{ 0x2E, kRoughHall, 0, 0, 0, 0, 128 },
{ 0x30, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x4A, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x4A, kRoughFlat, 96, 416, 224, 448, 0 },   /* the stairs down in the south */
{ 0x4A, kRoughFlat, 0, 160, 32, 448, 0 },   /* the pipes along both sides run to the north, as one sees them from above: level with the floor. As upright pieces they were leaning stubs before bare boards */
{ 0x4A, kRoughFlat, 288, 160, 320, 448, 0 },
{ 0x4A, kRoughFlat, 32, 380, 288, 448, 0 },   /* the coils, bends and tanks beside the stairs in the south lie as in the flat picture */
{ 0x4B, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x4B, kRoughSide, 336, 1184, 392, 1228, 0 },   /* what the rock is made of at its sides: its finest front. They were flat striped boards */
{ 0x4B, kRoughFlat, 208, 1492, 232, 1536, 0 },   /* the shore there is level: white splinters stood on it */
{ 0x51, kRoughTall, 0, 0, 0, 0, 56 },
{ 0x51, kRoughFlat, 0, 184, 800, 304, 0 },
{ 0x51, kRoughFlat, 32, 160, 96, 184, 0 },
{ 0x51, kRoughFlat, 0, 488, 800, 608, 0 },
{ 0x51, kRoughFlat, 0, 792, 800, 896, 0 },
{ 0x51, kRoughSide, 208, 36, 236, 64, 0 },   /* the outer sides of the huts are of the dark around them: rags of the inner wall hung beside each */
{ 0x5D, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x5E, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x5F, kRoughFlat, 0, 0, 848, 16, 0 },
{ 0x5F, kRoughSparks, 0, 16, 848, 896, 0 },   /* the dark maze: all that is painted is floor, and its walls are found by touch. As a hall they shone in the lamp, and they hid people */
{ 0x5F, kRoughFlat, 80, 16, 160, 52, 0 },   /* the pieces of it one sees: here the spikes stand */
{ 0x5F, kRoughFlat, 128, 80, 208, 116, 0 },
{ 0x5F, kRoughFlat, 592, 16, 672, 52, 0 },
{ 0x5F, kRoughFlat, 592, 224, 672, 260, 0 },
{ 0x5F, kRoughFlat, 192, 352, 272, 404, 0 },
{ 0x5F, kRoughFlat, 560, 360, 640, 404, 0 },
{ 0x5F, kRoughFlat, 656, 560, 736, 596, 0 },
{ 0x5F, kRoughFlat, 672, 752, 752, 788, 0 },
{ 0x5F, kRoughFlat, 144, 512, 180, 544, 0 },
{ 0x60, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x63, kRoughHall, 0, 0, 0, 0, 64 },
{ 0x64, kRoughHall, 0, 0, 0, 0, 128 },
{ 0x6F, kRoughHall, 0, 0, 0, 0, 160 },
{ 0x6F, kRoughFlat, 0, 352, 496, 464, 0 },   /* floor, rim and black in the south: it stood as a stair with floor behind it */
{ 0x6F, kRoughBlock, 160, 240, 320, 304, 16 },   /* the table */
{ 0x6F, kRoughCard, 176, 288, 192, 320, 0, 0 },   /* the chairs before it */
{ 0x6F, kRoughCard, 208, 288, 224, 320, 0, 0 },
{ 0x6F, kRoughCard, 256, 288, 272, 320, 0, 0 },
{ 0x6F, kRoughCard, 288, 288, 304, 320, 0, 0 },
{ 0x6F, kRoughCard, 176, 224, 192, 240, 0, 0 },   /* and behind it, with the throne */
{ 0x6F, kRoughCard, 208, 224, 224, 240, 0, 0 },
{ 0x6F, kRoughCard, 224, 208, 256, 240, 0, 0 },
{ 0x6F, kRoughCard, 256, 224, 272, 240, 0, 0 },
{ 0x6F, kRoughCard, 288, 224, 304, 240, 0, 0 },
{ 0x6F, kRoughCard, 112, 256, 128, 304, 0, 0 },   /* candlesticks */
{ 0x6F, kRoughCard, 352, 256, 368, 304, 0, 0 },
{ 0x6F, kRoughCard, 64, 320, 80, 352, 0, 0 },
{ 0x6F, kRoughCard, 400, 320, 416, 352, 0, 0 },
{ 0x6F, kRoughCard, 128, 352, 144, 384, 0, 0 },
{ 0x6F, kRoughCard, 160, 352, 176, 384, 0, 0 },
{ 0x6F, kRoughCard, 304, 352, 320, 384, 0, 0 },
{ 0x6F, kRoughCard, 336, 352, 352, 384, 0, 0 },
{ 0x6F, kRoughFlat, 16, 112, 32, 352, 0 },   /* the painted edge along both sides lies on the floor: it hung on the walls in slats */
{ 0x6F, kRoughFlat, 448, 112, 464, 352, 0 },
{ 0x6F, kRoughSide, 96, 80, 112, 176, 0 },   /* a pillar, not battlements, for the sides nobody painted */
{ 0x74, kRoughHall, 0, 0, 0, 0, 96 },
{ 0x74, kRoughBlock, 160, 304, 192, 336, 16 },   /* a crate: it stood on a stone column */
{ 0x74, kRoughCard, 288, 560, 352, 624, 0, 0 },   /* crate and cart in the south */
{ 0x74, kRoughFlat, 0, 488, 144, 800, 0 },   /* the rock and the three great pillars in the south lie flat: torn into blades over pale haze they covered the path */
{ 0x74, kRoughFlat, 144, 556, 832, 800, 0 },
{ 0x74, kRoughFlat, 192, 336, 320, 384, 0 },   /* the peaks before the upper path */
{ 0x74, kRoughFlat, 320, 352, 336, 384, 0 },
{ 0x74, kRoughFlat, 512, 360, 608, 392, 0 },
{ 0x74, kRoughFlat, 600, 336, 776, 368, 0 },
{ 0x74, kRoughFlat, 192, 1056, 480, 1120, 0 },   /* the rocks before the great pot's platform */
{ 0x77, kRoughHall, 0, 0, 0, 0, 112 },
{ 0x77, kRoughFlat, 128, 96, 352, 176, 48 },   /* the stage lies as high as its front is painted, */
{ 0x77, kRoughFlat, 208, 176, 272, 180, 46 },   /* and its stairs go down from it */
{ 0x77, kRoughFlat, 208, 180, 272, 184, 42 },
{ 0x77, kRoughFlat, 208, 184, 272, 188, 38 },
{ 0x77, kRoughFlat, 208, 188, 272, 192, 34 },
{ 0x77, kRoughFlat, 208, 192, 272, 196, 30 },
{ 0x77, kRoughFlat, 208, 196, 272, 200, 26 },
{ 0x77, kRoughFlat, 208, 200, 272, 204, 22 },
{ 0x77, kRoughFlat, 208, 204, 272, 208, 18 },
{ 0x77, kRoughFlat, 208, 208, 272, 212, 14 },
{ 0x77, kRoughFlat, 208, 212, 272, 216, 10 },
{ 0x77, kRoughFlat, 208, 216, 272, 220, 6 },
{ 0x77, kRoughFlat, 208, 220, 272, 224, 2 },
{ 0x77, kRoughCard, 128, 48, 160, 172, 4, 0 },   /* the curtains hang in one piece */
{ 0x77, kRoughCard, 320, 48, 352, 172, 4, 0 },
{ 0x77, kRoughCard, 160, 96, 176, 128, 0, 0 },   /* chests and barrels, */
{ 0x77, kRoughCard, 176, 80, 208, 112, 0, 0 },
{ 0x77, kRoughCard, 208, 48, 240, 112, 0, 0 },
{ 0x77, kRoughCard, 240, 48, 272, 112, 0, 0 },   /* a bookcase */
{ 0x77, kRoughCard, 272, 80, 304, 112, 0, 0 },
{ 0x77, kRoughCard, 304, 96, 320, 128, 0, 0 },
{ 0x77, kRoughCard, 160, 128, 176, 176, 0, 0 },   /* and the two candlesticks stand on it */
{ 0x77, kRoughCard, 304, 128, 320, 176, 0, 0 },
{ 0x77, kRoughCard, 336, 208, 368, 240, 0, 1 << 5 },   /* a barrel in the hall: a pole ran from it up to the balcony */
{ 0x7A, kRoughHall, 0, 0, 0, 0, 72 },
{ 0x7A, kRoughFlat, 112, 192, 144, 224, 0 },   /* the grating in the path: it stood up in two boards */
{ 0x7A, kRoughFlat, 0, 192, 112, 208, 26 },   /* the rock below the gutter is level with it: there was a pit with a second gutter in it */
{ 0x7A, kRoughFlat, 0, 208, 96, 240, 26 },
{ 0x7A, kRoughFlat, 0, 240, 80, 352, 26 },
{ 0x7A, kRoughFlat, 80, 272, 160, 352, 26 },
{ 0x7A, kRoughFlat, 80, 240, 96, 272, 0 },   /* the end of the path: a flap of it lay on the rock */
{ 0x28, kRoughHall, 0, 0, 0, 0, 112 },
{ 0x28, kRoughFlat, 320, 1008, 880, 1088, 0 },   /* the pit of skulls */
{ 0x28, kRoughBlock, 528, 640, 544, 700, 44 },   /* two shrines, each a torch before a low block: as pillars their flames were lost */
{ 0x28, kRoughBlock, 672, 640, 688, 700, 44 },
{ 0x28, kRoughBlock, 512, 624, 560, 688, 32 },   /* the low blocks; after the torches, the first line wins */
{ 0x28, kRoughBlock, 656, 624, 704, 688, 32 },
{ 0x28, kRoughBlock, 528, 400, 576, 592, 112 },   /* the wall between lamp niche and grating: one walks behind it, so its front lay on the floor and left a black block */
{ 0x28, kRoughFlat, 1120, 1104, 1136, 1200, 0 },   /* the stairs: a lamp niche beside each row of columns stands up as a thin front; as a block it left its picture on the steps */
{ 0x28, kRoughFlat, 1232, 1104, 1248, 1200, 0 },
{ 0x28, kRoughCard, 1120, 1104, 1136, 1200, -1, 1 << 0 | 1 << 6 },
{ 0x28, kRoughCard, 1232, 1104, 1248, 1200, -1, 1 << 0 | 1 << 6 },
{ 0x28, kRoughCard, 1136, 1136, 1152, 1216, 1, 1 << 6 },   /* three columns one behind the other, 48 rows apart */
{ 0x28, kRoughCard, 1136, 1088, 1152, 1136, 32, 1 << 6 },
{ 0x28, kRoughCard, 1136, 1040, 1152, 1088, 32, 1 << 6 },
{ 0x28, kRoughCard, 1216, 1136, 1232, 1216, 1, 1 << 6 },
{ 0x28, kRoughCard, 1216, 1088, 1232, 1136, 32, 1 << 6 },
{ 0x28, kRoughCard, 1216, 1040, 1232, 1088, 32, 1 << 6 },
{ 0x28, kRoughFlat, 1184, 1184, 1216, 1216, 0 },   /* floor painted on the upper layer: it hung over the steps */
{ 0x28, kRoughGap, 960, 640, 1088, 656, -112 },   /* the top of the wall south of the eastern hall: its first row was floor, with bright squares in it */
{ 0x28, kRoughGap, 1088, 640, 1216, 656, -80 },
{ 0x28, kRoughGap, 1264, 640, 1280, 656, -80 },
{ 0x28, kRoughCard, 976, 608, 992, 640, 64, 1 << 6 },   /* heads of the columns behind that wall: half of each lay on the floor */
{ 0x28, kRoughCard, 1040, 608, 1056, 640, 64, 1 << 6 },
{ 0x28, kRoughCard, 1120, 608, 1136, 640, 64, 1 << 6 },
{ 0x28, kRoughCard, 1184, 608, 1200, 640, 64, 1 << 6 },
{ 0x28, kRoughCard, 1280, 608, 1296, 640, 64, 1 << 6 },
{ 0x29, kRoughHall, 240, 0, 432, 144, 104 },   /* the gate in the north, between straight walls; the galleries beside it stay as they are, or spikes rise */
{ 0x29, kRoughBlock, 176, 336, 224, 424, 56 },   /* two shrines with a torch */
{ 0x29, kRoughBlock, 448, 336, 496, 424, 56 },
{ 0x29, kRoughCard, 112, 224, 144, 343, 1, 1 << 1 | 1 << 7 },   /* the two great columns at the parapet, each in one piece: head, shaft and foot were torn apart over the chasm */
{ 0x29, kRoughCard, 528, 224, 560, 343, 1, 1 << 1 | 1 << 7 },
{ 0x29, kRoughCard, 112, 0, 128, 103, 1, 1 << 1 | 1 << 7 },   /* and the two half ones in the corners of the galleries */
{ 0x29, kRoughCard, 544, 0, 560, 103, 1, 1 << 1 | 1 << 7 },
{ 0x29, kRoughFlat, 240, 272, 272, 288, 34 },   /* the parapet goes on behind the two plates, */
{ 0x29, kRoughFlat, 400, 272, 432, 288, 34 },
{ 0x29, kRoughCard, 240, 288, 272, 312, 0, 1 << 7 },   /* and they stand before it */
{ 0x29, kRoughCard, 400, 288, 432, 312, 0, 1 << 7 },
{ 0x29, kRoughGap, 288, 160, 320, 276, 250 },   /* the landing's front falls from its edge: it rose in ragged steps first */
{ 0x29, kRoughGap, 352, 160, 384, 276, 250 },
{ 0x29, kRoughPost, 144, 224, 176, 256, 160 },   /* cracks in the chasm's wall lie in it: they hung before it as black scraps */
{ 0x29, kRoughPost, 256, 144, 288, 176, 138 },
{ 0x29, kRoughPost, 384, 144, 416, 176, 138 },
{ 0x29, kRoughPost, 112, 208, 192, 224, 154 },   /* the broken edge of the ledge down there */
{ 0x29, kRoughPost, 128, 144, 144, 208, 154 },   /* and the two columns that stand on it */
{ 0x29, kRoughPost, 160, 144, 176, 208, 154 },
{ 0x2D, kRoughBlock, 912, 976, 960, 1072, 68 },   /* the block with a statue before it */
{ 0x2D, kRoughBlock, 384, 1200, 512, 1328, 104 },   /* two niches with torches and skulls, each one upright front: they lay deeper than the beam over them, so the hall's wall stood before them */
{ 0x2D, kRoughBlock, 640, 1200, 768, 1328, 104 },
{ 0x2D, kRoughCard, 352, 1360, 384, 1392, 28, 1 << 3 | 1 << 7 },   /* heads of columns at the southern rim: the floor goes on behind them, it had black squares */
{ 0x2D, kRoughCard, 512, 1360, 544, 1392, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 608, 1360, 640, 1392, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 768, 1360, 832, 1392, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 992, 1360, 1024, 1392, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 352, 1152, 384, 1184, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 512, 1152, 544, 1184, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 608, 1152, 640, 1184, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 768, 1152, 800, 1184, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 96, 1392, 128, 1424, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 176, 1392, 208, 1424, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughCard, 256, 1392, 288, 1424, 28, 1 << 3 | 1 << 7 },
{ 0x2D, kRoughFlat, 336, 1392, 1040, 1536, 34 },   /* the black south of the hall is level with its floor: striped patches hung under the heads */
{ 0x2D, kRoughFlat, 80, 1424, 304, 1536, 114 },
{ 0x2D, kRoughFlat, 1312, 1392, 1520, 1536, 0 },
{ 0x2D, kRoughFlat, 1520, 1392, 1600, 1536, 34 },
{ 0x2D, kRoughBlock, 384, 736, 512, 864, 104 },   /* the same niches further north */
{ 0x2D, kRoughBlock, 640, 736, 768, 864, 104 },
{ 0x2E, kRoughFlat, 0, 160, 288, 240, 0 },   /* the rim in the south lies level: it was a stair with floor behind it */
{ 0x2E, kRoughFlat, 64, 96, 128, 144, 0 },   /* the bed of embers lies on the floor: it leaned like a wall and lit one wedge with a hard edge */
{ 0x2F, kRoughBlock, 288, 432, 352, 448, 4 },   /* the planks across the holes: level ground broke where the hole begins */
{ 0x2F, kRoughBlock, 176, 560, 272, 576, 4 },
{ 0x2F, kRoughCard, 128, 316, 196, 368, 9, 1 << 5 | 1 << 6 },   /* two carts */
{ 0x2F, kRoughCard, 428, 548, 500, 608, 9, 1 << 5 | 1 << 6 },
{ 0x2F, kRoughBlock, 720, 584, 736, 608, 16 },   /* a statue on its plinth */
{ 0x2F, kRoughCard, 720, 544, 736, 592, 16, 0xFF },
{ 0x2F, kRoughCard, 176, 284, 184, 320, 0 },   /* the posts of the awnings */
{ 0x2F, kRoughCard, 232, 284, 240, 320, 0 },
{ 0x2F, kRoughCard, 272, 236, 280, 272, 0 },
{ 0x2F, kRoughCard, 360, 236, 368, 272, 0 },
{ 0x2F, kRoughCard, 400, 252, 408, 288, 0 },
{ 0x2F, kRoughCard, 472, 252, 480, 288, 0 },
{ 0x2F, kRoughCard, 480, 288, 488, 318, 0 },
{ 0x2F, kRoughCard, 536, 288, 544, 318, 0 },
{ 0x2F, kRoughFlat, 560, 64, 608, 128, 0 },   /* the path west of the river, north of the bridge: slabs of rock stood on it */
{ 0x2F, kRoughFlat, 576, 0, 640, 64, 0 },
{ 0x2F, kRoughTree, 704, 432, 816, 512, 0, 1 << 3 },   /* the wood in the east, one line for each crown, down to where it ends: rows of 64 cut them straight across */
{ 0x2F, kRoughTree, 816, 432, 880, 512, 0, 1 << 3 },
{ 0x2F, kRoughTree, 816, 512, 896, 608, 0, 1 << 3 },
{ 0x2F, kRoughTree, 880, 368, 1040, 480, 0, 1 << 3 },
{ 0x2F, kRoughTree, 880, 480, 976, 592, 0, 1 << 3 },
{ 0x2F, kRoughTree, 928, 592, 976, 656, 0, 1 << 3 },
{ 0x2F, kRoughTree, 912, 656, 1040, 752, 0, 1 << 3 },
{ 0x2F, kRoughTree, 832, 752, 1040, 816, 0, 1 << 3 },
{ 0x2F, kRoughTree, 704, 816, 1040, 912, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 224, 112, 304, 0, 1 << 3 },   /* the wood in the west and the south the same way */
{ 0x2F, kRoughTree, 0, 304, 128, 400, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 400, 128, 496, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 496, 176, 624, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 624, 160, 720, 0, 1 << 3 },
{ 0x2F, kRoughTree, 128, 688, 320, 816, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 720, 128, 816, 0, 1 << 3 },
{ 0x2F, kRoughTree, 320, 736, 592, 816, 0, 1 << 3 },
{ 0x2F, kRoughTree, 0, 816, 608, 912, 0, 1 << 3 },
{ 0x2F, kRoughSparks, 296, 336, 360, 352, 0 },   /* stones round the hearth lie on the sand: they hung in the air as splinters */
{ 0x2F, kRoughSparks, 296, 288, 304, 336, 0 },
{ 0x30, kRoughFlat, 0, 228, 224, 336, 0 },   /* first cave: what lies south of a rim is level with the floor, */
{ 0x30, kRoughFlat, 160, 208, 192, 228, 0 },
{ 0x30, kRoughFlat, 192, 300, 368, 336, 0 },
{ 0x30, kRoughFlat, 512, 228, 816, 288, 0 },   /* second cave, */
{ 0x30, kRoughFlat, 672, 184, 816, 228, 0 },
{ 0x30, kRoughFlat, 0, 676, 304, 736, 0 },   /* third cave */
{ 0x30, kRoughFlat, 160, 628, 304, 676, 0 },
{ 0x30, kRoughFlat, 16, 144, 80, 176, 0 },   /* hides on the floor */
{ 0x30, kRoughFlat, 128, 160, 192, 192, 0 },
{ 0x30, kRoughFlat, 592, 108, 656, 144, 0 },
{ 0x30, kRoughFlat, 64, 624, 128, 656, 0 },
{ 0x30, kRoughBlock, 176, 112, 240, 160, 16 },   /* table and bench */
{ 0x30, kRoughBlock, 64, 160, 128, 192, 16 },
{ 0x30, kRoughCard, 224, 224, 304, 272, 0 },   /* the hammock between its posts */
{ 0x30, kRoughCard, 64, 560, 160, 620, 4, 1 << 3 },   /* a pile of crates, painted on both layers */
{ 0x30, kRoughCard, 176, 528, 240, 592, 0, 1 << 3 },   /* a pile of barrels */
{ 0x30, kRoughCard, 144, 128, 176, 160, 0, 0xFD },   /* green cauldrons; palette 1 is the rock behind them */
{ 0x30, kRoughCard, 720, 112, 752, 144, 0, 0xFD },
{ 0x30, kRoughCard, 736, 144, 768, 176, 0, 0xFD },
{ 0x30, kRoughBlock, 944, 496, 1008, 544, 16 },   /* the tavern: two tables, */
{ 0x30, kRoughBlock, 944, 560, 1008, 608, 16 },
{ 0x30, kRoughBlock, 720, 496, 848, 544, 16 },   /* the counter, its arm to the wall, */
{ 0x30, kRoughFlat, 816, 432, 848, 496, 16 },
{ 0x30, kRoughBlock, 912, 448, 976, 480, 16 },   /* and a sideboard */
{ 0x30, kRoughShade, 0, 0, 0, 0, 0x1F, 0 },   /* the flat grey on the walls and floors of the caves is a shade the game mixes in: it stood there as grey plates and black holes */
{ 0x30, kRoughFlat, 16, 112, 48, 144, 0, 1 << 1 },   /* where that shade reaches over the floor it lies on it: hanging higher it left a black hole below */
{ 0x30, kRoughFlat, 112, 96, 144, 128, 0, 1 << 1 },
{ 0x30, kRoughFlat, 240, 128, 272, 176, 0, 1 << 1 },
{ 0x30, kRoughFlat, 320, 256, 336, 288, 0, 1 << 1 },
{ 0x30, kRoughFlat, 624, 96, 720, 112, 0, 1 << 1 },
{ 0x30, kRoughFlat, 64, 544, 80, 560, 0, 1 << 1 },
{ 0x30, kRoughFlat, 112, 544, 144, 560, 0, 1 << 1 },
{ 0x30, kRoughFlat, 16, 560, 48, 640, 0, 1 << 1 },
{ 0x30, kRoughSide, 144, 16, 160, 96, 0 },   /* bare rock without that shade for the sides of each cave, it was painted on them as flat grey plates; */
{ 0x30, kRoughSide, 656, 16, 672, 96, 0 },
{ 0x30, kRoughSide, 144, 464, 160, 544, 0 },
{ 0x30, kRoughSide, 536, 472, 616, 500, 0 },   /* logs for the two cabins */
{ 0x30, kRoughSide, 864, 428, 960, 448, 0 },
{ 0x35, kRoughTall, 0, 0, 0, 0, 48 },   /* the walls end evenly; higher up their paint fades and the tops were teeth */
{ 0x35, kRoughSparks, 528, 192, 544, 208, 0 },   /* the rim before the dark: a corner of it stood up as a horn before the ember bowl */
{ 0x35, kRoughFace, 528, 208, 544, 264, 0 },   /* and the wall south of it is one front */
{ 0x35, kRoughFace, 480, 224, 528, 288, 0 },
{ 0x35, kRoughFace, 64, 112, 80, 160, 0 },   /* the same for the other walls whose two halves stood apart: thin black slits */
{ 0x35, kRoughFace, 576, 88, 592, 136, 0 },
{ 0x35, kRoughFace, 784, 88, 800, 136, 0 },
{ 0x35, kRoughFace, 816, 72, 832, 120, 0 },
{ 0x35, kRoughFace, 928, 72, 944, 120, 0 },
{ 0x35, kRoughFace, 944, 104, 960, 152, 0 },
{ 0x35, kRoughFace, 960, 136, 976, 184, 0 },
{ 0x35, kRoughFace, 1280, 72, 1296, 120, 0 },
{ 0x35, kRoughFace, 1296, 88, 1312, 136, 0 },
{ 0x35, kRoughFace, 1600, 80, 1616, 128, 0 },
{ 0x35, kRoughFace, 1632, 72, 1648, 120, 0 },
{ 0x35, kRoughFace, 1648, 88, 1664, 136, 0 },
{ 0x36, kRoughFlat, 240, 256, 288, 320, 0 },   /* the paved ground: a narrow board stood on it */
{ 0x36, kRoughFlat, 48, 316, 160, 400, 0 },   /* the leaves in the south */
{ 0x36, kRoughFlat, 208, 316, 400, 400, 0 },
{ 0x36, kRoughSparks, 48, 316, 160, 400, 0 },   /* the same leaves once more: tiles known from other rooms beat the lines above, and the bright leaves were drawn out into striped fans */
{ 0x36, kRoughSparks, 208, 316, 400, 400, 0 },
{ 0x36, kRoughSparks, 48, 272, 96, 316, 0 },
{ 0x36, kRoughSparks, 320, 252, 400, 316, 0 },
{ 0x36, kRoughSparks, 0, 144, 48, 400, 0 },   /* and the leaves in the west: torn shreds with a straight cut */
{ 0x13, kRoughCliff, 0, 0, 0, 0, 48 },   /* a terrace above the path, told by colours because the black trees need a line with theirs */
{ 0x13, kRoughLow, 0, 0, 368, 384, 0, 1 << 1 },   /* the path and its grass */
{ 0x13, kRoughRock, 224, 32, 352, 176, 0, 1 << 1 | 1 << 2 | 1 << 3 },   /* the terrace and the rock behind it, */
{ 0x13, kRoughRock, 176, 96, 224, 144, 0, 1 << 1 | 1 << 2 },   /* its western rim */
{ 0x13, kRoughRock, 192, 144, 224, 240, 0, 1 << 1 | 1 << 2 | 1 << 6 },   /* and the steps */
{ 0x13, kRoughRamp, 192, 144, 224, 240, 48 },
{ 0x13, kRoughRock, 112, 0, 208, 32, 0, 1 << 1 },   /* behind the bridge */
{ 0x13, kRoughThing, 112, 32, 208, 96, 88, 1 << 4 },   /* the bridge is one front */
{ 0x13, kRoughRock, 0, 112, 112, 224, 0, 1 << 5 },   /* the leaves on the way out to the west lie flat, he walks over them. (With kRoughLow they count as the mouth of a tunnel) */
{ 0x13, kRoughLevel, 0, 112, 112, 224, 0 },
{ 0x13, kRoughRock, 0, 224, 224, 384, 0, 1 << 5 },   /* the black leaves in the south lie flat as those in the west do: standing rows ended in straight cuts and hid the Boy */
{ 0x13, kRoughRock, 224, 240, 368, 384, 0, 1 << 5 },
{ 0x13, kRoughLevel, 0, 240, 368, 384, 0 },
{ 0x13, kRoughLevel, 0, 224, 192, 240, 0 },
{ 0x0E, kRoughFlat, 0, 352, 512, 512, 0 },   /* the south has no wall one sees: the floor ends in the dark, level */
{ 0x0E, kRoughFlat, 64, 320, 128, 352, 0 },   /* heaps of rubble in the corners */
{ 0x0E, kRoughFlat, 432, 320, 480, 352, 0 },
{ 0x0E, kRoughFlat, 0, 288, 64, 352, 0 },   /* and the dark beside the western way out */
{ 0x0E, kRoughCard, 160, 352, 176, 384, 0, 1 << 3 },   /* the candlesticks there stand */
{ 0x0E, kRoughCard, 192, 352, 208, 384, 0, 1 << 3 },
{ 0x0E, kRoughCard, 336, 352, 352, 384, 0, 1 << 3 },
{ 0x0E, kRoughCard, 368, 352, 384, 384, 0, 1 << 3 },
{ 0x0E, kRoughBlock, 64, 288, 80, 320, 0 },   /* the two torches on the side walls: the flame burned on the floor, its bowl hung outside the room */
{ 0x0E, kRoughBlock, 464, 288, 480, 320, 0 },
{ 0x0E, kRoughCard, 64, 288, 80, 304, 16, 1 << 3 },
{ 0x0E, kRoughCard, 464, 288, 480, 304, 16, 1 << 3 },
{ 0x0E, kRoughCard, 64, 304, 80, 316, 4, 1 << 5 },
{ 0x0E, kRoughCard, 464, 304, 480, 316, 4, 1 << 5 },
{ 0x0E, kRoughCard, 144, 256, 160, 304, 0, 1 << 3 },   /* the two tall candlesticks beside the carpet */
{ 0x0E, kRoughCard, 432, 320, 448, 352, 16, 1 << 3 },
{ 0x0E, kRoughSide, 128, 64, 148, 112 },   /* plain grey stone for the side walls: the ragged edge of the black outside was painted on them as a row of teeth */
{ 0x00, kRoughFlat, 0, 0, 304, 304, -2 },   /* the black outside counts as floor: a little lower, or it flickers through the floor that goes on under the walls */
{ 0x00, kRoughFlat, 528, 0, 592, 304, -2 },
{ 0x00, kRoughFlat, 432, 224, 528, 304, -2 },
{ 0x00, kRoughFlat, 0, 304, 144, 848, -2 },
{ 0x00, kRoughFlat, 144, 752, 304, 848, -2 },
{ 0x00, kRoughFlat, 432, 752, 592, 848, -2 },
{ 0x00, kRoughFlat, 480, 848, 592, 1088, -2 },
{ 0x0D, kRoughHall, 0, 0, 0, 0, 96 },   /* a hall and its stair tower of stone */
{ 0x10, kRoughTree, 0, 0, 48, 240, 0, 1 << 1 },   /* the curtains hang straight, one piece each */
{ 0x10, kRoughTree, 336, 0, 384, 240, 0, 1 << 1 },
{ 0x10, kRoughCard, 96, 208, 112, 256, 0, 1 << 2 },   /* the candlesticks in the south, each one piece */
{ 0x10, kRoughCard, 80, 224, 96, 256, 0, 1 << 2 },
{ 0x10, kRoughCard, 112, 224, 128, 256, 0, 1 << 2 },
{ 0x10, kRoughCard, 240, 208, 256, 256, 0, 1 << 2 },
{ 0x10, kRoughCard, 224, 224, 240, 256, 0, 1 << 2 },
{ 0x10, kRoughCard, 256, 224, 272, 256, 0, 1 << 2 },
{ 0x10, kRoughCard, 48, 208, 80, 256, 0, 1 << 3 },   /* and the hooded men between them who had no line yet */
{ 0x10, kRoughCard, 128, 208, 160, 256, 0, 1 << 3 },
{ 0x10, kRoughCard, 320, 208, 352, 256, 0, 1 << 3 },
{ 0x05, kRoughFlat, 288, 0, 448, 160, 80 },   /* the way in lies on top of the cliff, */
{ 0x05, kRoughFlat, 240, 0, 288, 160, 80 },
{ 0x05, kRoughFace, 240, 160, 448, 224 },   /* and the cliff is one front */
{ 0x05, kRoughFlat, 272, 224, 304, 288, 0 },   /* the gap in the low wall and the pebbles before it */
{ 0x07, kRoughFlat, 448, 512, 480, 544, 0 },   /* stones of the bank beside the bridge */
{ 0x07, kRoughFlat, 352, 224, 384, 240, 0 },   /* the thin edge of the great rock over the sand */
{ 0x07, kRoughFlat, 352, 240, 368, 272, 0 },
{ 0x07, kRoughFlat, 336, 272, 352, 304, 0 },
{ 0x07, kRoughFlat, 480, 176, 496, 192, 48 },   /* black ground under the rock's rim: no hole */
{ 0x07, kRoughTube, 80, 32, 96, 112, 0, 1 << 7 },   /* the western post is a pipe, and the bent end of the rope hangs beside it as high as the rest: its top was missing */
{ 0x07, kRoughTube, 96, 32, 112, 48, 64, 1 << 7 },
{ 0x07, kRoughTube, 432, 32, 448, 112, 0, 1 << 7 },   /* and the eastern one the same way */
{ 0x07, kRoughTube, 416, 32, 432, 48, 64, 1 << 7 },
{ 0x05, kRoughFace, 208, 224, 272, 272, 0 },   /* the low rocks, each one front */
{ 0x05, kRoughFace, 304, 224, 432, 272, 0 },
{ 0x05, kRoughFace, 464, 448, 576, 496, 0 },
{ 0x05, kRoughTree, 80, 208, 176, 312, 0, 1 << 4 },   /* the trees in the north-west over the undergrowth, */
{ 0x05, kRoughTree, 0, 176, 80, 312, 0, 1 << 4 },
{ 0x05, kRoughTube, 0, 144, 80, 208, 18, 1 << 4 },   /* the crown before the cliff: as a pipe it leaves the cliff behind it whole, a tree made it flat */
{ 0x05, kRoughFlat, 0, 0, 240, 160, 80 },   /* the ledge west of the way in lies on top of the cliff like that, */
{ 0x05, kRoughFace, 0, 160, 240, 224 },   /* and the cliff goes on below it */
/* ---- f ---- */
{ 0x60, kRoughFlat, 32, 240, 288, 272, 0 },   /* what lies south of the cellar's floor is level with it: the rim stood as a row of blocks */
{ 0x64, kRoughFlat, 0, 224, 336, 288, 0 },   /* the rim in the south: it stood as a stair with black holes and floor behind it */
{ 0x60, kRoughFlat, 0, 0, 16, 272, 0 },   /* the black outside in the west lies low all along: half of it stood as a second wall with planks before it */
{ 0x5E, kRoughFlat, 32, 784, 320, 832, 24 },   /* south of the lower hall the ground is level with it: the rim stood as a stair with the floor once more behind it */
{ 0x5E, kRoughFlat, 128, 560, 176, 624, 36 },   /* the stairwell: its black was taken for rock and rose up to the ceiling */
{ 0x5E, kRoughFlat, 128, 576, 136, 624, 46 },   /* its western rail, */
{ 0x5E, kRoughGap, 136, 576, 176, 624, 48 },   /* the hole, */
{ 0x5E, kRoughBlock, 128, 560, 224, 576, 10 },   /* its northern rail and its southern one */
{ 0x5E, kRoughBlock, 128, 624, 224, 640, 10 },
{ 0x5E, kRoughFlat, 16, 464, 48, 528, 60 },   /* the black south of the two side doors is level with their landings: a strip of planks hung in the air there */
{ 0x5E, kRoughFlat, 304, 464, 336, 528, 60 },
{ 0x5E, kRoughFlat, 144, 224, 160, 320, 46 },   /* the banisters of the great stairs go down with them: they leaned against the ceiling, with a black gap before the steps */
{ 0x5E, kRoughFlat, 192, 224, 208, 320, 46 },
{ 0x5E, kRoughGap, 32, 4, 64, 372, -120 },   /* the black on both sides is one height with the top of the walls: it had four, and at every step a board of masonry hung in the dark. */
{ 0x5E, kRoughGap, 288, 4, 312, 372, -120 },
{ 0x5E, kRoughGap, 312, 4, 320, 372, -96 },
{ 0x5E, kRoughBlock, 0, 0, 32, 432, 60 },   /* where BG1 paints it, black blocks */
{ 0x5E, kRoughBlock, 0, 432, 16, 528, 0 },
{ 0x5E, kRoughBlock, 0, 528, 32, 828, 0 },
{ 0x5E, kRoughBlock, 320, 0, 352, 432, 60 },
{ 0x5E, kRoughBlock, 336, 432, 352, 528, 36 },
{ 0x5E, kRoughBlock, 320, 528, 352, 828, 36 },
{ 0x63, kRoughFlat, 544, 112, 672, 272, 0 },   /* the sleeping room: one level floor between straight walls; the furniture had bent them */
{ 0x63, kRoughFlat, 544, 272, 592, 320, 0 },   /* the rim in the south is level with it */
{ 0x63, kRoughFlat, 624, 272, 672, 320, 0 },
{ 0x63, kRoughCard, 560, 96, 576, 128, 0 },   /* a chair */
{ 0x63, kRoughCard, 544, 112, 560, 128, 0 },   /* a tub */
{ 0x63, kRoughCard, 592, 96, 624, 128, 0 },   /* a red cloth over a trestle */
{ 0x63, kRoughCard, 624, 96, 672, 128, 0 },   /* two beds */
{ 0x63, kRoughCard, 544, 128, 592, 160, 0 },
{ 0x63, kRoughCard, 640, 128, 672, 160, 0 },   /* barrels */
{ 0x63, kRoughCard, 544, 160, 560, 192, 0 },
{ 0x63, kRoughCard, 656, 160, 672, 192, 0 },
{ 0x63, kRoughCard, 640, 176, 656, 192, 0 },   /* a chair at the table */
{ 0x63, kRoughCard, 656, 192, 672, 208, 10 },   /* a tub on the table */
{ 0x63, kRoughBlock, 624, 192, 672, 232, 10 },   /* the table */
{ 0x63, kRoughBlock, 544, 192, 576, 272, 16 },   /* a row of crates */
{ 0x63, kRoughSide, 592, 64, 624, 96 },   /* the side walls look like the wall between the windows */
{ 0x5B, kRoughFlat, 832, 320, 900, 496, 0 },   /* rock at the eastern border, as even as the path: a slab of it stood up */
{ 0x5D, kRoughGap, 16, 512, 96, 528, -96 },   /* the battlements of the southern wall: a gap upwards, as high as the wall. One can walk up to them, so pieces of them lay on the ground */
{ 0x5D, kRoughGap, 224, 512, 304, 528, -96 },
{ 0x5D, kRoughFlat, 16, 496, 32, 512, 0 },   /* dry bushes in its corners: they stood as boxes as high as the wall */
{ 0x5D, kRoughFlat, 288, 496, 304, 512, 0 },
{ 0x5D, kRoughSide, 24, 532, 76, 572, 0 },   /* the long sides are of the same dark masonry as the front in the south: they looked like planks of wood */
{ 0x66, kRoughPost, 48, 416, 64, 432, 468 },   /* bright tips at the edge of the dark leaves: they hang as high as these (44), or long blades ran from one to the other */
{ 0x66, kRoughPost, 64, 432, 80, 448, 484 },
{ 0x66, kRoughPost, 80, 448, 112, 464, 500 },
{ 0x66, kRoughPost, 112, 464, 128, 480, 516 },
{ 0x66, kRoughPost, 224, 528, 240, 544, 580 },
{ 0x66, kRoughPost, 240, 544, 256, 560, 596 },
{ 0x66, kRoughPost, 256, 560, 272, 576, 600 },
{ 0x66, kRoughPost, 272, 576, 304, 592, 604 },
{ 0x06, kRoughTree, 0, 192, 176, 1312, 64, 1 << 7 },   /* the woods round the water: rows that leave no gap */
{ 0x06, kRoughTree, 1104, 192, 1280, 864, 64, 1 << 7 },
{ 0x06, kRoughTree, 1152, 960, 1280, 1312, 64, 1 << 7 },
{ 0x06, kRoughTree, 176, 1184, 1152, 1312, 64, 1 << 7 },
{ 0x17, kRoughBlock, 448, 384, 464, 408, 0 },   /* the two upper side exits: the rock on the last column of the path was one upright piece with the opening, and it hid the Boy: it lies flat. (The same line at 528 for the lower ones drew a streaked scrap into the dark) */
{ 0x17, kRoughBlock, 0, 384, 16, 408, 0 },
{ 0x0B, kRoughCard, 0, 512, 1376, 528, 144, 1 << 4 },   /* the fence on the long wall and the coping below it stand up straight: lying behind one another they were bent spikes. */
{ 0x0B, kRoughCard, 0, 528, 48, 544, 128, 1 << 4 },   /* behind a cutout the paving beside it goes on: it was black there or other masonry. So the gaps between them stand where plain paving is painted */
{ 0x0B, kRoughCard, 64, 528, 304, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 320, 528, 384, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 400, 528, 544, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 560, 528, 816, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 832, 528, 896, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 912, 528, 976, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 992, 528, 1040, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 1056, 528, 1280, 544, 128, 1 << 4 },
{ 0x0B, kRoughCard, 1296, 528, 1376, 544, 128, 1 << 4 },
{ 0x01, kRoughFlat, 160, 128, 272, 160, 30 },   /* the planks round the hut lie as high as its balcony: they were cut out in steps. Each piece is a flat block, */
{ 0x01, kRoughFlat, 184, 164, 188, 168, 30 },   /* its height is asked for here, south of the first */
{ 0x01, kRoughBlock, 176, 144, 256, 160, 0 },
{ 0x01, kRoughBlock, 160, 128, 176, 144, 0 },
{ 0x01, kRoughBlock, 256, 128, 272, 144, 0 },
{ 0x1A, kRoughFlat, 288, 64, 304, 96, 430 },   /* torches on the great wall at the back: it had a black hole behind each, as deep as the floor, */
{ 0x1A, kRoughFlat, 128, 240, 144, 272, 339 },
{ 0x1A, kRoughFlat, 704, 496, 720, 528, 211 },
{ 0x1A, kRoughFlat, 272, 592, 288, 624, 163 },
{ 0x1A, kRoughFlat, 1008, 736, 1024, 768, 91 },
{ 0x1A, kRoughCard, 288, 64, 304, 96, -1, 1 << 5 },   /* and the torch flew far above it */
{ 0x1A, kRoughCard, 128, 240, 144, 272, -1, 1 << 5 },
{ 0x1A, kRoughCard, 704, 496, 720, 528, -1, 1 << 5 },
{ 0x1A, kRoughCard, 272, 592, 288, 624, -1, 1 << 5 },
{ 0x1A, kRoughCard, 1008, 736, 1024, 768, -1, 1 << 5 },
{ 0x1E, kRoughCard, 80, 288, 96, 304, 0, 1 << 2 },   /* the flames in the southern niches of both rooms: they lay flat on the floor */
{ 0x1E, kRoughCard, 224, 288, 240, 304, 0, 1 << 2 },
{ 0x1E, kRoughCard, 496, 176, 512, 192, 0, 1 << 2 },
{ 0x1E, kRoughCard, 544, 176, 560, 192, 0, 1 << 2 },
{ 0x1E, kRoughCard, 592, 176, 608, 192, 0, 1 << 2 },
{ 0x09, kRoughCard, 96, 352, 144, 368, 0, 1 << 2 },   /* the rails of the two canal bridges, two each: their posts were bent like knees */
{ 0x09, kRoughCard, 96, 368, 144, 400, 0, 1 << 2 },
{ 0x09, kRoughCard, 368, 352, 416, 368, 0, 1 << 2 },
{ 0x09, kRoughCard, 368, 368, 416, 400, 0, 1 << 2 },
{ 0x32, kRoughCard, 256, 32, 320, 64, 64, 1 << 7 },   /* the two crates on top of the fence: they lay back as slanting streaks */
{ 0x32, kRoughHeaven, 64, 32, 224, 80, 1 },   /* the cinema sign keeps its painted light: the lamps beside it bleached it to white */
{ 0x23, kRoughHeaven, 480, 0, 496, 672, 0 },   /* the black outside in the east: lamps lit it, so it was a brown band */
{ 0x4E, kRoughBlock, 124, 524, 128, 528, 0 },   /* two broken carts, each one piece: they lay in three slices. The dots of ground leave the wall behind them as it is */
{ 0x4E, kRoughBlock, 52, 1020, 56, 1024, 0 },
{ 0x4E, kRoughCard, 124, 464, 188, 528, 0, 1 << 1 },
{ 0x4E, kRoughCard, 52, 972, 116, 1024, 0, 1 << 1 },
{ 0x48, kRoughBlock, 224, 384, 288, 416, 0 },   /* the plates under the legs of the robots, each one flat piece: half of each stood up with the next leg. There are 26, the program takes 24: those at 0 and 1760,384 are left out */
{ 0x48, kRoughBlock, 512, 384, 576, 416, 0 },
{ 0x48, kRoughBlock, 736, 384, 800, 416, 0 },
{ 0x48, kRoughBlock, 1024, 384, 1088, 416, 0 },
{ 0x48, kRoughBlock, 1248, 384, 1312, 416, 0 },
{ 0x48, kRoughBlock, 1536, 384, 1600, 416, 0 },
{ 0x48, kRoughBlock, 0, 736, 64, 768, 0 },
{ 0x48, kRoughBlock, 224, 736, 288, 768, 0 },
{ 0x48, kRoughBlock, 512, 736, 576, 768, 0 },
{ 0x48, kRoughBlock, 736, 736, 800, 768, 0 },
{ 0x48, kRoughBlock, 1024, 736, 1088, 768, 0 },
{ 0x48, kRoughBlock, 1248, 736, 1312, 768, 0 },
{ 0x48, kRoughBlock, 1536, 736, 1600, 768, 0 },
{ 0x48, kRoughBlock, 1760, 736, 1824, 768, 0 },
{ 0x48, kRoughBlock, 768, 912, 832, 944, 0 },
{ 0x48, kRoughBlock, 992, 912, 1056, 944, 0 },
{ 0x48, kRoughBlock, 0, 1088, 64, 1120, 0 },
{ 0x48, kRoughBlock, 224, 1088, 288, 1120, 0 },
{ 0x48, kRoughBlock, 512, 1088, 576, 1120, 0 },
{ 0x48, kRoughBlock, 736, 1088, 800, 1120, 0 },
{ 0x48, kRoughBlock, 1024, 1088, 1088, 1120, 0 },
{ 0x48, kRoughBlock, 1248, 1088, 1312, 1120, 0 },
{ 0x48, kRoughBlock, 1536, 1088, 1600, 1120, 0 },
{ 0x48, kRoughBlock, 1760, 1088, 1824, 1120, 0 },
{ 0x7C, kRoughFlat, 1552, 592, 1584, 912, 24 },   /* the town wall in the east: its painted inner side lies before it, level with the street, */
{ 0x7C, kRoughFlat, 1552, 256, 1584, 496, 90 },
{ 0x7C, kRoughFlat, 1584, 176, 1616, 960, 156 },   /* its top is one level strip, */
{ 0x7C, kRoughPost, 1520, 688, 1584, 800, 800 },   /* and its slanting buttresses stand upright on their southern edge: they were torn into fans */
{ 0x7C, kRoughPost, 1520, 800, 1584, 912, 908 },
{ 0x7C, kRoughPost, 1536, 496, 1584, 608, 608 },
{ 0x7C, kRoughPost, 1520, 384, 1584, 496, 492 },
{ 0x7C, kRoughPost, 1520, 272, 1584, 384, 384 },
{ 0x7C, kRoughFlat, 0, 448, 128, 960, 24 },   /* the walls below the street in the west lie level with it, */
{ 0x7C, kRoughFlat, 64, 336, 128, 448, 24 },
{ 0x7C, kRoughFlat, 128, 352, 176, 512, 90 },   /* with the upper street, */
{ 0x7C, kRoughPost, 64, 592, 128, 688, 688 },   /* and their buttresses stand */
{ 0x7C, kRoughPost, 64, 688, 128, 800, 800 },
{ 0x7C, kRoughPost, 64, 800, 128, 896, 896 },
{ 0x7C, kRoughPost, 0, 576, 64, 688, 688 },
{ 0x7C, kRoughPost, 0, 688, 64, 784, 784 },
{ 0x7C, kRoughPost, 0, 784, 64, 896, 896 },
{ 0x7C, kRoughPost, 0, 432, 64, 544, 544 },
{ 0x7C, kRoughPost, 64, 336, 128, 448, 448 },
{ 0x7C, kRoughPost, 64, 480, 128, 592, 592 },
{ 0x7C, kRoughPost, 128, 240, 192, 352, 352 },
{ 0x7C, kRoughPost, 128, 384, 192, 496, 496 },
{ 0x7C, kRoughPost, 128, 496, 192, 592, 592 },
{ 0x7C, kRoughPost, 192, 288, 256, 400, 400 },
{ 0x7C, kRoughGap, 220, 332, 240, 396, 66 },   /* the fronts of the two upper walls go on behind their buttresses: a loose pillar stood there */
{ 0x7C, kRoughGap, 172, 480, 192, 524, 0 },
{ 0x7C, kRoughGap, 128, 512, 172, 524, 0 },
{ 0x7C, kRoughGap, 128, 524, 192, 588, 66 },
{ 0x7C, kRoughGap, 128, 896, 224, 912, 0 },   /* the front below the lower street stands upright: it lay there in waves */
{ 0x7C, kRoughGap, 288, 896, 1536, 912, 0 },
{ 0x7C, kRoughGap, 128, 912, 224, 960, 48 },
{ 0x7C, kRoughGap, 288, 912, 1584, 960, 48 },
{ 0x7C, kRoughPost, 128, 880, 184, 912, 912 },   /* the first battlement of the lower street */
{ 0x7B, kRoughFlat, 1552, 0, 1584, 368, 66 },   /* the town wall in the east: its painted inner side lies before it, level with the street, */
{ 0x7B, kRoughFlat, 1552, 368, 1584, 688, 0 },
{ 0x7B, kRoughPost, 1520, 0, 1584, 64, 64 },   /* and its slanting buttresses stand upright on their southern edge */
{ 0x7B, kRoughPost, 1520, 144, 1584, 256, 256 },
{ 0x7B, kRoughPost, 1520, 368, 1584, 480, 480 },
{ 0x7B, kRoughPost, 1520, 256, 1584, 352, 364 },
{ 0x7B, kRoughPost, 1520, 368, 1536, 384, 364 },
{ 0x7B, kRoughPost, 1520, 544, 1584, 656, 656 },
{ 0x7B, kRoughFlat, 32, 0, 64, 384, 66 },   /* the same in the west, */
{ 0x7B, kRoughGap, 32, 384, 64, 448, 66 },   /* with the front of the upper street */
{ 0x7B, kRoughPost, 64, 0, 112, 48, 48 },
{ 0x7B, kRoughPost, 0, 0, 64, 32, 32 },
{ 0x7B, kRoughPost, 0, 32, 64, 144, 144 },
{ 0x7B, kRoughPost, 0, 144, 64, 240, 256 },
{ 0x7B, kRoughPost, 0, 240, 48, 256, 256 },
{ 0x7B, kRoughPost, 0, 256, 64, 352, 352 },
{ 0x7B, kRoughPost, 48, 240, 64, 256, 352 },
{ 0x7B, kRoughPost, 0, 352, 64, 448, 448 },
{ 0x7B, kRoughGap, 0, 688, 176, 720, 0 },   /* the front below the town's rim falls away: it bulged up before the gargoyles' feet */
{ 0x7B, kRoughGap, 272, 688, 1616, 720, 0 },
{ 0x7B, kRoughGap, 0, 720, 176, 768, 48 },
{ 0x7B, kRoughGap, 272, 720, 1616, 768, 48 },
{ 0x7B, kRoughPost, 128, 640, 192, 760, 724 },   /* the two stone gargoyles before it, each in one piece: the heads hung before the bodies */
{ 0x7B, kRoughPost, 256, 640, 320, 760, 724 },
{ 0x7B, kRoughPost, 96, 528, 160, 640, 640 },   /* the slanting parapet behind them */
{ 0x7B, kRoughGap, 64, 240, 96, 304, 0 },   /* a hole in the street under the barrels in the west */
