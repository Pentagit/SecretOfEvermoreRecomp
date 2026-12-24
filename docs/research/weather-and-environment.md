# Weather and Environmental Effects Across All 127 Maps

Date: 2026-12-24. Research and architecture proposal for adding atmospheric weather and biome-specific environmental
effects to the [3D maps](../mods/maps3d.md) renderer in `SecretOfEvermoreRecomp`, inspired by *World of Warcraft: Forever*'s
weather overhaul.

Builds directly on the existing rendering subsystems: [world.md](../renderer/world.md) (4×4 height/cover/surface maps),
[light.md](../renderer/light.md) (ray-traced lighting, cloud shadows, window beams, lava glow),
[water.md](../renderer/water.md) (2D wave heightfield, specular glints), [smoke.md](../renderer/smoke.md) (fluid smoke
plumes), and [owner-rules.md](../3d/owner-rules.md).

Generated comparison renders (local only, gitignored — never committed) live under `out/renderer/weather-research/`:
`cmp-01-jungle-38.png`, `cmp-02-village-25.png`, `cmp-03-swamp-65.png`, `cmp-04-desert-1b.png`,
`cmp-05-nobilia-4c.png`, `cmp-06-darkforest-22.png`, `cmp-07-castle-7b.png`, `cmp-08-hut-34.png`,
`cmp-09-volcano-3b.png`, and `cmp-10-omnitopia-44-49.png`.

---

## 1. Why *WoW Forever* Weather Works (Design Pillars)

*World of Warcraft: Forever*'s environmental overhaul resonated because weather stopped acting like a flat particle
overlay and started behaving as a **cohesive atmospheric system**. Seven design pillars translate cleanly to
*Secret of Evermore*'s fixed-camera 3D rooms:

1. **Continuous rolling fronts, not hard toggles.** Weather transitions smoothly over minutes (Clear → Overcast →
   Drizzle/Storm → Clearing) and persists when walking between connected outdoor maps, instead of snapping on/off at
   room loads.
2. **Full lighting and color transformation.** Storms deepen shadows into cool slate-blue while **preserving warm
   practical light sources** (campfires, hearths, torches, lava). The warm-vs-cool contrast is what makes shelters and
   braziers feel inviting during a storm.
3. **Dynamic directional lightning.** Lightning flashes are not full-screen white strobes: they spike a directional
   sky light from the upper quadrant so roof ridges, cliff crests, gargoyles, and tree canopies catch crisp blue-white
   rim highlights while leeward faces stay shadowed.
4. **Height- and depth-aware fog/mist.** Mist collects in low-elevation basins (swamp pools under raised wooden
   walkways, chasm floors, valleys) rather than washing out the entire frame uniformly.
5. **Surface interaction.** Rain hits the world: concentric ripples disturb water surfaces, wet cobblestones catch soft
   specular sheen, splashes break on exposed paths, and tree canopies/roofs shelter the ground beneath them.
6. **Shelter ("inn") contrast.** Stepping inside a hut, inn, or hall while a storm rages outdoors should feel cozy and
   protected: warm hearth bounce fills the room, while windows shift to cold stormy light with rain streaks visible on
   the panes and dust motes drifting through the beam.
7. **Acoustic muffling & player control.** Rain and rolling thunder muffle smoothly when stepping indoors, and players
   can tune intensity, disable lightning flashes (photosensitivity), or toggle optional seasonal weather (such as snow
   in Gothica) without touching guest state.

---

## 2. Existing Foundations and Gaps in `SecretOfEvermoreRecomp`

### Already implemented in `src/soe_maps3d*.c`

| Capability | Where | How weather reuses it |
|---|---|---|
| Per-node heights, cover, walkability & surface classes (`4×4` px grid) | `src/soe_maps3d_world.c` (`M3dWorld`, `M3dWorldDump`) | Canopy shelter mask, low-lying mist height factor, wet-ground mask, lightning normal gradient |
| Ray-traced sun, point lights, soft shadows (`Soften`) | `src/soe_maps3d_light.c` | Dynamic overcast sun attenuation, ambient color tint, lightning directional light spike |
| Procedural drifting cloud noise (`Cloud()`) | `src/soe_maps3d_light.c` | Drives overcast cloud coverage and storm shadow density |
| Volumetric window shaft & dust motes (`Beam()`, `Dust()`) | `src/soe_maps3d_light.c` | Extends to jungle canopy god rays and shifts color/intensity during outdoor storms |
| 2D wave heightfield, specular glints (`Glint()`, `M3dWaterTouch`) | `src/soe_maps3d_water.c` | Raindrop ripple injection across `kWater` surfaces with specular sky/lightning glints |
| Lava self-illumination, heat glow & bubbling | `src/soe_maps3d_lava.c` | Feeds rising ember spawns and thermal shimmer zones in volcano rooms |
| 2D fluid smoke simulation (`M3dSmokeStep`/`M3dSmokeDraw`) | `src/soe_maps3d_smoke.c` | Shares wind vector with rain/snow/ash; wind gusts push fire-pit plumes |
| Depth-buffered compositing before HUD (`KeepWindows`) | `src/soe_maps3d.c` (`SoeMaps3dEndFrame`) | Ensures fog, particles, and lightning never tint or cover portraits, HP bars, or menus |

### Gaps to close

1. **No persistent weather state machine.** Each room currently computes static sun/cloud values independently in
   `LightUp()`. Nothing tracks storm fronts, wind vector, precipitation intensity, or lightning timers across room loads.
2. **Binary `kOpenSky` mask has misclassified rooms.** `kOpenSky[4]` in `src/soe_maps3d_world.c` only distinguishes
   open sky vs closed, missing semi-open/glass/arched interiors (Section 3).
3. **No global ambient color grading or warm-light preservation.** `LightUp()` modulates scalar brightness (`l.ambient`,
   `l.sun`), not RGB mood tint with warm-source protection.
4. **No full-sky lightning directional light.** As noted in [light.md](../renderer/light.md), lightning currently lights
   only as a small sprite effect, not a sky-wide directional flash.
5. **No height-aware fog or depth-tested particle system.** Fog, rain, snow, sand streaks, fireflies, pollen, ash, and
   embers need a lightweight particle/fog pass drawn after `LightUp()` and before `KeepWindows()`.
6. **No raindrop impulse in `soe_maps3d_water.c` or wet-stone speculars.** `M3dWaterTouch` currently reacts only to
   waterfalls and entities.
7. **No canopy god rays.** Already listed as open work in [light.md](../renderer/light.md) and [3d/progress.md](../3d/progress.md).
8. **No audio mix hook for ambient weather & interior muffling.** Inspection of `SnesDesktopHostGame` in
   `snesrecomp/runner/src/desktop/host_main.h` shows no post-mix PCM callback for mods (only `create_spc_player` for
   APU upload interception). Two clean options exist without breaking `AGENTS.md` Rule 2 (upstream framework stays
   unmodified):
   - **Option A (Glue-only, zero upstream change):** Open a secondary procedural SDL audio stream in `src/soe_weather_audio.c`
     (pink/white noise filtered into rain/wind/thunder beds + low-pass cutoff driven by indoor/shelter state). Runs
     independently of SPC emulation and stays 100% MesenCE-identical.
   - **Option B (Upstream `snesrecomp` ticket):** Propose an optional `mix_audio(int16_t *pcm, int frames, int rate)` hook
     on `SnesDesktopHostGame` so weather audio blends cleanly inside the host's main audio stream, volume slider, and
     headless capture pipeline.

---

## 3. Visual Audit of `kOpenSky` (`src/soe_maps3d_world.c`)

Decoding `kOpenSky[4] = { 0xBE080FFEu, 0x058E88E7u, 0x3E0DD003u, 0x1C411FE4u }` yields **59 Open Sky** rooms and
**68 Closed** rooms across `0x00`–`0x7E`.

A headless visual audit sheet (`out/renderer/lab/lab-weather/sky-audit.png`, 2× scale, dramatic lighting) plus the 11
representative scenes revealed **5 concrete fixes** to `kOpenSky` and proved the need for a 4-state `SkyExposure` enum:

| Exposure Enum | Meaning | Weather Behavior |
|---|---|---|
| `CLOSED` | Roofed dungeon, cave, sewer, interior without daylight | No precipitation/sky light; localized micro-effects only (dust, drips, embers, steam) |
| `SEMI_OPEN` | Glass dome, open colonnade, arched hall, stained-glass hall, windowed hut | No rain indoors; exterior storm/lightning tints light beams, arches, and panes |
| `OPEN_SKY` | Full outdoor map or roofless courtyard/rampart | Full weather front, sun/clouds, rain/snow/sand, lightning, shelter under canopy/roofs |
| `CUTSCENE_SKY` | Pure background/auto-scroll flight or river cutscene (`kRoughPicture`) | Flat atmospheric overlay matching scene mood; no 3D height queries |

### Visually audited rooms (`sky-audit.png` & `weather-base-*.png`)

| Room | Map Name | `kOpenSky` Now | Visual Finding | Recommended `SkyExposure` |
|---|---|---|---|---|
| `0x39` | Ebon Keep Fire pit | `0` (Closed) | **Mismatch:** Open slate-blue sky clearly visible above the stone battlement wall and bare trees | `OPEN_SKY` |
| `0x36` | Both fire pits (Prehistoria) | `0` (Closed) | **Mismatch:** Lush outdoor jungle clearing ringed by ferns and a stone fire pit | `OPEN_SKY` |
| `0x1A` | Below chessboard | `1` (Open) | **Mismatch:** Dark subterranean chasm with stone pillars, lit torches, and stairs plunging into blackness — no sky | `CLOSED` (chasm mist + torch embers) |
| `0x37` | Gomi's Tower | `1` (Open) | **Confirmed:** Open sky clearly visible behind the wooden tower scaffolding | `OPEN_SKY` |
| `0x4D` | Nobilia, Inside palace | `0` (Closed) | **Mismatch:** Interior throne room with huge open colonnade arches overlooking a sunlit desert terrace | `SEMI_OPEN` |
| `0x5D` | Ebon Keep Courtyard | `1` (Open) | **Confirmed:** Open cobblestone courtyard with walls and trees | `OPEN_SKY` |
| `0x70` | Ivor Tower Exterior Bridges | `1` (Open) | **Confirmed:** Exterior castle ramparts, tiled roof, wooden balcony bridge | `OPEN_SKY` |
| `0x3A` | Nobilia, Fire pit | `1` (Open) | **Confirmed (roofless):** Semi-enclosed stone courtyard niche with torches | `OPEN_SKY` (wall-sheltered) |
| `0x44` | Omnitopia Greenhouse | `0` (Closed) | **Upgrade:** Biodome interior with towering vertical skylight beam (`cmp-10`) | `SEMI_OPEN` |
| `0x49` | Omnitopia Junkyard | `0` (Closed) | **Confirmed:** Dark orbital/industrial metal grating over junkyard pit (`cmp-10`) | `CLOSED` (coolant steam + arc sparks) |

Additional logical candidates to verify visually when implementing:
- `0x10` (Ebon Keep Stained Glass Hallway): `CLOSED` → candidate `SEMI_OPEN` (colored storm light through stained glass).
- `0x34` / `0x51` (Hut interiors with windows): `CLOSED` → `SEMI_OPEN` via existing `kEmitWindow` emitters (demonstrated in `cmp-08-hut-34.png`).
- `0x0C`, `0x0E`, `0x63`, `0x6F` (Inn, dining halls, trailers): `CLOSED` → `SEMI_OPEN` wherever `kEmitWindow` finds daylight panes.

---

## 4. Fourteen Weather and Environmental Biomes

| # | Biome ID | Visual Mood & Lighting | Primary Weather States | Micro-Effects | Audio Profile (if enabled) |
|---|---|---|---|---|---|
| 1 | `INTRO_SUBURBIA` | Warm nostalgic 1965 dusk / stormy 1995 overcast | Clear, Overcast, Rain, Thunderstorm | Drifting leaves, window glow, streetlamp halos | Gentle breeze / suburban rain |
| 2 | `JUNGLE` | Lush emerald; warm golden shafts through canopy | Sun Shafts, Humid Haze, Tropical Monsoon | Canopy god rays, floating pollen, canopy-occluded rain | Leaf patter, distant tropical thunder |
| 3 | `PREHISTORIA_VILLAGE` | Earthy warm; dramatic orange fire-pit contrast | Clear, Overcast, Heavy Thunderstorm | Lightning crest rims, blowing hearth smoke, puddles | Heavy rain on thatch, rolling thunder |
| 4 | `SWAMP` | Humid jade-teal; low-lying volumetric mist | Bog Mist, Light Drizzle, Heavy Rain | Height-layered fog under walkways, fireflies, green rain ripples | Frogs/crickets, soft water drizzle |
| 5 | `VOLCANO` | Incandescent amber vs dark basalt rock | Smoldering, Ashfall, Intense Heat Wave | Rising embers w/ trails, dark ash flakes, lava heat shimmer | Low magma rumble, faint crackle |
| 6 | `DESERT` | Sun-bleached ochre, high glare | Clear Heat, Dusty Breeze, Sandstorm | Billowing ochre dust veils, horizontal sand streaks, heat haze | Howling dry wind, sand hiss |
| 7 | `COASTAL_OASIS` | Crisp Mediterranean azure & pale sandstone | Clear, Coastal Breeze, Rain Squall | Concentric fountain/bay ripples, wet stone glints, sea spray | Waves + crisp rain on stone |
| 8 | `PYRAMID_EXT` | Ancient limestone, hard desert shadows | Clear, Hazy Wind, Dust Squall | Blowing fine sand over steps, shafted doorway dust | Dry canyon wind |
| 9 | `DARK_FOREST` | Haunted midnight blue-grey | Dense Fog, Cold Rain, Thunderstorm | Thick rolling canopy fog, distant lightning crown wash | Eerie wind, heavy muffled rain |
| 10 | `GOTHIC_EXT` | Moody slate-stone; optional winter frost | Overcast, Gothic Thunderstorm, **Optional Snowstorm** | Wet flagstones, gargoyle lightning rims, 3-depth swirling snow | Courtyard rain / howling blizzard |
| 11 | `GOTHIC_INT` | Warm torchlight vs cool stone drafts | Cozy Shelter (tracks outdoor storm) | Dust motes, candle flicker bounce, stormy stained-glass beams | Muffled exterior storm & thunder |
| 12 | `CAVE_RUIN` | Deep subterranean indigo/umber | Calm, Dripping Moisture, Subterranean Fog | Floor-hugging chasm mist, water drips & pool ripples, spore dust | Hollow drip echoes, low rumble |
| 13 | `OMNITOPIA_DOME` | Humid biodome glass-filtered cyan/emerald | Clear Dome, Humid Mist, Irrigation Mist | Glass skylight shafts, drifting spores/pollen | Soft HVAC hum, subtle mist hiss |
| 14 | `OMNITOPIA_STATION` | Cold steel blue, fluorescent accents | Nominal, Steam Vent, Electrical Fault | Low coolant steam plumes, weld/arc sparks, jagged mini arcs | Electrical hum, steam hiss, zaps |

---

## 5. Complete 127-Map Reference Table (`0x00`–`0x7E`)

Every vanilla map in *Secret of Evermore*. `OpenSky` shows the current bit in `src/soe_maps3d_world.c` (`kOpenSky[4]`) and the recommended `SkyExposure` (`=`: unchanged, `*`: visually audited in `sky-audit.png` or `weather-base-*.png`).

| ID | Area | Map Name | `kOpenSky` → Rec | Biome | Weather States | Key Interactions & Micro-Effects |
|:---:|:---|:---|:---|:---|:---|:---|
| `0x00` | Omnitopia | Alarm room | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal / Alert | Red alarm pulse sync, faint steam |
| `0x01` | Prehistoria | Exterior of Blimp's Hut | `1` → `OPEN_SKY` | `SWAMP` | Mist / Drizzle / Rain | Bog mist over murky bay, water ripples, fireflies |
| `0x02` | Intro | Mansion Exterior 1965 | `1` → `OPEN_SKY` | `INTRO_SUBURBIA` | Clear / Overcast / Rain | Nostalgic dusk shafts, drifting leaves, wet roof sheen |
| `0x03` | Intro | Mansion Exterior 1995 | `1` → `OPEN_SKY` | `INTRO_SUBURBIA` | Overcast / Thunderstorm | Dramatic lightning on mansion gate & facade |
| `0x04` | Antiqua | Crustacia fire pit | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Breeze / Squall | Bay ripples, warm fire-pit contrast, smoke pushed by wind |
| `0x05` | Antiqua | Between 'mids and halls | `1` → `OPEN_SKY` | `DESERT` | Clear / Dusty / Sandstorm | Ochre dust haze, sand streaks, cuttable grass sway |
| `0x06` | Antiqua | Outside of 'mids | `1` → `OPEN_SKY` | `PYRAMID_EXT` | Clear / Hazy / Dust Squall | Sand blowing over stepped terraces, water shore ripples |
| `0x07` | Antiqua | West of Crustacia | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Breeze / Rain | River ripples, cliff lightning rims, canopy shelter |
| `0x08` | Antiqua | Nobilia, Square | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Overcast / Rain | Wet paving speculars, canopy/awning rain occlusion |
| `0x09` | Antiqua | Nobilia, Square (Aegis) | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Overcast / Squall | Dramatic boss-arena overcast, dust clouds |
| `0x0A` | Antiqua | Nobilia, Market | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Overcast / Rain | Rain occluded under market awnings, wet cobblestone glints |
| `0x0B` | Antiqua | Nobilia, Palace grounds | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Breeze / Rain | Canal water ripples, warm brazier preservation |
| `0x0C` | Antiqua | Nobilia, Inn | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Window beam tracks outdoor storm, warm interior glow |
| `0x0D` | Gothica | Ebon Keep Hall | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Torchlight dust motes, faint interior draft |
| `0x0E` | Gothica | Ebon Keep Dining Room | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Tall window beams (`kRoughTall=160`) shift in storms |
| `0x0F` | Gothica | Ebon Keep West Room (Naris) | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Floating candle dust, muffled exterior thunder |
| `0x10` | Gothica | Ebon Keep Stained Glass Hall | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Colored stained-glass shafts flash with lightning |
| `0x11` | Gothica | Ebon Keep Queen's Room | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Great fire warmth vs tall-window storm light |
| `0x12` | Gothica | Ebon Keep sewers | `0` → `CLOSED` | `CAVE_RUIN` | Moisture / Fog | Low sewer mist, ceiling drips, water channel ripples |
| `0x13` | Gothica | Between sewers, Forest & Swamp | `1` → `OPEN_SKY` | `DARK_FOREST` | Fog / Drizzle / Rain | Transition mist blending swamp & dark forest tones |
| `0x14` | Gothica | Ebon Keep Tinker's Room | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Warm hearth/forge dust, occasional tool sparks |
| `0x15` | Misc | Room 0x15 (Test map) | `0` → `CLOSED` | `CAVE_RUIN` | Calm | Flat test grid — keep clean (sparks only) |
| `0x16` | Prehistoria | BBM | `0` → `CLOSED` | `CAVE_RUIN` | Deep Dust / Mist | Low bone-chasm haze beneath `kRoughDrop` bridges |
| `0x17` | Prehistoria | Bug room 2 | `0` → `CLOSED` | `CAVE_RUIN` | Deep Dust / Mist | Chasm mist & drifting spores |
| `0x18` | Prehistoria | Thraxx' room | `0` → `CLOSED` | `CAVE_RUIN` | Boss Haze | Subtle damp cavern fog, drifting organic spores |
| `0x19` | Gothica | Chessboard | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Overcast / Storm / Snow* | Checkerboard wet-stone reflections, optional snow |
| `0x1A` | Gothica | Below chessboard | `1` → **`CLOSED`*** | `CAVE_RUIN` | Chasm Mist | **Audit fix:** subterranean pit; no rain, chasm fog + torches |
| `0x1B` | Antiqua | Desert of Doom | `1` → `OPEN_SKY` | `DESERT` | Heat / Dusty / **Sandstorm** | Flagship showcase (`cmp-04`): ochre dust veils, sand streaks |
| `0x1C` | Antiqua | Nobilia, North of Market | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Overcast / Rain | Awning shelter, wet stone sheen, puddle splashes |
| `0x1D` | Antiqua | Nobilia, Arena (Vigor) | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Dusty / Squall | Drifting dust motes, dramatic storm clouds overhead |
| `0x1E` | Antiqua | Nobilia, Arena Holding Room | `0` → `CLOSED` | `CAVE_RUIN` | Calm / Dust | Grated shafts, floating arena dust |
| `0x1F` | Gothica | Doubles room in forest | `1` → `OPEN_SKY` | `DARK_FOREST` | Fog / Cold Rain | Canopy occlusion, eerie mist |
| `0x20` | Gothica | Timberdrake room in forest | `1` → `OPEN_SKY` | `DARK_FOREST` | Fog / Storm | Rolling forest fog, distant lightning on canopy |
| `0x21` | Gothica | Dark Forest entrance | `1` → `OPEN_SKY` | `DARK_FOREST` | Fog / Drizzle / Rain | Waterfall mist spray, pool ripples, save-point warmth |
| `0x22` | Gothica | Dark Forest | `1` → `OPEN_SKY` | `DARK_FOREST` | **Fog / Rain / Lightning** | Flagship showcase (`cmp-06`): rolling canopy fog, lightning |
| `0x23` | Antiqua | Halls SW | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Torch Haze | Drifting ancient dust motes, warm torch preservation |
| `0x24` | Antiqua | Halls NW | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Torch Haze | Same as `0x23` + low corner haze |
| `0x25` | Prehistoria | Fire Eyes' Village | `1` → `OPEN_SKY` | `PREHISTORIA_VILLAGE` | Clear / **Storm / Lightning** | Flagship showcase (`cmp-02`): fire-pit glow vs lightning |
| `0x26` | Prehistoria | West area with Defend | `1` → `OPEN_SKY` | `JUNGLE` | God Rays / Monsoon | Dense canopy (`75.6%`) shelters most rain |
| `0x27` | Prehistoria | Mammoth Graveyard | `1` → `OPEN_SKY` | `DESERT` | Dusty / Wind / Squall | Bone-pit dust mist, wind-swept ash/sand |
| `0x28` | Antiqua | Halls Collapsing Bridge | `0` → `CLOSED` | `CAVE_RUIN` | Chasm Dust | Falling grit/dust during bridge collapse |
| `0x29` | Antiqua | Halls main room | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Torch Haze | Soft interior dust shafts |
| `0x2A` | Antiqua | Halls Boss Room | `0` → `CLOSED` | `CAVE_RUIN` | Boss Haze | Subtle subterranean air haze |
| `0x2B` | Antiqua | Outside of halls | `1` → `OPEN_SKY` | `PYRAMID_EXT` | Clear / Dusty / Sandstorm | Blowing desert sand across stone steps |
| `0x2C` | Antiqua | Halls SE | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Torch Haze | Same as `0x23` |
| `0x2D` | Antiqua | Halls NE | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Torch Haze | Same as `0x23` |
| `0x2E` | Antiqua | Blimp's Cave | `0` → `CLOSED` | `CAVE_RUIN` | Cozy Shelter | Fire glow + drifting cavern dust |
| `0x2F` | Antiqua | Horace's camp | `1` → `OPEN_SKY` | `DESERT` | Clear / Dusty / Sandstorm | Warm campfires pop strongly through sandstorm haze |
| `0x30` | Antiqua | Crustacia inside pirate ship | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Creaking hull dust, muffled exterior wave/rain audio |
| `0x31` | Intro | Podunk 1965 | `1` → `OPEN_SKY` | `INTRO_SUBURBIA` | Clear / Overcast / Rain | Cinema marquee glow, angled awning rain shelter |
| `0x32` | Intro | Podunk 1995 | `1` → `OPEN_SKY` | `INTRO_SUBURBIA` | Overcast / Thunderstorm | Lightning on ruined cinema & wet asphalt |
| `0x33` | Prehistoria | Strong Heart's Exterior | `1` → `OPEN_SKY` | `PREHISTORIA_VILLAGE` | Clear / God Rays / Rain | Canopy rain occlusion, hut roof shelter |
| `0x34` | Prehistoria | Strong Heart's Hut | `0` → `SEMI_OPEN`* | `GOTHIC_INT` | **Cozy Shelter** | Flagship showcase (`cmp-08`): stormy window vs warm hearth |
| `0x35` | Antiqua | Cave connectors (Quicksand/etc.) | `0` → `CLOSED` | `CAVE_RUIN` | Moisture / Dust | Per-section tone (dry dust vs damp volcanic) |
| `0x36` | Prehistoria | Both fire pits | `0` → **`OPEN_SKY`*** | `JUNGLE` | God Rays / Rain | **Audit fix:** outdoor clearing; fire-pit smoke + rain |
| `0x37` | Gothica | Gomi's Tower | `1` → `OPEN_SKY`* | `GOTHIC_EXT` | Wind / Storm / Snow* | **Audit confirmed:** open sky behind wooden tower; gusty wind |
| `0x38` | Prehistoria | South jungle / Start | `1` → `OPEN_SKY` | `JUNGLE` | **God Rays / Monsoon** | Flagship showcase (`cmp-01`): canopy shafts, pollen, rain |
| `0x39` | Gothica | Ebon Keep Fire pit | `0` → **`OPEN_SKY`*** | `GOTHIC_EXT` | Overcast / Storm / Snow* | **Audit fix:** open sky above battlements; fire-pit contrast |
| `0x3A` | Antiqua | Nobilia, Fire pit | `1` → `OPEN_SKY`* | `COASTAL_OASIS` | Clear / Rain | **Audit confirmed:** roofless stone niche, brazier warmth |
| `0x3B` | Prehistoria | Volcano Room 2 | `0` → `CLOSED` | `VOLCANO` | **Embers / Ash / Heat** | Flagship showcase (`cmp-09`): rising embers, heat shimmer |
| `0x3C` | Prehistoria | Volcano Room 1 | `0` → `CLOSED` | `VOLCANO` | Embers / Ash / Heat | Lava-pit embers, dense volcanic haze |
| `0x3D` | Prehistoria | Pipe maze | `0` → `CLOSED` | `VOLCANO` | Steam / Embers | Rushing-water steam plumes where pipes cross magma |
| `0x3E` | Prehistoria | Side rooms of pipe maze | `0` → `CLOSED` | `VOLCANO` | Steam / Embers | Steam wisps over current channels |
| `0x3F` | Prehistoria | Volcano Boss Room | `0` → `CLOSED` | `VOLCANO` | Embers / Heat Wave | Intense magma heat shimmer & embers over pipe grid |
| `0x40` | Gothica | Swamp south of Gomi's Tower | `1` → `OPEN_SKY` | `SWAMP` | Bog Mist / Drizzle | Low mist, fireflies, drizzle |
| `0x41` | Prehistoria | North jungle | `1` → `OPEN_SKY` | `JUNGLE` | God Rays / Monsoon | Heavy canopy (`55.7%`) shafts & occluded rain |
| `0x42` | Omnitopia | Reactor room & control | `0` → `CLOSED` | `OMNITOPIA_STATION` | Steam / Sparks | Coolant vapor near reactor core |
| `0x43` | Omnitopia | Control room | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal | Subtle monitor glow dust motes |
| `0x44` | Omnitopia | Greenhouse | `0` → **`SEMI_OPEN`*** | `OMNITOPIA_DOME` | **Humid Mist / Shafts** | Flagship showcase (`cmp-10`): skylight shafts, floating spores |
| `0x45` | Omnitopia | Secret boss room | `0` → `CLOSED` | `OMNITOPIA_STATION` | Electrical Fault | Arc sparks, cold metallic haze |
| `0x46` | Omnitopia | Professor's lab & ship area | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal / Steam | Light lab steam & ship exhaust haze |
| `0x47` | Omnitopia | Storage room | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal | Minimal sterile dust motes |
| `0x48` | Omnitopia | Metroplex tunnels | `0` → `CLOSED` | `OMNITOPIA_STATION` | Steam Vent / Sparks | Grating-pit steam rising from below `kRoughDrop` |
| `0x49` | Omnitopia | Junkyard (Landing spot) | `0` → `CLOSED`* | `OMNITOPIA_STATION` | **Steam / Arc Sparks** | Flagship showcase (`cmp-10`): coolant steam, mini arcs |
| `0x4A` | Omnitopia | Final Boss Room | `0` → `CLOSED` | `OMNITOPIA_STATION` | Electrical Fault | High-energy arc sparks & reactor haze |
| `0x4B` | Antiqua | Oglin cave | `0` → `CLOSED` | `CAVE_RUIN` | Darkness / Dust | Respects BG1 subtractive lantern veil — dust in light cone |
| `0x4C` | Antiqua | Nobilia, Fountain & statues | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / **Coastal Rain** | Flagship showcase (`cmp-05`): water ripples, wet stone |
| `0x4D` | Antiqua | Nobilia, Inside palace | `0` → **`SEMI_OPEN`*** | `GOTHIC_INT` | Cozy Shelter | **Audit fix:** open colonnade arches carry storm tint inside |
| `0x4E` | Gothica | Ivor Tower, west alley (market) | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Overcast / Storm / Snow* | Rain splashes along narrow alley, optional snow |
| `0x4F` | Antiqua | East of Crustacia | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Breeze / Rain | Shoreline wave ripples, wet rock |
| `0x50` | Prehistoria | Sky above Volcano | `1` → `CUTSCENE_SKY` | `VOLCANO` | Cutscene Sky | Flat drifting ash & thermal glow (no 3D floor) |
| `0x51` | Prehistoria | Village Huts & Blimp's Hut | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Multi-hut template; window beams follow outdoor weather |
| `0x52` | Prehistoria | Top of Volcano | `1` → `OPEN_SKY` | `VOLCANO` | Ash / Mist / Gale | Complements HDMA heat-ripple & drifting sky bands |
| `0x53` | Antiqua | Act 2 Start Cutscene | `1` → `CUTSCENE_SKY` | `COASTAL_OASIS` | Cutscene Sky | Soft spray mist on rushing river (`kRoughPicture`) |
| `0x54` | Omnitopia | Shops | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal | Clean interior air, subtle light-cone dust |
| `0x55` | Antiqua | 'mids bottom level (Dog start) | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Haze | Ancient sand/dust motes |
| `0x56` | Antiqua | 'mids top level (Boy start) | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Haze | Same as `0x55` |
| `0x57` | Antiqua | 'mids basement level (Tiny) | `0` → `CLOSED` | `CAVE_RUIN` | Dust / Haze | Deeper damp basement fog |
| `0x58` | Antiqua | 'mids boss room (Rimsala) | `0` → `CLOSED` | `CAVE_RUIN` | Boss Haze | Swirling sand-dust motes |
| `0x59` | Prehistoria | Quick sand desert | `1` → `OPEN_SKY` | `DESERT` | Heat / Dusty / Sandstorm | Canyon sand veils over 3-tier rock terraces |
| `0x5A` | Prehistoria | Acid rain guy | `1` → `OPEN_SKY` | `SWAMP` | Acid Drizzle / Mist | Green-tinted rain over river ledge & water ripples |
| `0x5B` | Prehistoria | East jungle | `1` → `OPEN_SKY` | `JUNGLE` | God Rays / Monsoon | Canopy shafts & cliff rain occlusion |
| `0x5C` | Prehistoria | Raptors | `1` → `OPEN_SKY` | `JUNGLE` | God Rays / Monsoon | Warm clearing shafts, drifting pollen |
| `0x5D` | Gothica | Ebon Keep Courtyard | `1` → `OPEN_SKY`* | `GOTHIC_EXT` | Overcast / Storm / Snow* | **Audit confirmed:** open cobblestone courtyard, tree cover |
| `0x5E` | Gothica | Ebon Keep Front Room (Verm) | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Subtle indoor dust & muffled rain |
| `0x5F` | Gothica | Ebon Keep Verm side rooms | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Same as `0x5E` |
| `0x60` | Gothica | Ebon Keep Storage Room | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Same as `0x5E` |
| `0x61` | Intro | Opening - Scrolling over Machine | `0` → `CUTSCENE_SKY` | `OMNITOPIA_STATION` | Cutscene Sky | Subtle electrical glow/sparks (`kRoughPicture`) |
| `0x62` | Gothica | Ivor Tower, west square | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Overcast / Storm / Snow* | Rain splashes on square, optional snow drifts |
| `0x63` | Gothica | Ivor Tower, inside trailers | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Muffled storm audio, warm interior contrast |
| `0x64` | Antiqua | Cave entrance under 'mids | `0` → `CLOSED` | `CAVE_RUIN` | Entrance Mist | Cool damp cave mouth transitioning to desert |
| `0x65` | Prehistoria | Swamp (main area) | `1` → `OPEN_SKY` | `SWAMP` | **Bog Mist / Fireflies** | Flagship showcase (`cmp-03`): height-layered mist & drizzle |
| `0x66` | Prehistoria | West of swamp | `1` → `OPEN_SKY` | `SWAMP` | Bog Mist / Drizzle | Low swamp mist over bog transition |
| `0x67` | Prehistoria | Bugmuck exterior | `1` → `OPEN_SKY` | `SWAMP` | Heavy Mist / Ash | Thick murky haze over tar pits & giant bug |
| `0x68` | Antiqua | Crustacia exterior | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Clear / Breeze / Rain | Sea-spray mist, bay raindrop ripples |
| `0x69` | Prehistoria | Volcano path | `1` → `OPEN_SKY` | `VOLCANO` | Ashfall / Overcast | Rising warm embers higher up, volcanic ash |
| `0x6A` | Antiqua | Act 2 Cutscene - waterfall | `1` → `CUTSCENE_SKY` | `COASTAL_OASIS` | Cutscene Sky | Vertical spray mist & speed streaks (`kRoughPicture`) |
| `0x6B` | Antiqua | Waterfall | `1` → `OPEN_SKY` | `COASTAL_OASIS` | Spray Mist / Rain | Dense mist rising at waterfall base, strong ripples |
| `0x6C` | Gothica | SE of Ivor Tower (Well) | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Fog / Storm / Snow* | Mist around well rim, rain ripples inside |
| `0x6D` | Antiqua | Aquagoth Room | `0` → `CLOSED` | `CAVE_RUIN` | Waterfall Mist | Heavy damp cavern spray behind grating |
| `0x6E` | Gothica | Ivor Tower Hall | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Tall hall dust motes, torchlight warmth |
| `0x6F` | Gothica | Ivor Tower Dining Room | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Tall windows carry storm/lightning tint |
| `0x70` | Gothica | Ivor Tower Exterior Bridges | `1` → `OPEN_SKY`* | `GOTHIC_EXT` | Wind / Storm / Snow* | **Audit confirmed:** exposed ramparts, strong wind gusts |
| `0x71` | Gothica | Ivor Tower East Room + Kitchen | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Hearth smoke/warmth, muffled exterior storm |
| `0x72` | Gothica | Ivor Tower East Upper Floor | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Same as `0x6E` |
| `0x73` | Gothica | Ivor Tower Dog Maze Underground | `0` → `CLOSED` | `CAVE_RUIN` | Deep Dust / Mist | Low underground fog & dampness |
| `0x74` | Gothica | Keep & Tower dungeon + pipe room | `0` → `CLOSED` | `CAVE_RUIN` | Moisture / Fog | Drips, dim dungeon haze |
| `0x75` | Gothica | Ivor Tower Stairwell to dungeon | `0` → `CLOSED` | `CAVE_RUIN` | Cold Draft Mist | Mist pouring down stairwell shaft (`kRoughDrop`) |
| `0x76` | Gothica | South of Ivor Tower (Gate) | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Overcast / Storm / Snow* | Wet cobblestones, gatehouse lightning rims |
| `0x77` | Gothica | Ivor Tower Puppet / Mungola | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Theatre spotlight dust motes |
| `0x78` | Gothica | Ivor Tower Queen's Room | `0` → `SEMI_OPEN` | `GOTHIC_INT` | Cozy Shelter | Tall windows (`kRoughTall=160`) carry storm glow |
| `0x79` | Gothica | Ivor Tower Sewers | `0` → `CLOSED` | `CAVE_RUIN` | Moisture / Fog | Same as `0x12` |
| `0x7A` | Gothica | Ivor Tower Sewers Exterior | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Fog / Storm / Snow* | Heavy landing-spot storm & sewer mist |
| `0x7B` | Gothica | Keep & Tower Ext Bottom Half | `1` → `OPEN_SKY` | `GOTHIC_EXT` | **Storm / Optional Snow*** | Flagship showcase (`cmp-07`): gargoyle rims & snow option |
| `0x7C` | Gothica | Keep & Tower Ext Top Half | `1` → `OPEN_SKY` | `GOTHIC_EXT` | Storm / Optional Snow* | High courtyard wind, wet stone / snow drifts |
| `0x7D` | Gothica | Keep & Tower Interior | `0` → `CLOSED` | `GOTHIC_INT` | Cozy Shelter | Torch dust motes & warm bounce |
| `0x7E` | Omnitopia | Jail | `0` → `CLOSED` | `OMNITOPIA_STATION` | Nominal | Cold cell haze, faint forcefield hum |

*\*`Snow` in Gothica exterior rooms is gated behind an optional Seasons/Snow toggle (default off or winter-only) so the vanilla medieval-autumn palette remains intact unless requested.*

**Totals:** 127 / 127 maps accounted for (`0x00`–`0x7E`), 14 biomes, 5 concrete `kOpenSky` updates verified visually (`0x1A`, `0x36`, `0x39`, `0x44`, `0x4D`).

---

## 6. Architecture, Performance Budget and Phased Roadmap

### 6.1 Module layout (`src/soe_maps3d_weather.h/.c`)

Keep weather strictly presentation-only (writes zero guest state, preserves replay 01 determinism):

```c
typedef enum M3dSkyExposure {
    kSkyClosed, kSkySemiOpen, kSkyOpen, kSkyCutscene
} M3dSkyExposure;

typedef enum M3dWeatherKind {
    kWeatherClear, kWeatherMist, kWeatherOvercast, kWeatherDrizzle,
    kWeatherRain, kWeatherStorm, kWeatherSnow, kWeatherSandstorm,
    kWeatherAsh, kWeatherSteam
} M3dWeatherKind;

typedef struct M3dWeatherState {
    M3dWeatherKind kind, next_kind;
    float intensity;        /* 0..1 smoothed across front transitions */
    float lightning;        /* 0..1 sharp strike spike with exponential decay */
    float wind_x, wind_z;   /* shared with rain slant, snow drift & smoke plumes */
    float wetness;          /* 0..1 ramps up in rain, dries slowly after */
    float front_timer;      /* seconds remaining before next weather front */
    uint32_t seed;          /* seeded from host clock or deterministic test seed */
} M3dWeatherState;
```

### 6.2 Integration points (minimal edits to existing files)

1. **`src/soe_maps3d_world.c`:** Replace the 1-bit `kOpenSky[4]` array with a 127-entry `kRoomEnv[127]` table
   (`M3dSkyExposure` + biome ID). Keep `w->outdoors = (exposure == kSkyOpen)` so existing shadow/wall heuristics stay
   consistent while fixing `0x1A`, `0x36`, `0x39`, `0x44`, and `0x4D`.
2. **`src/soe_maps3d_light.c`:**
   - Apply RGB ambient tint and overcast `l.sun` attenuation from `M3dWeatherState`, preserving warm emitters
     (`kLightFlame`, `kLightLiquid`, `M3dLavaGlow`, `M3dWorldShines`).
   - Add a **directional lightning pass** using the existing `M3dWorld.top` heights with bilinear interpolation
     (smoothed across a wide kernel so `4×4` node edges never show as blocks).
   - Add **canopy god rays** reusing `Beam()` math when `w->cover` opens diagonally toward the sun.
   - Tint `kLightWindow` beams cool slate-blue during outdoor storms (`SEMI_OPEN` shelter contrast).
   - Modulate water/stone specular intensity by `wetness`.
3. **`src/soe_maps3d_water.c`:** When `intensity > 0.1` and `kWeatherDrizzle..kWeatherStorm`, inject a small pool of
   randomized `M3dWaterTouch()` impulses on exposed `kWater` pixels each frame (rate scaled by `intensity`).
4. **`src/soe_maps3d_smoke.c`:** Read `wind_x` from `M3dWeatherState` instead of local `Wander()` so rain slant, falling
   ash, and fire-pit smoke always blow in the same direction.
5. **`src/soe_maps3d.c` (`SoeMaps3dEndFrame`):** Call `M3dWeatherStep()` before `LightUp()`, then `M3dWeatherDraw()`
   alongside `DrawSmoke()` — strictly **before** `KeepWindows()` so portraits, HP bars, dialogue boxes, and ring menus
   stay 100% untouched.

### 6.3 Performance budget (Apple Silicon fanless, 3× widescreen, 16.6 ms target)

Current 3D maps cost **4–16 ms/frame** at 3× widescreen ([checks](../mods/maps3d.md)). To stay comfortably inside the
60 fps budget:

| Pass | Resolution | Est. CPU Cost (4 threads) | Key Optimization |
|---|---|---|---|
| Front state machine & wind | scalar | < 0.01 ms | Runs once per frame |
| Color grade + lightning crest | 1× game (`256×224`..`342×224`) | 0.2–0.4 ms | Folded straight into `LightUp()`'s existing `Gather()` / `Apply()` bands |
| Height-aware fog & god rays | 1× game (bilinear upsample) | 0.4–0.7 ms | Precompute low-res `64×56` FBM noise tile, scroll by wind |
| Raindrop water impulses | sparse (`1–6`/frame) | < 0.05 ms | Reuses existing `M3dWaterTouch` wave grid |
| Depth/canopy-tested particles | 3× window (sparse line/dot blits) | 0.3–0.6 ms | Fixed pool (≤ 400 drops/flakes/embers), no heap allocations |
| **Total added CPU cost** | | **~0.9–1.8 ms** | **Stays inside 60 fps**; optional GPU shader path (`render_hd_surface`) drops it near 0 ms |

### 6.4 Mod options & accessibility

Add under the existing [3D maps](../mods/maps3d.md) mod manifest (`soe.enhancement.maps3d`):

- **Weather (`weather`):** `Off`, `Subtle`, **`Dynamic`** (default), `Dramatic`
- **Lightning flashes (`lightning`):** `on` / `off` (accessibility option; swaps sharp spikes for gentle overcast shimmer)
- **Seasonal snow (`seasons`):** `off` (default) / `winter` (enables snowstorms in `GOTHIC_EXT` rooms)
- **Weather audio (`weather_audio`):** `off` (default until Option A/B lands) / `on` (interior-muffled rain/wind/thunder)
- **3D debugging hotkey:** Key `5` cycles weather states live (`Clear → Mist → Rain → Storm → Snow/Sand → Auto`)

### 6.5 Phased implementation roadmap

1. **Phase 1 — Foundation & `kOpenSky` fix:** Add `src/soe_maps3d_weather.h/.c`, replace `kOpenSky[4]` with the
   127-entry `kRoomEnv[]` table (fixing `0x1A`, `0x36`, `0x39`, `0x44`, `0x4D`), wire persistent rolling weather state
   and mod options, add debug key `5`.
2. **Phase 2 — Lighting & surface response:** RGB mood grading with warm-emitter preservation, bilinear directional
   lightning, canopy god rays, `SEMI_OPEN` stormy window beams, raindrop impulses in `soe_maps3d_water.c`, wet stone
   speculars.
3. **Phase 3 — Particles & height-aware fog:** Canopy-occluded rain + splashes, 3-depth snow, ochre sandstorm streaks,
   height-layered swamp mist + fireflies, volcanic embers/ash + lava heat shimmer, Omnitopia greenhouse spores & junkyard
   steam/arcs. Share wind vector with `soe_maps3d_smoke.c`.
4. **Phase 4 — Audio & GPU fast path:** Implement interior-muffled ambient weather audio (Option A secondary SDL stream
   or Option B upstream `snesrecomp` `mix_audio` hook). Migrate fog, lighting, god rays, and particle passes to the GPU
   path (`render_hd_surface` / `present_hd`) alongside the shader plan in [light.md](../renderer/light.md).
