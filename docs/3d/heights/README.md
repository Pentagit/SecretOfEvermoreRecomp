# Height maps of all rooms

Written by `node tools/renderer/heights.mts` from what the 3D maps mod works out while it runs; do not edit. One dot is 4×4 room pixels. The colours are ours, not the
game's: **blue** is the ground, **green** one cliff higher, **red** two, **yellow** three; grey lies between, the lighter the higher; violet lies below the ground.
The lighter shade of a colour is where one can walk.

**How to read one:** hardly any room has cliffs, so where one walks should be one even blue. A walkable patch of another colour is a level that leaked, a thin line a
post, a grey spot in the middle of a path a bulge. The table lists what a program finds that way; it can be wrong, a look at the room decides
(`lab.mts look <room>@<x>,<y>`). `heights.mts --compare` says which rooms a change touched.

| Room | Size | Floors | Suspicious, worst first (room pixels) | |
|---|---|---|---|---|
| `0x00` | 592×1088 | one | a bump in the ground of 16 at 408,140; a bump in the ground of 16 at 488,140; a bump in the ground of 16 at 72,988; a bump in the ground of 16 at 152,988 | ![00](00.png) |
| `0x01` | 528×784 | several | a bump in the ground of 16 at 280,148; a bump in the ground of 16 at 408,596; a bump in the ground of 16 at 80,624; a bump in the ground of 16 at 132,380; a step of 30 at 212,148; 11 more | ![01](01.png) |
| `0x02` | 448×896 | several | a tower of 516 at 284,172; a bump in the ground of 516 at 284,76; a bump in the ground of 264 at 284,432; a bump in the ground of 334 at 356,280; a bump in the ground of 334 at 216,280; 21 more | ![02](02.png) |
| `0x03` | 320×896 | several | a tower of 516 at 156,172; a bump in the ground of 516 at 160,92; a bump in the ground of 334 at 176,388; a bump in the ground of 334 at 80,296; a bump in the ground of 286 at 252,336; 10 more | ![03](03.png) |
| `0x04` | 368×400 | one | a bump in the ground of 70 at 320,196; a bump in the ground of 70 at 272,360; a bump in the ground of 70 at 324,316; a bump in the ground of 70 at 232,344; a bump in the ground of 62 at 316,220; 7 more | ![04](04.png) |
| `0x05` | 768×1008 | one | a bump in the ground of 70 at 408,624; a bump in the ground of 70 at 436,628; a post of 81 at 104,612; a bump in the ground of 78 at 384,628; a post of 76 at 632,644; 8 more | ![05](05.png) |
| `0x06` | 1280×1312 | several | a tower of 270 at 656,372; a step of 100 at 656,252; a step of 100 at 432,252; a step of 100 at 880,252; a step of 76 at 600,308; 23 more | ![06](06.png) |
| `0x07` | 592×672 | one | a post of 48 at 364,244; a post of 48 at 348,276 | ![07](07.png) |
| `0x08` | 768×944 | several | a bump in the ground of 16 at 352,320; a bump in the ground of 16 at 232,612; a bump in the ground of 16 at 472,608; a step of 27 at 212,472; a step of 27 at 484,472; 11 more | ![08](08.png) |
| `0x09` | 512×704 | one | a post of 42 at 244,564; a post of 42 at 268,564; a post of 25 at 120,360; a post of 25 at 392,360 | ![09](09.png) |
| `0x0A` | 768×1216 | several | a step of 45 at 56,712; a post of 64 at 340,476; a post of 64 at 436,92; a post of 64 at 228,476; a post of 61 at 532,668; 110 more | ![0a](0a.png) |
| `0x0B` | 1376×672 | several | a tower of 302 at 688,52; a bump in the ground of 16 at 1208,360; a bump in the ground of 16 at 168,356; a step of 15 at 268,348; a step of 15 at 1100,348; 2 more | ![0b](0b.png) |
| `0x0C` | 720×528 | one | a bump in the ground of 16 at 56,144; a bump in the ground of 16 at 24,432; a bump in the ground of 13 at 552,80 | ![0c](0c.png) |
| `0x0D` | 656×976 | several | a post of 88 at 580,392; a post of 64 at 580,264; a post of 56 at 356,704; a post of 32 at 588,412; a post of 40 at 244,788; 9 more | ![0d](0d.png) |
| `0x0E` | 512×512 | one | a post of 84 at 268,204; a post of 48 at 276,228; a post of 48 at 328,188; a post of 68 at 340,228 | ![0e](0e.png) |
| `0x0F` | 1008×688 | several | a post of 43 at 360,132; a bump in the ground of 13 at 296,80 | ![0f](0f.png) |
| `0x10` | 384×240 | one | a post of 32 at 64,212; a post of 32 at 336,212 | ![10](10.png) |
| `0x11` | 496×720 | several | a tower of 288 at 224,44; a tower of 280 at 16,496; a tower of 264 at 4,276; a tower of 272 at 412,512; a tower of 264 at 420,260; 12 more | ![11](11.png) |
| `0x12` | 1792×1440 | one | a post of 52 at 932,1200; a post of 92 at 1368,288; a post of 92 at 1512,288; a post of 92 at 524,920; a post of 84 at 820,632; 27 more | ![12](12.png) |
| `0x13` | 368×384 | several | a post of 102 at 32,180 | ![13](13.png) |
| `0x14` | 512×736 | several | a bump in the ground of 60 at 292,464; a step of 30 at 252,380; a step of 28 at 172,440; a post of 28 at 156,116; a step of 20 at 336,436; 2 more | ![14](14.png) |
| `0x15` | 384×384 | one | – | ![15](15.png) |
| `0x16` | 832×1360 | one | a post of 96 at 140,1008; a post of 72 at 364,932; a post of 64 at 212,1256; a post of 60 at 380,1132; a post of 72 at 608,780; 14 more | ![16](16.png) |
| `0x17` | 464×736 | one | a post of 52 at 92,400; a post of 52 at 128,400; a post of 52 at 332,400; a post of 52 at 368,400; a post of 52 at 92,248; 8 more | ![17](17.png) |
| `0x18` | 384×512 | one | a post of 84 at 188,60; a post of 68 at 308,312; a post of 64 at 132,424; a post of 36 at 316,372 | ![18](18.png) |
| `0x19` | 1184×1056 | one | a bump in the ground of 78 at 468,124; a bump in the ground of 78 at 680,120; a bump in the ground of 70 at 1072,312; a bump in the ground of 70 at 784,800; a bump in the ground of 70 at 608,928; 137 more | ![19](19.png) |
| `0x1A` | 1072×1312 | several | a tower of 237 at 168,24; a tower of 222 at 552,8; a tower of 216 at 292,72; a post of 27 at 144,636; a step of 24 at 676,452; 17 more | ![1a](1a.png) |
| `0x1B` | 1552×1808 | one | a post of 68 at 700,1340; a post of 46 at 80,204; a post of 46 at 1136,204; a post of 46 at 404,212; a post of 46 at 428,212; 15 more | ![1b](1b.png) |
| `0x1C` | 1024×448 | several | a bump in the ground of 16 at 512,284; a bump in the ground of 126 at 512,40; a bump in the ground of 16 at 912,284; a bump in the ground of 16 at 120,292; a step of 128 at 512,28; 26 more | ![1c](1c.png) |
| `0x1D` | 1104×896 | several | a tower of 340 at 256,116; a bump in the ground of 16 at 984,820; a step of 125 at 476,412; a step of 125 at 64,380; a step of 181 at 124,304; 50 more | ![1d](1d.png) |
| `0x1E` | 720×384 | one | a bump in the ground of 46 at 156,64; a post of 23 at 504,180; a post of 23 at 88,292 | ![1e](1e.png) |
| `0x1F` | 800×400 | one | a post of 84 at 396,120; a post of 46 at 392,248; a post of 46 at 648,248; a post of 44 at 408,248; a post of 44 at 504,248; 18 more | ![1f](1f.png) |
| `0x20` | 384×352 | one | a bump in the ground of 13 at 112,340; a bump in the ground of 12 at 364,52; a bump in the ground of 13 at 376,68 | ![20](20.png) |
| `0x21` | 272×304 | one | a bump in the ground of 144 at 264,68 | ![21](21.png) |
| `0x22` | 1200×1264 | one | – | ![22](22.png) |
| `0x23` | 496×672 | several | a bump in the ground of 14 at 296,356; a post of 50 at 72,388 | ![23](23.png) |
| `0x24` | 1136×1600 | one | a bump in the ground of 94 at 328,280; a bump in the ground of 94 at 392,440; a bump in the ground of 94 at 456,440; a bump in the ground of 94 at 776,456; a post of 78 at 864,808; 20 more | ![24](24.png) |
| `0x25` | 1008×928 | several | a post of 61 at 636,608; a post of 29 at 60,184 | ![25](25.png) |
| `0x26` | 304×288 | one | a bump in the ground of 30 at 132,84; a bump in the ground of 30 at 152,84; a bump in the ground of 30 at 84,100; a bump in the ground of 30 at 104,100; a bump in the ground of 30 at 100,212; 1 more | ![26](26.png) |
| `0x27` | 800×768 | one | a post of 42 at 64,176; a post of 42 at 64,592; a post of 43 at 64,536; a bump in the ground of 14 at 680,468; a post of 42 at 100,84; 12 more | ![27](27.png) |
| `0x28` | 1328×1312 | one | a post of 96 at 872,1024; a post of 60 at 836,1060; a post of 64 at 320,1032; a post of 62 at 656,720; a post of 62 at 668,720; 8 more | ![28](28.png) |
| `0x29` | 672×1120 | several | a bump in the ground of 151 at 208,540; a bump in the ground of 151 at 464,540; a bump in the ground of 151 at 208,748; a bump in the ground of 151 at 336,748; a bump in the ground of 151 at 464,748; 16 more | ![29](29.png) |
| `0x2A` | 1024×672 | one | a bump in the ground of 119 at 112,184; a bump in the ground of 119 at 912,184; a bump in the ground of 103 at 912,580; a bump in the ground of 103 at 112,580; a bump in the ground of 103 at 112,288; 27 more | ![2a](2a.png) |
| `0x2B` | 1104×528 | several | a bump in the ground of 78 at 1080,208; a bump in the ground of 78 at 1072,356; a bump in the ground of 84 at 28,140; a bump in the ground of 78 at 56,464; a bump in the ground of 78 at 60,416; 37 more | ![2b](2b.png) |
| `0x2C` | 336×448 | one | a bump in the ground of 119 at 112,300; a bump in the ground of 119 at 240,300; a bump in the ground of 103 at 112,132; a bump in the ground of 103 at 240,132; a post of 64 at 28,280; 12 more | ![2c](2c.png) |
| `0x2D` | 1680×1536 | several | a tower of 210 at 192,720; a bump in the ground of 119 at 572,880; a bump in the ground of 119 at 444,960; a bump in the ground of 119 at 700,960; a bump in the ground of 119 at 572,1072; 33 more | ![2d](2d.png) |
| `0x2E` | 320×240 | one | a post of 40 at 100,108; a bump in the ground of 16 at 184,56; a bump in the ground of 16 at 132,56; a post of 36 at 108,104; a bump in the ground of 16 at 156,76 | ![2e](2e.png) |
| `0x2F` | 1040×912 | one | a bump in the ground of 70 at 68,800; a bump in the ground of 78 at 932,488; a bump in the ground of 78 at 952,800; a bump in the ground of 78 at 768,416; a bump in the ground of 78 at 64,488; 67 more | ![2f](2f.png) |
| `0x30` | 1072×736 | one | a post of 32 at 36,124; a bump in the ground of 18 at 556,140; a post of 32 at 624,100; a bump in the ground of 18 at 88,600; a post of 36 at 100,292; 2 more | ![30](30.png) |
| `0x31` | 1568×320 | one | – | ![31](31.png) |
| `0x32` | 688×256 | one | a bump in the ground of 126 at 268,52; a bump in the ground of 126 at 8,24; a bump in the ground of 62 at 8,88; a bump in the ground of 52 at 360,72; a bump in the ground of 52 at 376,72; 8 more | ![32](32.png) |
| `0x33` | 320×256 | one | – | ![33](33.png) |
| `0x34` | 288×288 | one | – | ![34](34.png) |
| `0x35` | 1744×368 | one | a post of 32 at 68,152 | ![35](35.png) |
| `0x36` | 400×400 | one | a post of 96 at 256,280 | ![36](36.png) |
| `0x37` | 896×2000 | one | a post of 96 at 132,1632; a post of 96 at 740,1128; a post of 96 at 460,596; a post of 96 at 404,336; a post of 96 at 436,1136; 44 more | ![37](37.png) |
| `0x38` | 1328×1456 | one | – | ![38](38.png) |
| `0x39` | 704×608 | several | a tower of 500 at 368,100; a bump in the ground of 500 at 360,32; a bump in the ground of 340 at 540,172; a bump in the ground of 284 at 540,228; a bump in the ground of 224 at 540,288; 5 more | ![39](39.png) |
| `0x3A` | 448×352 | one | – | ![3a](3a.png) |
| `0x3B` | 1280×1424 | several | – | ![3b](3b.png) |
| `0x3C` | 2032×1536 | one | a post of 96 at 980,272; a post of 96 at 484,288; a post of 96 at 1188,752; a post of 96 at 596,1296; a post of 96 at 340,792; 27 more | ![3c](3c.png) |
| `0x3D` | 1408×1200 | several | a post of 48 at 748,1176; a post of 48 at 428,360; a post of 48 at 176,668; a post of 48 at 80,780; a post of 48 at 640,892; 4 more | ![3d](3d.png) |
| `0x3E` | 1600×384 | several | a post of 48 at 1304,148; a post of 56 at 16,112; a post of 56 at 512,128; a post of 56 at 1056,128; a post of 56 at 1548,164; 10 more | ![3e](3e.png) |
| `0x3F` | 384×592 | several | – | ![3f](3f.png) |
| `0x40` | 384×672 | one | a post of 41 at 284,264; a post of 41 at 216,184; a post of 26 at 252,532; a post of 22 at 132,260 | ![40](40.png) |
| `0x41` | 976×752 | one | – | ![41](41.png) |
| `0x42` | 720×576 | several | a post of 32 at 364,136; a post of 32 at 356,112; a post of 32 at 468,468 | ![42](42.png) |
| `0x43` | 768×288 | one | – | ![43](43.png) |
| `0x44` | 720×944 | several | a step of 48 at 8,748; a step of 48 at 8,764; a post of 38 at 512,396; a bump in the ground of 14 at 600,384; a bump in the ground of 14 at 484,416; 1 more | ![44](44.png) |
| `0x45` | 544×768 | one | a bump in the ground of 110 at 464,480; a bump in the ground of 14 at 72,128; a bump in the ground of 14 at 312,128 | ![45](45.png) |
| `0x46` | 784×816 | several | a bump in the ground of 16 at 360,188; a bump in the ground of 16 at 408,188; a bump in the ground of 16 at 584,188; a bump in the ground of 16 at 632,188 | ![46](46.png) |
| `0x47` | 896×608 | one | a post of 80 at 480,112; a post of 80 at 672,112; a post of 58 at 844,276; a post of 38 at 424,412; a post of 38 at 520,412; 8 more | ![47](47.png) |
| `0x48` | 1824×1312 | one | a post of 96 at 56,1216; a post of 84 at 1764,1224; a post of 88 at 124,1224; a post of 88 at 636,1224; a post of 88 at 1148,1224; 77 more | ![48](48.png) |
| `0x49` | 960×736 | several | a post of 96 at 364,544; a post of 96 at 572,272; a post of 96 at 492,512; a post of 96 at 508,516; a post of 96 at 716,216; 93 more | ![49](49.png) |
| `0x4A` | 320×448 | one | – | ![4a](4a.png) |
| `0x4B` | 1696×2000 | one | – | ![4b](4b.png) |
| `0x4C` | 352×576 | several | a bump in the ground of 126 at 244,40; a bump in the ground of 126 at 76,36; a bump in the ground of 16 at 72,404; a bump in the ground of 126 at 328,12; a bump in the ground of 16 at 280,396; 7 more | ![4c](4c.png) |
| `0x4D` | 608×272 | several | a step of 107 at 20,132; a step of 76 at 564,132; a bump in the ground of 86 at 8,116; a bump in the ground of 104 at 488,24; a bump in the ground of 24 at 588,152; 5 more | ![4d](4d.png) |
| `0x4E` | 496×1632 | one | a post of 44 at 256,80; a post of 44 at 88,456; a post of 44 at 256,464; a post of 44 at 88,584; a post of 44 at 188,848; 73 more | ![4e](4e.png) |
| `0x4F` | 528×720 | one | a post of 40 at 388,324 | ![4f](4f.png) |
| `0x51` | 800×896 | one | a post of 48 at 236,184; a post of 48 at 508,184; a post of 48 at 780,184; a post of 48 at 508,488; a post of 48 at 780,488; 13 more | ![51](51.png) |
| `0x52` | 512×240 | one | a post of 40 at 76,128; a post of 40 at 332,128 | ![52](52.png) |
| `0x54` | 960×752 | several | a bump in the ground of 110 at 880,24; a bump in the ground of 84 at 80,520; a post of 116 at 432,552; a post of 26 at 700,296; a post of 32 at 356,136; 18 more | ![54](54.png) |
| `0x55` | 1920×1168 | several | a step of 48 at 496,444; a step of 48 at 1696,780; a step of 17 at 300,812; a step of 17 at 412,812; a step of 48 at 472,544; 3 more | ![55](55.png) |
| `0x56` | 1504×928 | several | a step of 48 at 1120,524; a step of 48 at 1096,624; a step of 48 at 1140,624; a step of 31 at 1436,876; a step of 31 at 1468,876; 2 more | ![56](56.png) |
| `0x57` | 1664×960 | one | a post of 48 at 1164,172; a post of 48 at 960,168; a post of 68 at 956,216; a post of 68 at 1172,216; a post of 68 at 1084,344; 11 more | ![57](57.png) |
| `0x58` | 544×544 | several | a post of 29 at 24,276; a post of 29 at 24,340; a post of 29 at 24,404; a post of 37 at 516,280; a post of 37 at 516,344; 13 more | ![58](58.png) |
| `0x59` | 928×1264 | several | a post of 48 at 588,484; a post of 48 at 196,488; a post of 27 at 400,236; a post of 48 at 188,452; a post of 32 at 236,356; 8 more | ![59](59.png) |
| `0x5A` | 432×384 | several | a step of 48 at 168,140; a step of 48 at 100,144; a bump in the ground of 12 at 108,216; a step of 48 at 44,144 | ![5a](5a.png) |
| `0x5B` | 1152×768 | several | – | ![5b](5b.png) |
| `0x5C` | 496×416 | one | – | ![5c](5c.png) |
| `0x5D` | 320×640 | one | a bump in the ground of 78 at 68,324; a bump in the ground of 78 at 264,472; a bump in the ground of 78 at 260,316; a bump in the ground of 78 at 72,456; a post of 58 at 68,368; 2 more | ![5d](5d.png) |
| `0x5E` | 352×832 | several | a post of 28 at 72,404; a step of 16 at 204,620; a step of 16 at 280,452; a step of 16 at 208,608 | ![5e](5e.png) |
| `0x5F` | 848×896 | one | a post of 76 at 704,824 | ![5f](5f.png) |
| `0x60` | 352×272 | several | a bump in the ground of 13 at 40,144; a bump in the ground of 13 at 40,160; a bump in the ground of 13 at 40,176; a bump in the ground of 13 at 40,192; a bump in the ground of 13 at 40,208 | ![60](60.png) |
| `0x62` | 800×608 | several | a post of 96 at 224,416; a post of 96 at 320,416; a post of 76 at 540,248; a post of 68 at 380,400; a post of 72 at 160,404; 25 more | ![62](62.png) |
| `0x63` | 752×320 | one | a post of 26 at 656,184 | ![63](63.png) |
| `0x64` | 336×288 | one | a post of 64 at 116,120; a post of 60 at 276,144; a post of 32 at 244,144 | ![64](64.png) |
| `0x65` | 1280×1584 | several | – | ![65](65.png) |
| `0x66` | 768×608 | one | a bump in the ground of 30 at 296,136; a post of 80 at 72,436; a post of 77 at 40,388; a post of 42 at 284,472; a bump in the ground of 14 at 80,100; 11 more | ![66](66.png) |
| `0x67` | 1376×1168 | several | a post of 48 at 76,112; a post of 32 at 52,388; a post of 32 at 156,168; a post of 32 at 68,344; a post of 36 at 40,384; 33 more | ![67](67.png) |
| `0x68` | 768×800 | one | a post of 82 at 440,128; a post of 82 at 448,128; a post of 72 at 284,280; a post of 72 at 448,284; a post of 96 at 668,196; 25 more | ![68](68.png) |
| `0x69` | 864×1264 | several | a tower of 432 at 472,200; a tower of 227 at 380,460; a tower of 236 at 588,420; a tower of 233 at 592,456; a tower of 233 at 384,488; 2 more | ![69](69.png) |
| `0x6B` | 768×544 | one | a post of 44 at 544,28; a post of 36 at 84,148 | ![6b](6b.png) |
| `0x6C` | 512×544 | several | a bump in the ground of 148 at 256,24; a bump in the ground of 15 at 12,300; a bump in the ground of 15 at 16,116; a bump in the ground of 15 at 496,300; a bump in the ground of 14 at 16,164; 2 more | ![6c](6c.png) |
| `0x6D` | 416×656 | one | a post of 96 at 188,520; a post of 96 at 348,500; a post of 96 at 284,536; a post of 96 at 300,536; a post of 96 at 172,544; 10 more | ![6d](6d.png) |
| `0x6E` | 608×976 | several | a post of 52 at 212,320; a post of 52 at 148,376; a post of 44 at 44,336; a post of 52 at 212,200; a post of 52 at 328,644; 2 more | ![6e](6e.png) |
| `0x6F` | 608×976 | several | a post of 52 at 212,320; a post of 52 at 148,376; a post of 44 at 44,336; a post of 52 at 212,200; a post of 52 at 328,644; 2 more | ![6f](6f.png) |
| `0x70` | 1136×448 | several | a bump in the ground of 128 at 568,232; a tower of 282 at 80,40; a step of 128 at 168,332; a step of 128 at 932,332; a post of 38 at 12,312; 9 more | ![70](70.png) |
| `0x71` | 1888×1568 | several | a post of 74 at 1596,80; a post of 28 at 584,480; a post of 42 at 28,768; a post of 94 at 364,596; a post of 84 at 636,196; 10 more | ![71](71.png) |
| `0x72` | 976×928 | several | a post of 64 at 872,244 | ![72](72.png) |
| `0x73` | 2048×1120 | one | a post of 44 at 284,376; a post of 44 at 272,376 | ![73](73.png) |
| `0x74` | 832×1120 | one | a post of 84 at 220,168; a post of 96 at 744,520; a post of 28 at 312,584; a post of 52 at 572,200; a post of 44 at 312,868; 5 more | ![74](74.png) |
| `0x75` | 464×592 | several | a tower of 242 at 164,32; a tower of 242 at 120,284; a tower of 234 at 132,104; a tower of 226 at 148,120; a tower of 218 at 164,136; 8 more | ![75](75.png) |
| `0x76` | 832×1120 | one | a bump in the ground of 78 at 304,976; a bump in the ground of 78 at 148,656; a bump in the ground of 78 at 144,248; a bump in the ground of 78 at 176,416; a bump in the ground of 78 at 140,124; 107 more | ![76](76.png) |
| `0x77` | 480×400 | one | a post of 80 at 308,144; a post of 56 at 148,144; a post of 56 at 332,144; a post of 80 at 164,148; a post of 34 at 192,56; 2 more | ![77](77.png) |
| `0x78` | 496×720 | several | a tower of 292 at 228,52; a tower of 292 at 448,400; a tower of 292 at 48,512; a tower of 240 at 48,572; a tower of 228 at 444,568; 14 more | ![78](78.png) |
| `0x79` | 1792×1440 | one | a post of 92 at 236,904; a post of 60 at 428,280; a post of 76 at 1512,756; a post of 36 at 180,248; a post of 32 at 92,280; 30 more | ![79](79.png) |
| `0x7A` | 272×352 | several | a post of 90 at 80,256; a post of 84 at 204,156; a post of 84 at 188,200; a post of 84 at 172,232; a post of 62 at 156,104; 2 more | ![7a](7a.png) |
| `0x7B` | 1616×768 | several | a bump in the ground of 26 at 1488,128; a bump in the ground of 26 at 172,204; a bump in the ground of 26 at 180,240; a bump in the ground of 16 at 152,500; a bump in the ground of 26 at 348,636; 26 more | ![7b](7b.png) |
| `0x7C` | 1616×960 | several | a tower of 276 at 68,228; a tower of 270 at 1212,120; a tower of 258 at 540,64; a tower of 276 at 204,112; a tower of 266 at 1556,100; 61 more | ![7c](7c.png) |
| `0x7D` | 1744×1120 | one | a post of 80 at 372,448; a post of 96 at 1212,808; a post of 96 at 1056,808; a bump in the ground of 48 at 1056,436; a post of 44 at 452,288; 10 more | ![7d](7d.png) |
| `0x7E` | 1648×496 | one | a post of 44 at 1444,244; a post of 44 at 1268,360; a post of 44 at 1444,360; a post of 44 at 1456,252; a post of 44 at 1280,364; 21 more | ![7e](7e.png) |
