/* The character of rooms nobody described yet (docs/renderer/world.md §4), read off their maps by eye: what the general rule cannot
 * know. Written by hand. { room, kind, x0, y0, x1, y1, pixels }: a rectangle of room pixels, all zero for the whole room; a later line
 * beats an earlier one. */
{ 0x02, kRoughPicture, 0, 0, 0, 0, 0 },   /* the mansion's front: one drawing of several storeys */
{ 0x0E, kRoughTall, 0, 0, 0, 0, 160 },   /* the hall and its windows */
{ 0x6F, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x10, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall of windows */
{ 0x11, kRoughTall, 0, 0, 0, 0, 160 },   /* hall with the great fire */
{ 0x78, kRoughTall, 0, 0, 0, 0, 160 },
{ 0x16, kRoughDrop, 0, 0, 0, 0, 64 },   /* paths of bone over the dark */
{ 0x17, kRoughDrop, 0, 0, 0, 0, 64 },
{ 0x18, kRoughTall, 0, 0, 0, 0, 176 },   /* the wall that is an insect */
{ 0x19, kRoughTall, 0, 0, 0, 0, 24 },   /* hedges */
{ 0x1A, kRoughDrop, 0, 0, 0, 0, 120 },   /* stairs between pillars */
{ 0x21, kRoughTall, 0, 0, 0, 0, 144 },   /* the cliff beside the waterfall, */
{ 0x21, kRoughFace, 176, 0, 272, 144, 0 },   /* the waterfall */
{ 0x21, kRoughFace, 160, 96, 176, 144, 0 },
{ 0x27, kRoughDrop, 110, 220, 660, 700, 56 },   /* pits full of bones */
{ 0x2E, kRoughTall, 0, 0, 0, 0, 128 },   /* cave under a cliff */
{ 0x31, kRoughFace, 0, 0, 1568, 168, 0 },   /* a street of the first scene */
{ 0x32, kRoughFace, 0, 0, 688, 132, 0 },   /* the same street later */
{ 0x37, kRoughSky, 0, 0, 0, 0, 32 },   /* the wooden towers */
{ 0x39, kRoughFace, 0, 0, 704, 372, 0 },   /* the sky behind the wall */
{ 0x39, kRoughFace, 495, 0, 600, 500, 0 },   /* the tower */
{ 0x3D, kRoughDrop, 0, 0, 0, 0, 48 },   /* pipes over lava rock */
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
{ 0x66, kRoughLow, 290, 0, 768, 608, 6 },   /* swamp from here on */
{ 0x67, kRoughLow, 0, 180, 1376, 1168, 6 },   /* swamp */
{ 0x67, kRoughTall, 810, 60, 1180, 1040, 96 },   /* the tower in it */
{ 0x67, kRoughTall, 0, 0, 440, 620, 64 },   /* cliffs */
{ 0x68, kRoughTall, 0, 0, 0, 0, 128 },   /* ship before a cliff */
{ 0x6A, kRoughPicture, 0, 0, 0, 0, 0 },   /* a waterfall one falls down */
{ 0x6D, kRoughTall, 0, 0, 0, 0, 176 },   /* the waterfall behind the grating */
{ 0x75, kRoughDrop, 130, 147, 355, 450, 96 },   /* the shaft beside the stairs */
