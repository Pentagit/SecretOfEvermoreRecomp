/*
 * 3D maps: the mod itself (docs/mods/maps3d.md): when it draws, what it reads, and how the picture is put together.
 *
 *   room       a room with a profile (soe_maps3d_profiles.c) becomes a model, built again whenever a cell of its grid
 *              changes (an opened gourd). Its textures are painted every frame from VRAM and CGRAM: animation and fades
 *              follow by themselves. Every other room gets a shape by a general rule (soe_maps3d_world.c).
 *   camera     the game's scroll, never turned; it only gets depth (option Depth)
 *   characters stay the game's flat sprites. Which of their dots show is the PPU's rule (OAM order, priorities), so
 *              whatever hid a character in the game still hides them; each dot stands above its owner's feet.
 *   light      flames, lava, shots and spells are found and followed here, the rays are in soe_maps3d_light.c
 *   windows    BG3 (HUD, dialogue) and sprites without an owner stay where the game put them
 *
 * The field gets the picture at the game's resolution (dumps, screenshots, the other mods draw on it); the window gets it
 * sharper, through the host's present_frame, with whatever the other mods drew since on top.
 *
 * Anything else (menus with other modes, Mode 7, a room being loaded, a room that does not look as its profile says) is left
 * as the game draws it. Test overrides: SOE_MAPS3D=0|1, SOE_MAPS3D_DEPTH=2d|subtle|normal|strong (2d, or flat: the game's own
 * projection: with SOE_MAPS3D_LIGHT=off it must equal the vanilla picture), SOE_MAPS3D_LIGHT=off|soft|dramatic,
 * SOE_MAPS3D_DEBUG=1 (the keys), SOE_MAPS3D_VIEW=game|grid|shape|bones, SOE_MAPS3D_LAMPS=on, SOE_MAPS3D_KEYS=<frame>:<key>,...,
 * SOE_MAPS3D_WEATHER, _SUN, _THUNDER and so on: one for each option of the weather and the air (Wish), SOE_MAPS3D_SEED=<n> the same weather each time,
 * SOE_MAPS3D_ROOMS=every|handmade, SOE_MAPS3D_SCALE=1..4 (dots per game pixel), SOE_MAPS3D_LOG=1|2,
 * SOE_MAPS3D_SHOT=<dir> with SOE_MAPS3D_SHOT_FRAMES=<n,n,...>: <n>-{game,field,window,present}-<width>.bgrx.
 */
#include "soe_maps3d.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common_rtl.h"
#include "desktop/sdl_compat.h"
#include "mod_runtime.h"
#include "snes/ppu.h"
#include "snes_osd.h"
#include "soe_debug_overlay.h"
#include "soe_hud.h"
#include "soe_maps3d_lava.h"
#include "soe_maps3d_light.h"
#include "soe_maps3d_beam.h"
#include "soe_maps3d_bones.h"
#include "soe_maps3d_smoke.h"
#include "soe_maps3d_model.h"
#include "soe_maps3d_water.h"
#include "soe_maps3d_weather.h"
#include "soe_maps3d_world.h"

#define kModPackage "soe.enhancement.maps3d"
#define kModFeature "maps3d"

enum {
    kLines = 224, kMaxScale = 4, kSharpScale = 3,
    kRoomId = 0x0ADB, kCellsW = 0x08EE, kScrollBg1H = 0x010E, kScrollBg1V = 0x0110, kScrollBg2H = 0x0112, kScrollBg2V = 0x0114,
    kRestedFlash = 0x0B4D, kWeapon = 0x235F,
    kIrqHook = 0x012B, kBandIrq = 0x9C3B, kBands = 0x1518, kBandScrolls = 0x0C,
    kAwakeHead = 0x3DDF, kSlotFirst = 0x3DE5, kSlotEnd = 0x4FE5, kBoy = 0x4E89, kDog = 0x4F37,
    kProjectiles = 0x6387, kProjectileCount = 8, kProjectileStride = 44,
    kShotSpells = 0x3564, kShotSpellStride = 0x76, kPlaySpells = 0x3364, kPlaySpellStride = 0x40, kSpellSlots = 8, kOpenRing = 0x95,
    kBoyPortrait = 0x080, kDogPortrait = 0x082,
    kMaxOwners = 48, kRetryFrames = 30,
};

/* ---- options ---------------------------------------------------------------------------------- */

static struct { int on, debug; } s_mod;
/* What the keys of the debugging feature chose; -1: nothing yet, the options hold. */
static struct { int view, lamps, light, flat, weather, sun; unsigned keys; } s_debug = { -1, -1, -1, -1, -1, -1, 0 };

static void ModActivate(void) { s_mod.on = 1; }
static void DebugActivate(void) { s_mod.debug = 1; }
static void ModReset(void)
{
    s_mod.on = s_mod.debug = 0;
    s_debug.view = s_debug.lamps = s_debug.light = s_debug.flat = s_debug.weather = s_debug.sun = -1;
}

SNES_MOD_CONSTRUCTOR(soe_register_maps3d_plugin)
{
    (void)snes_mod_register_reset_callback(ModReset);
    (void)snes_mod_register_presentation_plugin("soe.maps3d", ModActivate);
    (void)snes_mod_register_presentation_plugin("soe.maps3d.debug", DebugActivate);
}

static int Enabled(void)
{
    const char *v = getenv("SOE_MAPS3D");
    if (v && *v) return atoi(v) != 0;
    return s_mod.on || snes_mod_runtime_feature_enabled_c(kModPackage, kModFeature);
}

static const char *Option(const char *id, const char *env, char *buffer, size_t size)
{
    const char *v = env ? getenv(env) : NULL;
    if (v && *v) return v;
    return snes_mod_runtime_feature_option_value_c(kModPackage, kModFeature, id, buffer, size) ? buffer : "";
}

/* Map pixels from the camera to the middle of the screen: nearer means more depth. 0 is the game's projection. */
static float Distance(void)
{
    char b[16];
    if (s_debug.flat == 1) return 0;
    const char *v = Option("depth", "SOE_MAPS3D_DEPTH", b, sizeof b);
    return !strcmp(v, "flat") || !strcmp(v, "2d") ? 0 : !strcmp(v, "subtle") ? 1000 : !strcmp(v, "strong") ? 400 : 600;
}

typedef enum { kLightOff, kLightSoft, kLightDramatic } LightStyle;

static LightStyle Light(void)
{
    char b[16];
    if (s_debug.light >= 0) return (LightStyle)s_debug.light;
    const char *v = Option("light", "SOE_MAPS3D_LIGHT", b, sizeof b);
    return !strcmp(v, "off") || !strcmp(v, "0") ? kLightOff : !strcmp(v, "dramatic") ? kLightDramatic : kLightSoft;
}

/* Rooms nobody made a profile for, by the general rule (soe_maps3d_world.c). */
static int EveryRoom(void)
{
    char b[16];
    return strcmp(Option("rooms", "SOE_MAPS3D_ROOMS", b, sizeof b), "handmade") != 0;
}

/* Known water gets waves (soe_maps3d_water.c); off keeps the game's still tiles. */
static int Water(void)
{
    char b[16];
    const char *v = Option("water", "SOE_MAPS3D_WATER", b, sizeof b);
    return strcmp(v, "false") != 0 && strcmp(v, "0") != 0;
}

/* Fires smoke (soe_maps3d_smoke.c). */
static int Smoke(void)
{
    char b[16];
    const char *v = Option("smoke", "SOE_MAPS3D_SMOKE", b, sizeof b);
    return strcmp(v, "false") != 0 && strcmp(v, "0") != 0;
}

/* The drawing's own form for the light (soe_maps3d_relief.c). */
static int Relief(void)
{
    char b[16];
    const char *v = Option("relief", "SOE_MAPS3D_RELIEF", b, sizeof b);
    return strcmp(v, "false") != 0 && strcmp(v, "0") != 0;
}

/* Which of the words an option has; the first one where it has none of them. */
static int Choice(const char *id, const char *env, const char *const *word, int words, int otherwise)
{
    char b[16];
    const char *v = Option(id, env, b, sizeof b);
    for (int i = 0; i < words; i++) if (word[i] && !strcmp(v, word[i])) return i;
    return otherwise;
}

static int Yes(const char *id, const char *env)
{
    char b[16];
    const char *v = Option(id, env, b, sizeof b);
    return strcmp(v, "false") != 0 && strcmp(v, "0") != 0 && strcmp(v, "off") != 0;
}

/* The weather and the air the player wants (soe_maps3d_weather.c). Asked for twice a second: it is a long list. */
static const M3dWish *Wish(void)
{
    static const char *const kWeather[kWeathers] = { "off", "changing", "clear", "cloudy", "rain", "storm", "snow" }, *const kSun[kSuns] = { "drawn", "day", "morning", "noon", "evening", "night" },
                      *const kThunder[] = { "off", "gentle", "full" }, *const kSand[] = { "off", "sometimes", "always" };
    static M3dWish wish;
    static int wait;
    if (--wait <= 0) {
        wait = 30;
        wish = (M3dWish){
            .weather = (M3dWeatherKind)Choice("weather", "SOE_MAPS3D_WEATHER", kWeather, kWeathers, kWeatherChanging), .sun = (M3dSunKind)Choice("sun", "SOE_MAPS3D_SUN", kSun, kSuns, kSunDrawn),
            .thunder = Choice("thunder", "SOE_MAPS3D_THUNDER", kThunder, 3, kThunderGentle), .sandstorm = Choice("sandstorm", "SOE_MAPS3D_SANDSTORM", kSand, 3, kSandAtTimes),
            .clouds = Yes("clouds", "SOE_MAPS3D_CLOUDS"), .rain = Yes("rain", "SOE_MAPS3D_RAIN"), .snow = Yes("snow", "SOE_MAPS3D_SNOW"),
            .fog = Yes("fog", "SOE_MAPS3D_FOG"), .swamp = Yes("swamp", "SOE_MAPS3D_SWAMP"), .bog = Yes("bog", "SOE_MAPS3D_BOG"), .beams = Yes("godrays", "SOE_MAPS3D_GODRAYS"),
            .fireflies = Yes("fireflies", "SOE_MAPS3D_FIREFLIES"), .ants = Yes("ants", "SOE_MAPS3D_ANTS"), .insects = Yes("insects", "SOE_MAPS3D_INSECTS"),
            .machines = Yes("machines", "SOE_MAPS3D_MACHINES"), .sand = Yes("sand", "SOE_MAPS3D_SAND"),
        };
    }
    if (s_debug.weather >= 0) wish.weather = (M3dWeatherKind)s_debug.weather;
    if (s_debug.sun >= 0) wish.sun = (M3dSunKind)s_debug.sun;
    return &wish;
}

/* ---- debugging: keys while playing ------------------------------------------------------------ */

static int Debugging(void)
{
    const char *v = getenv("SOE_MAPS3D_DEBUG");
    if (v && *v) return atoi(v) != 0;
    return s_mod.debug || snes_mod_runtime_feature_enabled_c(kModPackage, "debug");
}

static const char *DebugOption(const char *id, const char *env, char *buffer, size_t size)
{
    const char *v = getenv(env);
    if (v && *v) return v;
    return Debugging() && snes_mod_runtime_feature_option_value_c(kModPackage, "debug", id, buffer, size) ? buffer : "";
}

/* The room by what each surface is taken for: kM3dArt, lines over the art, filled, or its bones alone. Shows where the general rule is wrong. */
static int View(void)
{
    char b[16];
    if (s_debug.view >= 0) return s_debug.view;
    const char *v = DebugOption("view", "SOE_MAPS3D_VIEW", b, sizeof b);
    return !strcmp(v, "bones") ? kM3dBones : !strcmp(v, "shape") ? kM3dShape : !strcmp(v, "grid") ? kM3dGrid : kM3dArt;
}

/* The Boy and the Dog carry lamps. */
static int Lamps(void)
{
    char b[16];
    if (s_debug.lamps >= 0) return s_debug.lamps;
    const char *v = DebugOption("lamps", "SOE_MAPS3D_LAMPS", b, sizeof b);
    return !strcmp(v, "on") || !strcmp(v, "1");
}

/* Keys 1 to 6. SOE_MAPS3D_KEYS=<frame>:<key>,... presses them in a run without a keyboard. */
static unsigned KeysDown(unsigned number)
{
    static const int kKeys[6] = { SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4, SDL_SCANCODE_5, SDL_SCANCODE_6 };
    const uint8_t *keyboard = snesrecomp_sdl_get_keyboard_state();
    unsigned keys = 0;
    if (keyboard && (!SoeDebugOn() || keyboard[SDL_SCANCODE_LSHIFT] || keyboard[SDL_SCANCODE_RSHIFT]))
        for (int i = 0; i < 6; i++) keys |= keyboard[kKeys[i]] ? 1u << i : 0;
    for (const char *p = getenv("SOE_MAPS3D_KEYS"); p && *p; p = strchr(p, ',') ? strchr(p, ',') + 1 : NULL) {
        unsigned frame, key;
        if (sscanf(p, "%u:%u", &frame, &key) == 2 && frame == number && key >= 1 && key <= 6) keys |= 1u << (key - 1);
    }
    return keys;
}

static void DebugKeys(unsigned number)
{
    if (!Enabled() || !Debugging()) return;
    const unsigned keys = KeysDown(number), pressed = keys & ~s_debug.keys;
    s_debug.keys = keys;
    if (pressed & 1) {
        static const char *const kSay[kM3dViews] = { "3D grid: off", "3D grid: lines", "3D grid: surfaces", "3D grid: skeleton" };
        s_debug.view = (View() + 1) % kM3dViews;
        snes_osd_push(kSay[s_debug.view], 0);
    }
    if (pressed & 2) {
        s_debug.lamps = !Lamps();
        snes_osd_push(s_debug.lamps ? "Boy and Dog glow: on" : "Boy and Dog glow: off", 0);
    }
    if (pressed & 4) {
        static const char *const kSay[3] = { "Light: off", "Light: soft", "Light: dramatic" };
        s_debug.light = (Light() + 1) % 3;
        snes_osd_push(kSay[s_debug.light], 0);
    }
    if (pressed & 8) {
        s_debug.flat = s_debug.flat != 1;
        snes_osd_push(s_debug.flat ? "Rooms: flat" : "Rooms: 3D", 0);
    }
    if (pressed & 16) {
        static const char *const kSay[kWeathers] = { "Weather: off", "Weather: changing", "Weather: clear", "Weather: cloudy", "Weather: rain", "Weather: storm", "Weather: snow" };
        s_debug.weather = ((int)Wish()->weather + 1) % kWeathers;
        snes_osd_push(kSay[s_debug.weather], 0);
    }
    if (pressed & 32) {
        static const char *const kSay[kSuns] = { "Sun: as drawn", "Sun: a day passes", "Sun: morning", "Sun: noon", "Sun: evening", "Sun: night" };
        s_debug.sun = ((int)Wish()->sun + 1) % kSuns;
        snes_osd_push(kSay[s_debug.sun], 0);
    }
}

/* ---- what this frame is drawn with ------------------------------------------------------------ */

/* Someone who has sprites: feet and height in room pixels, the sprite records of the body and the shadow. */
typedef struct Owner { int16_t x, y, z; uint32_t body, shadow; int shot, plane, stand_in; } Owner;
/* shot: projectile slot + 1; plane: the collision plane it is on, -1 none; stand_in: nobody, a script plays an effect on it */
typedef struct Owners { int count; Owner o[kMaxOwners]; } Owners;

static struct {
    int ready, room, scroll_x, scroll_y;
    int veil, veil_x, veil_y;    /* BG1 is darkness over the picture, scrolled by this much */
    int shift_x, shift_y;             /* BG1's scroll less BG2's */
    int bands;                        /* where the room changes both down the screen: from which line of the field on, how far ahead */
    struct { int line, shift[2]; } band[kM3dMaxBands];
    uint8_t obsel, main;
    uint16_t bg3_map, bg3_tiles, bg3_h, bg3_v;
    uint32_t tiles1, tiles2;
    uint16_t vram[0x8000], cgram[0x100], oam[0x100];
    uint8_t high[0x20], brightness[32];
    M3dColours colours;
    Owners owners;
} s_now;

static Owners s_next_owners;      /* read now, in the picture one frame later (soe_ws_sprites.c, Timing) */
static int s_lightable;           /* the heights that stop rays are this room's */
static int s_scale = 1, s_frame_w = 256, s_frame_ok;

static M3dScene s_scene;
static M3dModel s_model;
static M3dWorld s_world = { .room = -1 };
static M3dModel s_world_model;
static const M3dModel *s_shown;   /* the model this frame draws */
static uint32_t s_back;           /* what surrounds it */
static uint8_t *s_id;             /* per dot what it belongs to (soe_maps3d_light.h) */
static struct { int room, built, wait; uint32_t hash; } s_built = { -1, 0, 0, 0 };
static uint32_t *s_pictures;      /* BG1, BG2, the room without furniture */
static size_t s_picture_size;
static uint32_t *s_window, *s_present;   /* the picture at the window's resolution; with the other mods' drawing */
static float *s_depth;
static size_t s_window_size;
static int s_drawn, s_drawn_w, s_drawn_scale;
static unsigned s_drawn_number;
static uint32_t s_after[kPpuMaxFrameWidth * kLines];      /* the field as this mod left it */

static uint16_t W(uint32_t a) { return (uint16_t)(g_ram[a] | g_ram[a + 1] << 8); }

/* The register is 10 bits; the shadow supplies the rest (soe_widescreen.c DrawnScroll). */
static int DrawnScroll(uint16_t reg, uint16_t shadow)
{
    return (int16_t)shadow + (int)((reg - shadow + 512) & 1023) - 512;
}

static uint32_t Long(uint32_t a) { return W(a) | (uint32_t)g_ram[a + 2] << 16; }

/* An entity: +$06 body, +$09 shadow (24-bit), +$18 its collision plane (bits 4 and 5), +$1A/+$1C x, y, +$1E height in 1/16 pixels,
 * +$60 its character record in bank $8E. */
enum { kStandInRecord = 0xB678 + 25 * 74 };   /* the character without a body: teleporters, sparks */
static void AddEntity(Owners *o, uint32_t e)
{
    if (o->count >= kMaxOwners) return;
    o->o[o->count++] = (Owner){ (int16_t)W(e + 0x1A), (int16_t)W(e + 0x1C), (int16_t)((int16_t)W(e + 0x1E) >> 4), Long(e + 0x06), Long(e + 0x09), 0, W(e + 0x18) >> 4 & 3,
                                W(e + 0x60) == kStandInRecord };
}

static void ReadOwners(Owners *o)
{
    o->count = 0;
    AddEntity(o, kBoy);
    AddEntity(o, kDog);
    uint16_t e = W(kAwakeHead);
    for (int guard = 0; guard < 40 && e >= kSlotFirst && e < kSlotEnd; guard++, e = W(e + 0x5Eu))
        if (e != kBoy && e != kDog) AddEntity(o, e);
    int shot = 1;
    for (uint32_t p = kProjectiles; p < kProjectiles + kProjectileCount * kProjectileStride; p += kProjectileStride, shot++)
        if (W(p + 0x10) && o->count < kMaxOwners)
            o->o[o->count++] = (Owner){ (int16_t)((int16_t)W(p + 0x14) >> 4), (int16_t)((int16_t)W(p + 0x16) >> 4),
                                        (int16_t)((int16_t)W(p + 0x18) >> 4), Long(p + 0x06), 0, shot, -1, 0 };
}

void SoeMaps3dPrepareFrame(int drawable_h, int frame_w, int frame_h)
{
    char b[16];
    const char *env = getenv("SOE_MAPS3D_SCALE");
    s_frame_ok = frame_h == kLines && frame_w >= 256 && frame_w <= kPpuMaxFrameWidth;
    s_frame_w = frame_w;
    if (env && *env) s_scale = atoi(env);
    else if (!strcmp(Option("sharpness", NULL, b, sizeof b), "game")) s_scale = 1;
    else s_scale = (drawable_h + kLines - 1) / kLines < kSharpScale ? (drawable_h + kLines - 1) / kLines : kSharpScale;
    if (s_scale < 1) s_scale = 1;
    if (s_scale > kMaxScale) s_scale = kMaxScale;
}

/* A room may change its scroll at fixed lines, by an interrupt ($90:9C3B): the volcano's peaks stand still while the clouds
 * above and the mist below them drift. The registers then hold the last band's value until the first interrupt, so they say nothing
 * here: the list for the coming frame does (lines, then BG1's scroll for each, then BG2's; the first
 * line only starts it, with the camera's scroll). */
static void ReadBands(void)
{
    s_now.bands = 0;
    if (W(kIrqHook) != kBandIrq || g_ram[kIrqHook + 2] != 0x90) return;
    const uint32_t list = W(kBands);
    s_now.scroll_x = (int16_t)W(kScrollBg2H), s_now.scroll_y = (int16_t)W(kScrollBg2V) + 1;
    s_now.shift_x = (int16_t)W(kScrollBg1H) - s_now.scroll_x, s_now.shift_y = (int16_t)W(kScrollBg1V) + 1 - s_now.scroll_y;
    for (uint32_t i = 0; i < kM3dMaxBands && !(W(list + 2 * i) & 0x8000); i++) {
        s_now.band[i].line = W(list + 2 * i) & 0xFF;
        for (uint32_t k = 0; k < 2; k++) s_now.band[i].shift[k] = !i ? 0 : ((W(list + kBandScrolls * (k + 1) + 2 * i) - s_now.scroll_x + 512) & 1023) - 512;
        s_now.bands++;
    }
}

/* The dark cave 0x4B: BG1 is no part of the room but darkness with a hole round the Boy. Only the sub screen shows it, to be taken
 * away from the ground. */
static int IsVeil(void)
{
    return (g_ppu->screenEnabled[0] & 3) == 2 && (g_ppu->screenEnabled[1] & 1) && (g_ppu->cgadsub & 0x82) == 0x82;
}

void SoeMaps3dBeginFrame(void)
{
    s_now.ready = 0;
    s_drawn = 0;
    if (!g_ppu || !Enabled()) return;
    s_now.owners = s_next_owners;
    ReadOwners(&s_next_owners);
    /* The field's own mode: BG1 and BG2 with 16x16 tiles, BG3 on top, the maps where the engine keeps them. */
    if (!s_frame_ok || (g_ppu->inidisp & 0x80) || g_ppu->bgmode != 0x39 || g_ppu->bgXsc[0] != 0x00 || g_ppu->bgXsc[1] != 0x04 ||
        ((g_ppu->screenEnabled[0] & 3) != 3 && !IsVeil()) || (!M3dProfileOf(W(kRoomId)) && !EveryRoom())) return;
    s_now.room = W(kRoomId);
    s_now.veil = IsVeil(), s_now.veil_x = g_ppu->hScroll[0], s_now.veil_y = g_ppu->vScroll[0] + 1;
    s_now.scroll_x = DrawnScroll(g_ppu->hScroll[1], W(kScrollBg2H));
    s_now.scroll_y = DrawnScroll(g_ppu->vScroll[1], W(kScrollBg2V)) + 1;      /* line 0 of the field is scanline 1 */
    s_now.shift_x = DrawnScroll(g_ppu->hScroll[0], W(kScrollBg1H)) - s_now.scroll_x;
    s_now.shift_y = DrawnScroll(g_ppu->vScroll[0], W(kScrollBg1V)) + 1 - s_now.scroll_y;
    ReadBands();
    s_now.main = g_ppu->screenEnabled[0];
    s_now.obsel = g_ppu->obsel;
    s_now.bg3_map = PPU_bgTilemapAdr(g_ppu, 2);
    s_now.bg3_tiles = (uint16_t)PPU_bgTileAdr(g_ppu, 2);
    s_now.bg3_h = g_ppu->hScroll[2];
    s_now.bg3_v = g_ppu->vScroll[2];
    s_now.tiles1 = PPU_bgTileAdr(g_ppu, 0);
    s_now.tiles2 = PPU_bgTileAdr(g_ppu, 1);
    memcpy(s_now.vram, PpuRenderVram(g_ppu), sizeof s_now.vram);
    memcpy(s_now.cgram, g_ppu->cgram, sizeof s_now.cgram);
    memcpy(s_now.oam, g_ppu->oam, sizeof s_now.oam);
    memcpy(s_now.high, g_ppu->highOam, sizeof s_now.high);
    const int level = g_ppu->inidisp & 15;
    for (int i = 0; i < 32; i++) s_now.brightness[i] = (uint8_t)((i << 3 | i >> 2) * level / 15);
    memcpy(s_now.colours.cgram, s_now.cgram, sizeof s_now.colours.cgram);
    s_now.colours.brightness = s_now.brightness;
    s_now.colours.cgadsub = g_ppu->cgadsub;
    s_now.colours.sub = g_ppu->screenEnabled[1];
    s_now.ready = 1;
}

/* ---- the room --------------------------------------------------------------------------------- */

static uint32_t GridHash(void)
{
    const size_t n = (size_t)(s_scene.cells_w * s_scene.cells_h) * 2;
    const uint8_t *all[3] = { (const uint8_t *)s_scene.bg1, (const uint8_t *)s_scene.bg2, (const uint8_t *)s_scene.collision };
    uint32_t h = 0x811C9DC5u;
    for (int k = 0; k < 3; k++) for (size_t i = 0; i < n; i++) h = (h ^ all[k][i]) * 0x01000193u;
    return h;
}

/* WRAM's grid is on screen: during a load it already holds the next room, or VRAM not yet. */
static int GridIsShown(const uint16_t *bg1, const uint16_t *bg2, int cells_w, int cells_h)
{
    int cells = 0, same = 0;
    for (int y = 0; y < kLines; y += 16)
        for (int x = 0; x < 256; x += 16) {
            const int cx = (s_now.scroll_x + x) >> 4, cy = (s_now.scroll_y + y) >> 4;
            if (cx < 0 || cy < 0 || cx >= cells_w || cy >= cells_h) continue;
            const int at = (cy & 31) * 32 + (cx & 31), i = cy * cells_w + cx;
            const int ax = (s_now.scroll_x + s_now.shift_x + x) >> 4, ay = (s_now.scroll_y + s_now.shift_y + y) >> 4;
            const int one = s_now.veil || ax < 0 || ay < 0 || ax >= cells_w || ay >= cells_h || s_now.vram[(ay & 31) * 32 + (ax & 31)] == bg1[ay * cells_w + ax];
            cells++;
            same += one && s_now.vram[0x400 + at] == bg2[i];
        }
    return cells >= 64 && same * 10 >= cells * 9;
}

static int Log(void) { const char *v = getenv("SOE_MAPS3D_LOG"); return v && atoi(v); }

/* Measuring needs one picture in ten, not all: SOE_MAPS3D_EVERY=10 leaves the frames between to the game. What eases goes as far as it would have. */
static int Every(void) { const char *v = getenv("SOE_MAPS3D_EVERY"); return v && atoi(v) > 1 ? atoi(v) : 1; }
/* SOE_MAPS3D_WHOLE=1 builds the whole room at once, far too much to play with: one picture says how the net is all over it. */
static int Whole(void) { const char *v = getenv("SOE_MAPS3D_WHOLE"); return v && atoi(v); }
static float Ease(float part) { return Every() == 1 ? part : 1 - powf(1 - part, (float)Every()); }

/* The hand-made model of the room as it is now; 0: there is none, or the room does not look as its profile says. */
static int UpdateHandmade(void)
{
    if (!M3dProfileOf(s_now.room)) return 0;
    if (!M3dReadRoom(&s_scene, g_ram) || !GridIsShown(s_scene.bg1, s_scene.bg2, s_scene.cells_w, s_scene.cells_h)) return 0;
    M3dReadDots(&s_scene, s_now.vram, s_now.tiles1, s_now.tiles2);
    const uint32_t hash = GridHash();
    const int same = s_built.room == s_now.room && s_built.hash == hash;
    if (same && !s_built.built && --s_built.wait > 0) return 0;
    if (!same || !s_built.built) {
        M3dFreeModel(&s_model);
        M3dFindParts(&s_scene, s_now.vram, s_now.tiles1);
        const int ok = M3dBuild(&s_model, &s_scene, M3dProfileOf(s_now.room));
        s_built.room = s_now.room, s_built.hash = hash, s_built.built = ok, s_built.wait = kRetryFrames;
        if (Log())
            fprintf(stderr, "[maps3d] room $%02X: %s, %d parts, %d triangles\n", s_now.room, ok ? "built" : "left flat",
                    s_scene.parts, s_model.vertices / 3);
        if (!ok) return 0;
    }
    const size_t need = M3dPixels(&s_scene) * kM3dPictures;
    if (need > s_picture_size) {
        free(s_pictures);
        s_pictures = malloc(need * sizeof *s_pictures);
        s_picture_size = s_pictures ? need : 0;
        if (!s_pictures) return 0;
    }
    M3dPaint(&s_scene, &s_now.colours, s_pictures);
    M3dRefreshTextures(&s_model, s_pictures);
    s_shown = &s_model;
    s_back = 0xFF000000u | s_pictures[0];
    return 1;
}

static void ReadSprites(int hud_line);
static void FindFigures(void);

/* The model this frame shows; 0 leaves the frame to the game. */
static int UpdateModel(void)
{
    const int every = EveryRoom(), light = Light() != kLightOff || Lamps();
    s_world.water = every && Water();
    s_world.smoke = every && Smoke();
    s_world.veil = s_now.veil;
    s_world.bands = s_now.bands;
    for (int i = 0; i < s_now.bands; i++) s_world.band[i].y = s_now.band[i].line + s_now.scroll_y, memcpy(s_world.band[i].shift, s_now.band[i].shift, sizeof s_world.band[i].shift);
    for (int i = 0; s_world.water && i < s_now.owners.count && i < kM3dMaxWaders; i++)
        if (!s_now.owners.o[i].z) M3dWaterTouch(&s_world, i, s_now.owners.o[i].x, s_now.owners.o[i].y);
    /* The light needs the heights of a hand-made room too: they are what stops its rays. */
    /* Without depth the picture's own sheets are exact and a body is not. */
    const int level = Distance() <= 0 && M3dProfileOf(s_now.room);
    const int world = (every || light || level || View() != kM3dArt) &&
                      M3dWorldUpdate(&s_world, s_now.room, g_ram, s_now.vram, s_now.tiles1, s_now.tiles2, s_now.cgram, s_now.shift_x, s_now.shift_y) &&
                      GridIsShown(s_world.bg1, s_world.bg2, s_world.cells_w, s_world.cells_h);
    s_lightable = world && light;
    s_world.nodes = View() == kM3dBones;
    s_world.view = View() == kM3dBones ? kM3dArt : View();      /* the bones are found in what is shown otherwise */
    if (s_world.view == kM3dArt && !((level || (every && M3dProfileOf(s_now.room) && M3dProfileOf(s_now.room)->outdoor)) && world) && UpdateHandmade()) return 1;
    if (!world || (!every && !level && s_world.view == kM3dArt)) {
        static int told = -1;
        if (Log() && told != s_now.room)
            fprintf(stderr, "[maps3d] room $%02X left flat: layers apart by %d,%d, %d x %d cells\n", told = s_now.room, s_now.shift_x, s_now.shift_y, g_ram[kCellsW], W(kCellsW + 2));
        return 0;
    }
    /* The camera sees further than the game's screen where the ground tilts away. */
    const int extra = (s_frame_w - 256) / 2, side = 80 + extra / 4;
    s_world.flat = Distance() <= 0, s_world.shadows = light && Light() != kLightOff;
    const int all = Whole();
    if (!M3dWorldModel(&s_world, &s_world_model, s_now.vram, s_now.tiles1, s_now.tiles2, &s_now.colours,
                       all ? 0 : s_now.scroll_x - extra - side, all ? 0 : s_now.scroll_y - 112, all ? s_world.w : s_now.scroll_x + 256 + extra + side, all ? s_world.h : s_now.scroll_y + kLines + 72)) return 0;
    s_shown = &s_world_model;
    s_back = 0xFF000000u;
    return 1;
}

static int Buffers(int w, int h)
{
    const size_t n = (size_t)w * (size_t)h;
    if (n <= s_window_size) return 1;
    free(s_window); free(s_present); free(s_depth); free(s_id);
    s_window = malloc(n * 4);
    s_present = malloc(n * 4);
    s_depth = malloc(n * sizeof *s_depth);
    s_id = malloc(n);
    s_window_size = s_window && s_present && s_depth && s_id ? n : 0;
    return s_window_size != 0;
}

/* ---- sprites and windows ---------------------------------------------------------------------- */

static uint32_t Colour(uint16_t v)
{
    return 0xFF000000u | (uint32_t)s_now.brightness[v & 31] << 16 | (uint32_t)s_now.brightness[v >> 5 & 31] << 8 | s_now.brightness[v >> 10 & 31];
}

static int Round(float v) { return (int)floorf(v + 0.5f); }

static void Fill(int x0, int y0, int x1, int y1, uint32_t c, float depth, int id, int w, int h)
{
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    for (int y = y0; y < y1 && y < h; y++) for (int x = x0; x < x1 && x < w; x++) {
        const size_t o = (size_t)y * (size_t)w + (size_t)x;
        s_window[o] = c, s_depth[o] = depth, s_id[o] = (uint8_t)id;
    }
}

/* Does this sprite record ($80:9033: count, offset of the first chunk; chunks of 5 bytes: flags with bit 0 = 16x16,
 * x:s8, y:s8, block) put a sprite of this size here, drawn at (ox, oy)? */
static int RecordHas(uint32_t record, int ox, int oy, int x, int y, int size)
{
    if ((record >> 16) < 0xC0) return 0;
    const uint32_t at = record & 0x3FFFFF;
    const int count = g_rom[at];
    for (uint32_t c = at + g_rom[at + 1], i = 0; count <= 64 && (int)i < count && c + 3 < 0x300000; i++, c += 5)
        if (ox + (int8_t)g_rom[c + 1] == x && oy + (int8_t)g_rom[c + 2] == y && (g_rom[c] & 1 ? 16 : 8) == size) return 1;
    return 0;
}

static int IsPortrait(int tile, int size) { return size == 16 && (tile == kBoyPortrait || tile == kDogPortrait); }

/* Whose sprite this is: by the sprite records the game drew it from, the previous slot's owner first (an entity's sprites
 * lie side by side in OAM); else the one whose feet are nearest below its middle. -1: the HUD's, a menu's. */
static int OwnerOf(int tile, int x, int y, int size, int before, int *sure)
{
    *sure = 1;
    for (int k = before >= 0 ? -1 : 0; k < s_now.owners.count; k++) {
        const int i = k < 0 ? before : k;
        const Owner *o = &s_now.owners.o[i];
        const int ox = o->x - s_now.scroll_x, oy = o->y - s_now.scroll_y;
        for (int slack = 0; slack <= 1; slack++)      /* the drawn camera may be a line off the entity's */
            if (RecordHas(o->body, ox, oy - o->z + slack, x, y, size) || RecordHas(o->shadow, ox, oy + slack, x, y, size)) return i;
    }
    /* The HUD's faces, and only now: the wolf's back has the same two tiles, and taken for faces it stood beside his legs. */
    if (IsPortrait(tile, size)) return -1;
    *sure = 0;
    int best = -1, best_d = 48;
    for (int i = 0; i < s_now.owners.count; i++) {
        const int dx = abs(x + size / 2 - (s_now.owners.o[i].x - s_now.scroll_x));
        const int dy = s_now.owners.o[i].y - s_now.scroll_y - (y + size / 2);      /* above the feet */
        if (dx > 32 || dy < -16 || dy > 64) continue;
        const int d = dx + (dy < 0 ? -2 * dy : dy / 4);
        if (d < best_d) best = i, best_d = d;
    }
    return best;
}

/* The grid of the room on screen, whichever model draws it. */
static struct { const uint16_t *bg1, *bg2; int cells_w, w, h; } s_room;

static void NameRoom(void)
{
    if (s_shown == &s_model) s_room.bg1 = s_scene.bg1, s_room.bg2 = s_scene.bg2, s_room.cells_w = s_scene.cells_w, s_room.w = s_scene.w, s_room.h = s_scene.h;
    else s_room.bg1 = s_world.bg1, s_room.bg2 = s_world.bg2, s_room.cells_w = s_world.cells_w, s_room.w = s_world.w, s_room.h = s_world.h;
}

/* The PPU's sprite picture: per screen dot the CGRAM index, the priority and the owner + 1 of the first sprite there. */
static struct {
    uint8_t dot[kLines][256], priority[kLines][256], owner[kLines][256];
    uint8_t loose[kLines][256];  /* no character's: an effect, a number */
    uint8_t shines[kLines][256]; /* an effect's or a projectile's bright dot: a light, not lit */
    struct { int x0, y0, x1, y1; } box[kMaxOwners + 1];
} s_sprites;

static void ReadSprites(int hud_line)
{
    static const uint8_t kSizes[8][2] = { { 8, 16 }, { 8, 32 }, { 8, 64 }, { 16, 32 }, { 16, 64 }, { 32, 64 }, { 16, 32 }, { 16, 32 } };
    const uint32_t first = (uint32_t)(s_now.obsel & 7) << 13, second = first + ((uint32_t)((s_now.obsel & 0x18) + 8) << 9);
    memset(&s_sprites, 0, sizeof s_sprites);
    if (!(s_now.main & 0x10)) return;
    for (int i = 0; i <= kMaxOwners; i++) s_sprites.box[i].x0 = s_sprites.box[i].y0 = 256, s_sprites.box[i].x1 = s_sprites.box[i].y1 = -1;
    int owner = -1, sure = 0;
    for (int i = 0; i < 128; i++) {
        const uint16_t pos = s_now.oam[2 * i], attr = s_now.oam[2 * i + 1];
        const int hi = s_now.high[i >> 2] >> ((i & 3) * 2), size = kSizes[s_now.obsel >> 5][hi >> 1 & 1], tile = attr & 0x1FF;
        const int x = (pos & 255) - (hi & 1 ? 256 : 0), y = pos >> 8;
        if (y >= kLines && y < 240) continue;
        owner = OwnerOf(tile, x, y >= 240 ? y - 256 : y, size, owner, &sure);
        /* The HUD mod took the portraits: it draws them itself. */
        if (owner < 0 && y >= hud_line && IsPortrait(tile, size)) continue;
        for (int row = 0; row < size; row++) {
            const int sy = (y + row) & 255, r = attr & 0x8000 ? size - 1 - row : row;
            if (sy >= kLines) continue;
            for (int col = 0; col < size; col++) {
                const int sx = x + col, c = attr & 0x4000 ? size - 1 - col : col, bit = 7 - (c & 7);
                if (sx < 0 || sx >= 256 || s_sprites.dot[sy][sx]) continue;
                const uint32_t t = (uint32_t)(((tile >> 4) + (r >> 3)) & 15) << 4 | (uint32_t)((tile + (c >> 3)) & 15);
                const uint32_t a = (attr & 0x100 ? second : first) + t * 16 + (uint32_t)(r & 7);
                const int lo = s_now.vram[a & 0x7FFF], up = s_now.vram[(a + 8) & 0x7FFF];
                const int dot = (lo >> bit & 1) | (lo >> (bit + 8) & 1) << 1 | (up >> bit & 1) << 2 | (up >> (bit + 8) & 1) << 3;
                if (!dot) continue;
                s_sprites.dot[sy][sx] = (uint8_t)(0x80 + 16 * (attr >> 9 & 7) + dot);
                s_sprites.priority[sy][sx] = (uint8_t)(attr >> 12 & 3);
                s_sprites.owner[sy][sx] = (uint8_t)(owner + 1);
                s_sprites.loose[sy][sx] = (uint8_t)!sure;
                if (sx < s_sprites.box[owner + 1].x0) s_sprites.box[owner + 1].x0 = sx;
                if (sx > s_sprites.box[owner + 1].x1) s_sprites.box[owner + 1].x1 = sx;
                if (sy < s_sprites.box[owner + 1].y0) s_sprites.box[owner + 1].y0 = sy;
                if (sy > s_sprites.box[owner + 1].y1) s_sprites.box[owner + 1].y1 = sy;
            }
        }
    }
}

/* What the darkness on BG1 leaves of a colour at a dot of the screen. */
static uint32_t Veiled(int sx, int sy, uint32_t c)
{
    const int x = sx + s_now.veil_x, y = sy + s_now.veil_y;
    const uint32_t v = Colour(s_now.cgram[M3dWorldDot(s_now.vram, s_now.tiles1, s_now.vram[(y >> 4 & 31) * 32 + (x >> 4 & 31)], x, y)]);
    uint32_t out = 0xFF000000u;
    for (int k = 0; k < 24; k += 8) { const int left = (int)(c >> k & 255) - (int)(v >> k & 255); if (left > 0) out |= (uint32_t)left << k; }
    return out;
}

/* The darkness of a cave with a hole round the Boy: where rays are traced he carries a real lamp instead. The layer is dark but for
 * the hole; mist and tints are not, they stay. Once seen it holds for the room: the layer repeats every 512 pixels, so what it shows
 * further off is no measure. How wide the hole is. */
static struct { int on, room; float wide; } s_hole = { .room = -1 };
static void FindHole(void)
{
    enum { kStep = 4, kNear = 72 };
    const Owner *o = s_now.owners.count ? &s_now.owners.o[0] : NULL;
    if (s_hole.room != s_now.room) s_hole.room = s_now.room, s_hole.wide = 0;
    s_hole.on = 0;
    if (!s_now.veil || !s_lightable || !o) return;
    s_hole.on = s_hole.wide > 0;
    if (s_hole.on) return;
    const float full = 3.0f * (float)s_now.brightness[31], bx = (float)(o->x - s_now.scroll_x), by = (float)(o->y - s_now.scroll_y - 16);
    if (full < 3 * 128) return;                                  /* the picture still fades in */
    int all = 0, black = 0, lit = 0;
    for (int sy = 0; sy < kLines; sy += kStep)
        for (int sx = 0; sx < 256; sx += kStep, all++) {
            const uint32_t left = Veiled(sx, sy, Colour(0x7FFF));
            const float bright = (float)((left >> 16 & 255) + (left >> 8 & 255) + (left & 255));
            const float dx = (float)sx - bx, dy = (float)sy - by;
            black += bright < 0.3f * full, lit += bright > 0.4f * full && dx * dx + dy * dy < kNear * kNear;
        }
    if (4 * black < all) return;
    s_hole.wide = M3dClamp(sqrtf((float)(lit * kStep * kStep) / 3.1416f), 34, 52);
    s_hole.on = 1;
}

/* How deep everyone stands in water: they go in and come out step by step. */
static float s_wades[kMaxOwners];
static void Wade(void)
{
    static int room = -1;
    for (int i = 0; i < kMaxOwners; i++) {
        const Owner *o = &s_now.owners.o[i];
        const int here = i < s_now.owners.count && !o->shot && !o->z && Water() && s_shown == &s_world_model && Distance() > 0;
        const float to = here ? M3dWaterWade(&s_world, o->x, o->y, i < 2) : 0;
        s_wades[i] = room != s_now.room || !here ? to : s_wades[i] + M3dClamp(to - s_wades[i], -1.5f * (float)Every(), 1.5f * (float)Every());
    }
    room = s_now.room;
}

/* Whom the water mirrors: everyone with sprites but shots. */
static void FindFigures(void)
{
    static M3dFigures f;
    f.count = 0, f.scroll_x = s_now.scroll_x, f.scroll_y = s_now.scroll_y;
    f.owner = &s_sprites.owner[0][0], f.dot = &s_sprites.dot[0][0];
    for (int i = 0x80; i < 0x100; i++) f.colour[i] = Colour(s_now.cgram[i]);
    for (int i = 0; i < s_now.owners.count && f.count < kM3dMaxWaders; i++)
        if (!s_now.owners.o[i].shot && s_sprites.box[i + 1].x1 >= 0)
            f.figure[f.count++] = (M3dFigure){ i + 1, s_sprites.box[i + 1].x0, s_sprites.box[i + 1].y0, s_sprites.box[i + 1].x1, s_sprites.box[i + 1].y1, s_now.owners.o[i].y, s_wades[i] };
    M3dWaterFigures(&f);
}

/* ---- light ------------------------------------------------------------------------------------- */

/* The height of the floor someone stands on. The hand-made rooms have one floor. */
static float LevelOf(const Owner *o) { return s_shown == &s_world_model ? M3dWorldLevelOn(&s_world, o->x, o->y, o->plane) : 0; }

/* The lights of the frame as crosses in their colours, for the shape view. */
static void MarkLights(const M3dCamera *camera, int w, int h)
{
    const M3dLight *l;
    for (int i = 0, n = M3dLights(&l); i < n; i++) {
        const float most = fmaxf(l[i].r, fmaxf(l[i].g, fmaxf(l[i].b, 0.01f)));
        const uint32_t c = 0xFF000000u | (uint32_t)(255 * l[i].r / most) << 16 | (uint32_t)(255 * l[i].g / most) << 8 | (uint32_t)(255 * l[i].b / most);
        float x, y, d;
        M3dProject(camera, l[i].x, l[i].y, l[i].z, &x, &y, &d);
        const int cx = Round(x), cy = Round(y), a = 5 * s_drawn_scale, b = s_drawn_scale;
        Fill(cx - a - b, cy - 2 * b, cx + a + b, cy + 2 * b, 0xFF000000u, 1, kM3dUnlit, w, h);
        Fill(cx - 2 * b, cy - a - b, cx + 2 * b, cy + a + b, 0xFF000000u, 1, kM3dUnlit, w, h);
        Fill(cx - a, cy - b, cx + a, cy + b, c, 1, kM3dUnlit, w, h);
        Fill(cx - b, cy - a, cx + b, cy + a, c, 1, kM3dUnlit, w, h);
    }
}

/* The highest thing near a ground point, before it too: a light in a doorway would light nothing but the doorway. */
static float TopAround(float x, float z)
{
    float top = 0;
    for (int i = -2; i <= 2; i++) for (int j = 0; j <= 2; j++) top = fmaxf(top, M3dWorldTop(&s_world, x + (float)(i * 10), z + (float)(j * 6)));
    return top;
}

/* The light of the bright dots `mine` names in a screen box, at world height y over ground z (ground < 0: where the dots are). */
static void LightOfDots(int id, M3dLightKind kind, int x0, int y0, int x1, int y1, int owner, float ground, float radius)
{
    float n = 0, sx = 0, sy = 0, r = 0, g = 0, b = 0;
    for (int y = y0 < 0 ? 0 : y0; y <= y1 && y < kLines; y++)
        for (int x = x0 < 0 ? 0 : x0; x <= x1 && x < 256; x++) {
            if (!s_sprites.dot[y][x] || (owner ? s_sprites.owner[y][x] != owner : !s_sprites.loose[y][x])) continue;
            const uint16_t c = s_now.cgram[s_sprites.dot[y][x]];
            const float s = M3dShine(c, 0);
            if (s <= 0) continue;
            s_sprites.shines[y][x] = 1;
            n += s, sx += s * (float)x, sy += s * (float)y;
            r += s * (float)(c & 31), g += s * (float)(c >> 5 & 31), b += s * (float)(c >> 10 & 31);
        }
    if (n < 8) return;
    const float k = fminf(2.4f, 1.8f * sqrtf(n / 60)) / n / 31, x = sx / n + (float)s_now.scroll_x, row = sy / n + (float)s_now.scroll_y;
    float z = ground >= 0 ? ground : row + 12;
    /* Drawn over a wall means in front of it: nearer along the line of sight until it is out of what stands there. */
    if (ground < 0) while (z - row < 72 && TopAround(x, z) + 4 > z - row) z += 4;
    M3dLightSeen(id, kind, x, fmaxf(4, z - row), z + 4, k * r, k * g, k * b, radius);
}

enum { kBlockDots = 16, kBlocksW = 256 / kBlockDots, kBlocksH = kLines / kBlockDots, kMaxLoose = 8, kSameLight = 40 };

/* Effects without a slot that says where they are (a burst over its target, drops of rain): touching blocks of bright dots
 * are one light, and it is the light that was nearest a frame ago, so it keeps its name while it travels. */
static void LooseLights(void)
{
    static int names;
    uint8_t bright[kBlocksH][kBlocksW] = { { 0 } };
    int taken[kMaxLoose], n = 0;
    for (int y = 0; y < kLines; y += 2)
        for (int x = 0; x < 256; x += 2)
            if (s_sprites.loose[y][x] && !s_sprites.shines[y][x] && M3dShine(s_now.cgram[s_sprites.dot[y][x]], 0) > 0) bright[y / kBlockDots][x / kBlockDots] = 1;
    for (int start = 0; start < kBlocksH * kBlocksW && n < kMaxLoose; start++) {
        int todo[kBlocksH * kBlocksW], open = 0, x0 = kBlocksW, y0 = kBlocksH, x1 = -1, y1 = -1;
        if (!bright[start / kBlocksW][start % kBlocksW]) continue;
        bright[start / kBlocksW][start % kBlocksW] = 0;
        todo[open++] = start;
        while (open) {
            const int at = todo[--open], x = at % kBlocksW, y = at / kBlocksW;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
            for (int j = y - 1; j <= y + 1; j++) for (int i = x - 1; i <= x + 1; i++)
                if (i >= 0 && j >= 0 && i < kBlocksW && j < kBlocksH && bright[j][i]) bright[j][i] = 0, todo[open++] = j * kBlocksW + i;
        }
        /* Its middle, to find last frame's light there. */
        const float mx = (float)((x0 + x1 + 1) * kBlockDots / 2 + s_now.scroll_x), my = (float)((y0 + y1 + 1) * kBlockDots / 2 + s_now.scroll_y);
        const M3dLight *l;
        float best = kSameLight * kSameLight;
        int id = 0;
        for (int i = 0, all = M3dLights(&l); i < all; i++) {
            const float dx = l[i].x - mx, dy = l[i].z - l[i].y - my, d = dx * dx + dy * dy;
            int free_name = l[i].kind == kLightEffect && d < best;
            for (int k = 0; k < n; k++) free_name &= taken[k] != l[i].id;
            if (free_name) best = d, id = l[i].id;
        }
        if (!id) id = 0x50000 + (names++ & 0xFFFF);
        taken[n++] = id;
        LightOfDots(id, kLightEffect, x0 * kBlockDots, y0 * kBlockDots, (x1 + 1) * kBlockDots - 1, (y1 + 1) * kBlockDots - 1, 0, -1, 112);
    }
}

/* The Boy and the Dog glow when something works on them: the game pulses their palette. What is brighter than the palette they
 * had while nothing happened is the glow, and a little of it falls on what is near. */
static uint8_t s_glows[256];      /* CGRAM entries that shine now: the glow itself, mostly an outline */

static void Auras(void)
{
    memset(s_glows, 0, sizeof s_glows);
    static struct { uint16_t rest[16], last[16]; int row, still, flash; } s_skin[2];
    static int room = -1;
    if (room != s_now.room) memset(s_skin, 0, sizeof s_skin), room = s_now.room;
    for (int i = 0; i < 2 && i < s_now.owners.count; i++) {
        int count[16] = { 0 }, row = 0;
        if (s_sprites.box[i + 1].x1 < 0) continue;
        for (int y = s_sprites.box[i + 1].y0; y <= s_sprites.box[i + 1].y1; y++)
            for (int x = s_sprites.box[i + 1].x0; x <= s_sprites.box[i + 1].x1; x++) count[s_sprites.owner[y][x] == i + 1 ? s_sprites.dot[y][x] >> 4 : 0]++;
        for (int k = 9; k < 16; k++) if (count[k] > count[row ? row : 8]) row = k;
        if (!row && !(row = count[8] ? 8 : 0)) continue;
        const uint16_t *now = s_now.cgram + row * 16;
        /* The flash that says "rested" is a sign to the player and no light. */
        s_skin[i].flash = W(kRestedFlash + 2u * (uint32_t)i) ? 12 : s_skin[i].flash ? s_skin[i].flash - 1 : 0;
        if (s_skin[i].flash && s_skin[i].row == row) continue;
        s_skin[i].still = s_skin[i].row == row && !memcmp(s_skin[i].last, now, sizeof s_skin[i].last) ? s_skin[i].still + 1 : 0;
        memcpy(s_skin[i].last, now, sizeof s_skin[i].last);
        const int first = s_skin[i].row != row;
        s_skin[i].row = row;
        if (first || s_skin[i].still >= 90) memcpy(s_skin[i].rest, now, sizeof s_skin[i].rest);
        float more[3] = { 0 };
        for (int c = 1; c < 16; c++) {
            int far = 0;
            for (int k = 0; k < 3; k++) {
                const int d = (now[c] >> 5 * k & 31) - (s_skin[i].rest[c] >> 5 * k & 31);
                if (d > 0) more[k] += 4.5f * (float)d / 15 / 31, far += d;
            }
            s_glows[row * 16 + c] = far >= 8;
        }
        if (more[0] + more[1] + more[2] < 0.04f) continue;
        const Owner *o = &s_now.owners.o[i];
        const float level = LevelOf(o);
        M3dLightSeen(0x60000 + i, kLightAura, o->x, (float)o->z + level + 18, (float)o->y + level + 6, fminf(1, more[0]), fminf(1, more[1]), fminf(1, more[2]), 88);
        M3dLightOver(0x60000 + i, level, i + 1);
    }
}

/* The strongest weapon of each kind is made of light: its green dots shine and light what is near. */
static void WeaponLight(void)
{
    const int weapon = g_ram[kWeapon];
    if ((weapon != 0x08 && weapon != 0x10 && weapon != 0x18) || !s_now.owners.count || s_sprites.box[1].x1 < 0) return;
    int n = 0, sx = 0, sy = 0;
    for (int y = s_sprites.box[1].y0; y <= s_sprites.box[1].y1; y++)
        for (int x = s_sprites.box[1].x0; x <= s_sprites.box[1].x1; x++) {
            const uint16_t c = s_now.cgram[s_sprites.dot[y][x]];
            const int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
            if (s_sprites.owner[y][x] != 1 || !s_sprites.dot[y][x] || g < 14 || g < r + 5 || g < b + 5) continue;
            s_sprites.shines[y][x] = 1;
            n++, sx += x, sy += y;
        }
    if (n < 4) return;
    const Owner *o = &s_now.owners.o[0];
    const float level = LevelOf(o), k = M3dClamp(sqrtf((float)n / 40), 0.5f, 1), feet = (float)o->y + level;
    M3dLightSeen(0x68000, kLightAura, (float)(sx / n + s_now.scroll_x), fmaxf(level + 6, feet - (float)(sy / n + s_now.scroll_y)), feet + 5, 0.30f * k, 0.85f * k, 0.22f * k, 84);
    M3dLightOver(0x68000, level, 1);
}

/* Projectiles and spells: the game's own slots say which light is which from frame to frame, the picture how bright. */
static void MovingLights(void)
{
    static const float kLamp[2][3] = { { 1.15f, 0.8f, 0.42f }, { 0.35f, 0.7f, 1.2f } };
    for (int i = 0; Lamps() && i < 2 && i < s_now.owners.count; i++) {
        const Owner *o = &s_now.owners.o[i];
        const float level = LevelOf(o);
        if (s_sprites.box[i + 1].x1 >= 0)
        {
            M3dLightSeen(0x70000 + i, kLightAura, o->x, (float)o->z + level + 20, (float)o->y + level + 8, kLamp[i][0], kLamp[i][1], kLamp[i][2], 128);
            M3dLightOver(0x70000 + i, level, i + 1);
        }
    }
    if (s_hole.on) {
        /* The Boy carries the lamp. It reaches a little further than the hole did, and fades. */
        const Owner *o = &s_now.owners.o[0];
        const float level = LevelOf(o);
        M3dLightSeen(kCaveLamp, kLightAura, o->x, (float)o->z + level + 26, (float)o->y + level + 8, 1.25f, 1.0f, 0.68f, 2.9f * s_hole.wide);
        M3dLightOver(kCaveLamp, level, 1);
    }
    Auras();
    WeaponLight();
    if (W(kOpenRing)) return;                 /* the ring's icons are no lights */
    for (int i = 0; i < s_now.owners.count; i++) {
        const Owner *o = &s_now.owners.o[i];
        if (o->shot) LightOfDots(0x30000 + o->shot, kLightShot, 0, 0, 255, kLines - 1, i + 1, (float)o->y + LevelOf(o), 112);
        if (o->stand_in && s_sprites.box[i + 1].x1 >= 0) LightOfDots(0x48000 + i, kLightEffect, 0, 0, 255, kLines - 1, i + 1, (float)o->y + LevelOf(o) + 6, 128);
    }
    int playing = 0;
    for (int i = 0; i < kSpellSlots; i++) {
        const uint32_t shot = kShotSpells + (uint32_t)(i * kShotSpellStride);
        playing |= W(kPlaySpells + (uint32_t)(i * kPlaySpellStride) + 0x14);
        if (!W(shot + 0x14)) continue;
        playing = 1;
        const int x = (int16_t)W(shot + 0x48) - s_now.scroll_x, y = (int16_t)W(shot + 0x4A) - s_now.scroll_y;
        LightOfDots(0x40000 + i, kLightSpell, x - 20, y - 28, x + 20, y + 20, 0, -1, 128);
    }
    if (playing) LooseLights();
}

static void LogLights(unsigned number)
{
    const M3dLight *l;
    if (!Log() || number % (atoi(getenv("SOE_MAPS3D_LOG")) > 1 ? 1 : 30)) return;
    for (int i = 0, n = M3dLights(&l); i < n; i++)
        fprintf(stderr, "[maps3d] %u light %x kind %d at %.0f,%.0f,%.0f moves %.1f,%.1f,%.1f rgb %.2f,%.2f,%.2f\n", number, (unsigned)l[i].id,
                l[i].kind, l[i].x, l[i].y, l[i].z, l[i].vx, l[i].vy, l[i].vz, l[i].r, l[i].g, l[i].b);
}

/* ---- weather and air ---------------------------------------------------------------------------- */

/* Anything of it at all: it needs the light, and the heights of this room. The grid's lines lie over the picture, so it belongs under them too. */
static int Airy(void) { return s_lightable && Light() != kLightOff && s_world.room == s_now.room && View() != kM3dShape && View() != kM3dBones; }

/* The sky a frame further, and what falls, flies and crawls under it; between the lights' begin and end, for some of it shines. */
static void StepAir(const M3dCamera *camera)
{
    const M3dSky *sky = M3dSkyNow();
    static struct { float x, y; } was[kMaxOwners];
    M3dWalker walker[kMaxOwners];
    int n = 0;
    if (!Airy()) return;
    M3dSandStep(sky, &s_world, camera, s_now.vram, s_now.tiles1, s_now.tiles2, s_now.cgram);
    M3dSnowStep(sky, &s_world);
    for (int i = 0; i < s_now.owners.count; i++) {
        const Owner *o = &s_now.owners.o[i];
        const float x = o->x, y = o->y, vx = x - was[i].x, vy = y - was[i].y;
        was[i].x = x, was[i].y = y;
        if (o->shot || o->stand_in || !o->body) continue;
        walker[n++] = (M3dWalker){ x, y, fabsf(vx) < 8 ? vx : 0, fabsf(vy) < 8 ? vy : 0 };
        if (!o->z) M3dSandTread(&s_world, i, x, y, i == 1), M3dSnowTread(&s_world, i, x, y, i == 1);
    }
    M3dMotesStep(sky, &s_world, camera);
    M3dFaunaStep(sky, &s_world, camera, walker, n);
}

static void DrawAir(const M3dCamera *camera, int w, int h)
{
    const M3dCanvas canvas = { s_window, s_depth, w, h, s_drawn_scale, camera, M3dSkyNow() };
    M3dFaunaDraw(&canvas);
    M3dMotesDraw(&canvas);
}

/* The lights as this frame's sprites and tiles show them. Before the sprites are drawn: it says which of them shine. */
static void FindLights(const M3dCamera *camera)
{
    static const float kDay[3] = { 1, 1, 1 };
    const M3dSky *sky = M3dWeatherStep(Wish(), Airy() ? s_now.room : -1, s_now.veil, (float)s_now.brightness[31] / 255);
    M3dLightsDay(sky->busy ? sky->day : kDay);
    M3dLightsBegin(s_now.room);
    M3dLightsOfRoom(&s_world, s_now.vram, s_now.tiles1, s_now.tiles2, s_now.cgram, s_now.scroll_x, s_now.scroll_y, (s_drawn_w - 256) / 2, M3dGlows(&s_now.colours, 1));
    M3dBeamsFind(&s_world, s_now.vram, s_now.tiles2, s_now.cgram);
    M3dLavaLamps(s_now.scroll_x, s_now.scroll_y, (s_drawn_w - 256) / 2);
    MovingLights();
    StepAir(camera);
    M3dLightsEnd();
}

/* Palettes on their way to white (lightning, a charm, the battle of 0x20): no colour is dark any more. 0 to 1. The first palette is the HUD's and stays. */
static float Whitened(void)
{
    int darkest = 31;
    for (int palette = 1; palette < 8; palette++) {
        int least = 31, any = 0;
        for (int i = palette * 16 + 1; i < palette * 16 + 16; i++) {
            const uint16_t c = s_now.cgram[i];
            const int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31, most = r > g ? (r > b ? r : b) : g > b ? g : b;
            any |= most;
            if (most < least) least = most;
        }
        if (any && least < darkest) darkest = least;
    }
    return M3dSmoothstep((float)(darkest - 3) / 12);
}

/* How bright grey smoke is: as the room, darker where fires are its only light. */
static float s_grey = 0.6f;

static void LightUp(const M3dCamera *camera, int w, int h)
{
    static M3dLighting l;
    const int dramatic = Light() == kLightDramatic, sun = s_world.sunny;
    /* A room is darkened once a light of its own was seen in it, and slowly. */
    static struct { int room, lit; float dark, lone; } mood = { .room = -1 };
    const M3dLight *light;
    int near = 0;
    if (mood.room != s_now.room) mood.room = s_now.room, mood.lit = 0, mood.dark = 0, mood.lone = -1;
    for (int i = 0, n = M3dLights(&light); i < n; i++) {
        /* A torch far outside the picture lights nothing in it. */
        const float far = light[i].radius + 40;
        if (fabsf(light[i].x - (float)(s_now.scroll_x + 128)) > (float)(s_drawn_w / 2) + far || fabsf(light[i].z - light[i].y - (float)(s_now.scroll_y + kLines / 2)) > (float)(kLines / 2) + far) continue;
        near++;
        mood.lit |= light[i].kind == kLightFlame || light[i].kind == kLightLiquid || (light[i].kind == kLightGlow && light[i].radius >= 140);
    }
    const float lone = s_sprites.box[1].x1 < 0 && s_sprites.box[2].x1 < 0 && near <= 2;
    mood.lone = mood.lone < 0 ? lone : mood.lone + (lone - mood.lone) * 0.1f;
    mood.lit |= M3dLavaAny();
    M3dLavaStep();
    mood.dark += ((float)mood.lit - mood.dark) * 0.1f;
    l = (M3dLighting){ .world = &s_world, .camera = camera, .scroll_x = s_now.scroll_x, .scroll_y = s_now.scroll_y, .owner = &s_sprites.owner[0][0] };
    /* Flat ground in the sun keeps the picture's own brightness; a room without a flame is not made dark for nothing. */
    l.sun = sun ? (dramatic ? 0.62f : 0.45f) : 0;
    /* Where the pictures are drawn as lit from: over the left shoulder. */
    l.sun_x = -0.45f, l.sun_y = 0.78f, l.sun_z = 0.435f;
    /* Clouds: the sun's light only, so what lies in their shadow keeps the light of the sky. */
    static float wind;
    wind = fmodf(wind + 0.14f, 2048 * 5);
    l.clouds = Wish()->clouds && Wish()->weather != kWeatherClear ? 0.55f : 0, l.wind_x = wind, l.wind_z = wind * 0.4f;
    /* What the artist drew dark is dark enough: a cellar, a cave. Half of it was too little to read. */
    const float drawn = M3dSmoothstep((s_world.drawn - 0.12f) / 0.13f), dark = mood.dark * drawn;
    l.ambient = sun ? 1.02f - l.sun : dramatic ? 0.98f - 0.10f * drawn - 0.38f * dark : 0.96f - 0.18f * dark;
    l.power = dramatic ? 1.25f : 0.8f;
    l.relief = Relief() ? 1 : 0;
    if (s_hole.on) l.sun = 0, l.ambient = 0.035f, l.power = 1.25f;
    M3dSkyLight(&l);
    /* Evening and clouds count on the lamps the Boy, the Dog and the room have. A scene without the two (the mansion's front before the story begins, where
     * one small lamp burns on the roof) was drawn dark enough, and hardly anything was left of it. */
    if (!s_hole.on) l.ambient = fmaxf(l.ambient, (mood.lone * 0.95f - 0.5f * l.sun) / fmaxf(l.sky_rgb[0], fmaxf(l.sky_rgb[1], l.sky_rgb[2])));
    l.air = !s_world.flat && M3dAirFind(M3dSkyNow(), &s_world, camera, &l);
    /* What is white already gets no lamp on top: the flash burned everything round the Boy away. */
    const float white = Whitened();
    if (white > 0) l.power *= 1 - 0.9f * white, l.sun *= 1 - white, l.ambient += (1 - l.ambient) * white;
    s_grey = 0.62f * (l.ambient + 0.5f * l.sun);
    l.sheen = 18.0f * (float)s_now.brightness[31] / 255;
    for (int i = 0; i < s_now.owners.count && l.casters < kM3dMaxCasters; i++) {
        const Owner *o = &s_now.owners.o[i];
        if (o->shot || s_sprites.box[i + 1].x1 < 0) continue;
        l.caster[l.casters++] = (M3dCaster){ o->x, (float)o->z + LevelOf(o), (float)o->y + LevelOf(o), i + 1, s_sprites.box[i + 1].x0, s_sprites.box[i + 1].y0,
                                             s_sprites.box[i + 1].x1, s_sprites.box[i + 1].y1 };
    }
    M3dTrace(&l, s_window, s_depth, s_id, w, h, s_drawn_scale);
}

static void DrawSmoke(const M3dCamera *camera, int w, int h)
{
    static float was[8];
    M3dStir stir[8];
    int n = 0;
    for (int i = 0; i < s_now.owners.count && i < 8; i++) {
        const Owner *o = &s_now.owners.o[i];
        const float x = (float)o->x, vx = x - was[i];
        was[i] = x;
        if (!o->shot && fabsf(vx) < 8) stir[n++] = (M3dStir){ x, (float)o->y + LevelOf(o), vx };
    }
    const float fade = (float)s_now.brightness[31] / 255;
    M3dSmokeStep(s_now.room, camera, stir, n);
    M3dSmokeDraw(s_window, s_depth, w, h, s_drawn_scale, camera, (s_lightable ? s_grey : 0.6f) * fade, Light() == kLightDramatic ? fade : 0.7f * fade);
}

static void DrawVeil(int w)
{
    const int n = s_drawn_scale, extra = (s_drawn_w - 256) / 2;
    for (int y = 0; y < kLines * n; y++)
        for (int x = 0; x < w; x++) {
            const size_t o = (size_t)y * (size_t)w + (size_t)x;
            if (s_id[o] == kM3dRoom) s_window[o] = Veiled(x / n - extra, y / n, s_window[o]);
        }
}

/* A sprite dot's colour, 0 where the room covers it. Mode 1: OBJ3, BG1 high, BG2 high, OBJ2, BG1 low, BG2 low, OBJ1,
 * OBJ0. In a window's glow BG2 covers a character and colour math adds them back onto it: they stand in the light. */
static uint32_t SpriteColour(int sx, int sy)
{
    const int priority = s_sprites.priority[sy][sx];
    const uint16_t own = s_now.cgram[s_sprites.dot[sy][sx]];
    const int x = sx + s_now.scroll_x, y = sy + s_now.scroll_y;
    if (priority == 3 || x < 0 || y < 0 || x >= s_room.w || y >= s_room.h) return Colour(own);
    if (!s_world.flat && s_world.room == s_now.room && M3dWorldMark(&s_world, (float)x, (float)y, kM3dBeam)) return Colour(own);      /* the beam is not painted here */
    const int cell = (y >> 4) * s_room.cells_w + (x >> 4);
    const int ox = x + s_now.shift_x, oy = y + s_now.shift_y, in = ox >= 0 && oy >= 0 && ox < s_room.w && oy < s_room.h;
    const uint16_t word1 = in ? s_room.bg1[(oy >> 4) * s_room.cells_w + (ox >> 4)] : 0, word2 = s_room.bg2[cell];
    const int one = in && !s_now.veil ? M3dWorldDot(s_now.vram, s_now.tiles1, word1, ox, oy) : 0, two = M3dWorldDot(s_now.vram, s_now.tiles2, word2, x, y);
    if (one && (word1 & 0x2000))      /* a polished floor over them: their reflection */
        return (s_now.colours.cgadsub & 1) && (s_now.colours.sub & 0x10) && !(two && (word2 & 0x2000))
            ? Colour(M3dThrough(&s_now.colours, 1, s_now.cgram[one], own, 0x10)) : 0;
    const int over_bg1 = priority == 2 || !one;
    if (two && (word2 & 0x2000))
        return over_bg1 && M3dGlows(&s_now.colours, 0x10)
            ? Colour(M3dAdd(s_now.cgram[two], own, s_now.colours.cgadsub & 0x40)) : 0;
    return priority == 2 || (!one && !two) ? Colour(own) : 0;
}

/* The same with the room's depth: what is seen at each dot of the finished picture says whether it hides one at this depth (M3dAs). Not
 * the game's layers: they say it for the flat picture, where things are elsewhere. Whom one plays (`lost`: the game shows this dot of them) shimmers through
 * what stands before them: a wall that rises in 3D would swallow them where the flat picture shows them whole. */
static void FillBehind(int x0, int y0, int x1, int y1, uint32_t c, float depth, int above, int shown, int id, int lost, int w, int h)
{
    /* Where nobody described the ground its height is a guess, and the game never draws it over anybody. */
    const float kRoofReach = 12, kThingSlack = 6, kGroundSlack = s_world.described && s_shown == &s_world_model ? 56 : 1e6f;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    for (int y = y0; y < y1 && y < h; y++) for (int x = x0; x < x1 && x < w; x++) {
        const size_t o = (size_t)y * (size_t)w + (size_t)x;
        const uint32_t is = s_window[o] >> 24;
        /* Nothing was built here: the game's picture decides. In a hand-made hut the black round the floor is no mask: nobody hides in it. */
        if (s_depth[o] >= 1e8f && !shown && s_shown != &s_model) continue;
        const float slack = s_id[o] ? 0 : is == kM3dIsThing ? kThingSlack : is == kM3dIsGround || above ? kGroundSlack : -kRoofReach;
        if (s_depth[o] < depth - slack) {
            if (lost && !s_id[o]) s_window[o] = is << 24 | ((s_window[o] >> 1 & 0x7F7F7F) + (s_window[o] >> 3 & 0x1F1F1F)) + ((c >> 2 & 0x3F3F3F) + (c >> 3 & 0x1F1F1F));
            continue;
        }
        s_window[o] = c, s_depth[o] = depth, s_id[o] = (uint8_t)id;
    }
}

static void DrawSprites(const M3dCamera *camera, int w, int h)
{
    const int n = s_drawn_scale, extra = (s_drawn_w - 256) / 2, deep = camera->distance > 0;
    for (int sy = 0; sy < kLines; sy++)
        for (int sx = 0; sx < 256; sx++) {
            const int owner = s_sprites.owner[sy][sx] - 1;
            uint32_t colour = s_sprites.dot[sy][sx] ? SpriteColour(sx, sy) : 0;
            /* The game's layers hide someone where the picture is flat. With depth, things stand elsewhere in the picture: there what is
             * seen decides (FillBehind). Only what the game puts under both layers altogether stays hidden. */
            const int shown = colour != 0;
            if (!colour && s_sprites.dot[sy][sx] && owner >= 0 && deep && s_sprites.priority[sy][sx] >= 2) colour = Colour(s_now.cgram[s_sprites.dot[sy][sx]]);
            if (!colour) continue;
            /* Colour math leaves sprites of the first four palettes alone. */
            if (s_now.veil && !s_hole.on && (s_now.colours.cgadsub & 0x10) && s_sprites.dot[sy][sx] >= 192) colour = Veiled(sx, sy, colour);
            if (owner < 0) {
                Fill((sx + extra) * n, sy * n, (sx + extra + 1) * n, (sy + 1) * n, colour, 1, kM3dUnlit, w, h);
                continue;
            }
            /* Above the feet the dot stands upright there; below them (a shadow) it lies on the ground. */
            const float x = (float)(sx + s_now.scroll_x), row = (float)(sy + s_now.scroll_y), feet = s_now.owners.o[owner].y;
            const float wades = s_wades[owner], level = LevelOf(&s_now.owners.o[owner]) - wades, z0 = fmaxf(row, feet) + level, z1 = fmaxf(row + 1, feet) + level;
            float x0, y0, x1, y1, unused, d;
            if (wades > 0 && row >= feet) continue;             /* no shadow lies on the water where one breaks it */
            M3dProject(camera, x, z0 - row, z0, &x0, &y0, &d);
            /* The right edge at the top edge's depth, so it is the next dot's left edge: else holes, a black grid. */
            M3dProject(camera, x + 1, z0 - row, z0, &x1, &unused, &d);
            M3dProject(camera, x, z1 - row - 1, z1, &unused, &y1, &d);
            const int id = s_sprites.shines[sy][sx] || (owner < 2 && s_glows[s_sprites.dot[sy][sx]]) ? kM3dGlowing : owner + 1;
            if (wades > 0 && row >= feet - wades) {             /* under water: what is left of it, and less further down */
                const int cx = Round((x0 + x1) / 2), cy = Round((y0 + y1) / 2);
                if (cx < 0 || cy < 0 || cx >= w || cy >= h) continue;
                const uint32_t water = s_window[(size_t)cy * (size_t)w + (size_t)cx];
                const float left = 0.42f * (1 - (row - feet + wades) / (wades + 1));
                uint32_t mixed = 0xFF000000u;
                for (int k = 0; k < 24; k += 8) mixed |= (uint32_t)((float)(water >> k & 255) * (1 - left) + (float)(colour >> k & 255) * left) << k;
                colour = mixed;
            }
            if (deep) FillBehind(Round(x0), Round(y0), Round(x1), Round(y1), colour, d, s_sprites.priority[sy][sx] == 3, shown, id, shown && owner < 2, w, h);
            else Fill(Round(x0), Round(y0), Round(x1), Round(y1), colour, d, id, w, h);
        }
}

/* How much of the Boy one sees, in dots of the game: what the game shows of him, what is left of him here, and how high he and the ground under
 * him lie. tools/renderer/survey.mts reads it. */
static void LogSeen(unsigned number, int w, int h)
{
    if (!Log() || number % 10 || !s_now.owners.count || s_shown != &s_world_model) return;
    const Owner *o = &s_now.owners.o[0];
    int game = 0, here = 0;
    for (int sy = 0; sy < kLines; sy++) for (int sx = 0; sx < 256; sx++)
        game += s_sprites.owner[sy][sx] == 1 && s_sprites.dot[sy][sx] && !s_glows[s_sprites.dot[sy][sx]] && SpriteColour(sx, sy);
    for (size_t k = 0; k < (size_t)w * (size_t)h; k++) here += s_id[k] == 1;
    const int gx = o->x / kM3dNode, gy = o->y / kM3dNode, in = gx >= 0 && gy >= 0 && gx < s_world.nodes_w && gy < s_world.nodes_h, i = in ? gy * s_world.nodes_w + gx : 0;
    const float level = LevelOf(o) - s_wades[0], ground = s_world.cover[i] && fabsf(s_world.high[i] - level) < fabsf(s_world.low[i] - level) ? s_world.high[i] : s_world.low[i];      /* a bridge, or what goes on below it */
    fprintf(stderr, "[maps3d] %u room $%02X boy at %d,%d on %.0f, ground %.0f: %d dots in the game, %d here\n", number, s_now.room, o->x, o->y, level,
            ground, game, here / (s_drawn_scale * s_drawn_scale));
}

/* BG3's dots, which lie over everything: the finished picture has them already, with whatever the PPU did to them. */
static void KeepWindows(const uint32_t *field, int hud_line, int w, int h)
{
    const int n = s_drawn_scale, extra = (s_drawn_w - 256) / 2;
    if (!(s_now.main & 4)) return;
    for (int sy = 0; sy < kLines && sy < hud_line; sy++) {
        const int y = sy + s_now.bg3_v + 1;
        for (int sx = 0; sx < 256; sx++) {
            const int x = sx + s_now.bg3_h;
            const uint16_t word = s_now.vram[(s_now.bg3_map + (y >> 3 & 31) * 32 + (x >> 3 & 31)) & 0x7FFF];
            if (!(word & 0x2000)) continue;
            const int ty = word & 0x8000 ? 7 - (y & 7) : y & 7, bit = word & 0x4000 ? x & 7 : 7 - (x & 7);
            const uint16_t v = s_now.vram[(s_now.bg3_tiles + (word & 0x3FF) * 8 + ty) & 0x7FFF];
            if (!((v >> bit | v >> (bit + 8)) & 1)) continue;
            Fill((sx + extra) * n, sy * n, (sx + extra + 1) * n, (sy + 1) * n, field[(size_t)sy * (size_t)s_drawn_w + (size_t)(sx + extra)], 1, kM3dUnlit, w, h);
        }
    }
}

/* ---- the picture ------------------------------------------------------------------------------ */

static void Shot(const char *name, const uint32_t *px, int w, int h, unsigned number)
{
    const char *dir = getenv("SOE_MAPS3D_SHOT"), *frames = getenv("SOE_MAPS3D_SHOT_FRAMES");
    for (const char *p = frames; dir && p && *p; p++) {
        if ((p != frames && p[-1] != ',') || strtoul(p, NULL, 10) != number) continue;
        char path[512];
        snprintf(path, sizeof path, "%s/%u-%s-%d.bgrx", dir, number, name, w);
        FILE *f = fopen(path, "wb");
        if (f) { fwrite(px, 4, (size_t)w * (size_t)h, f); fclose(f); }
        if (!strcmp(name, "window") && s_lightable) {
            snprintf(path, sizeof path, "%s/%u-heights.bin", dir, number);
            M3dWorldDump(&s_world, path);
        }
        return;
    }
}

/* SOE_MAPS3D_LOG: what a drawn frame costs, every 100 of them. */
enum { kTimeModel, kTimeDraw, kTimeSprites, kTimeLight, kTimeRest, kTimes };
static uint64_t s_time[kTimes], s_since;
static void Took(int what) { const uint64_t now = SDL_GetPerformanceCounter(); s_time[what] += now - s_since; s_since = now; }

static void LogTime(uint64_t ticks)
{
    static uint64_t sum, worst;
    static int n;
    if (!Log()) return;
    sum += ticks;
    if (ticks > worst) worst = ticks;
    if (++n < 100) return;
    const double ms = 1000.0 / (double)SDL_GetPerformanceFrequency();
    fprintf(stderr, "[maps3d] %.1f ms a frame, worst %.1f, at %d dots per pixel\n", (double)sum * ms / n, (double)worst * ms, s_drawn_scale);
    fprintf(stderr, "[maps3d]   model %.1f, draw %.1f, sprites %.1f, light %.1f, rest %.1f\n", (double)s_time[0] * ms / n, (double)s_time[1] * ms / n,
            (double)s_time[2] * ms / n, (double)s_time[3] * ms / n, (double)s_time[4] * ms / n);
    memset(s_time, 0, sizeof s_time);
    sum = worst = 0;
    n = 0;
}

/* The window's picture at the game's resolution: each dot the mean of its block. */
static uint32_t *s_field;
static void Shrink(int band, int bands, void *unused)
{
    const int n = s_drawn_scale, w = s_drawn_w * n;
    const unsigned part = (65536u + (unsigned)(n * n) - 1) / (unsigned)(n * n);      /* times this and by 65536 is divided by the dots of a block */
    (void)unused;
    for (int y = kLines * band / bands; y < kLines * (band + 1) / bands; y++)
        for (int x = 0; x < s_drawn_w; x++) {
            uint32_t rb = 0, g = 0;
            for (int j = 0; j < n; j++) {
                const uint32_t *c = s_window + (size_t)(y * n + j) * (size_t)w + (size_t)(x * n);
                for (int i = 0; i < n; i++) rb += c[i] & 0xFF00FF, g += c[i] >> 8 & 0xFF;
            }
            s_field[(size_t)y * (size_t)s_drawn_w + (size_t)x] = 0xFF000000u | ((rb >> 16) * part >> 16) << 16 | (g * part >> 16) << 8 | (rb & 0xFFFF) * part >> 16;
        }
}

/* From here on it is a picture: the dots no longer say what they hide (M3dAs). */
static void Opaque(int band, int bands, void *data)
{
    const size_t n = *(const size_t *)data;
    for (size_t i = n * (size_t)band / (size_t)bands; i < n * (size_t)(band + 1) / (size_t)bands; i++) s_window[i] |= 0xFF000000u;
}

/* The Boy's floor, eased: on stairs the picture's size would jump. */
static float ViewLevel(void)
{
    static float level;
    static int room = -1;
    const Owners *o = &s_now.owners;
    if (s_shown != &s_world_model || !o->count) return 0;
    /* In a scene the camera goes its own way, and what it shows (a balcony, a roof) counts, not where the Boy waits. */
    const float bx = o->o[0].x - (float)s_now.scroll_x, by = o->o[0].y - (float)s_now.scroll_y;
    const int away = bx < -40 || bx > 296 || by < -40 || by > kLines + 60, cx = (s_now.scroll_x + 128) / kM3dNode, cy = (s_now.scroll_y + kLines / 2) / kM3dNode;
    const float to = away && cx >= 0 && cy >= 0 && cx < s_world.nodes_w && cy < s_world.nodes_h ? s_world.low[cy * s_world.nodes_w + cx] : LevelOf(&o->o[0]);
    level = room == s_now.room ? level + (to - level) * Ease(away ? 0.06f : 0.15f) : to;
    room = s_now.room;
    return level;
}

/* At the room's border the game's camera stops, and what is near the picture's edge is drawn larger: the Boy left the picture before he reached the
 * exit. The view goes on with him, just so far that he is no nearer to the edge than the game shows him. Nothing new comes into view: there the
 * 3D picture ends sooner than the game's. */
static void Follow(M3dCamera *c)
{
    enum { kFoot = 98, kSide = 24, kGone = 24, kFade = 40 };      /* pixels: his foot below the middle; his body beside the edge; from the picture's edge on he counts less, and no more */
    static float over_x, over_z;
    static int room = -1;
    const Owners *o = &s_now.owners;
    float to_x = 0, to_z = 0;
    if (c->distance > 0 && o->count) {
        const float x = o->o[0].x - c->x, v = o->o[0].y - c->z, half = c->half_w / c->scale;
        const float out = fmaxf(fmaxf(fabsf(x) - half, fabsf(v) - kLines / 2) - kGone, 0), counts = fmaxf(0, 1 - out / kFade);
        const float seen = v * c->distance / (c->distance - fminf(v, c->distance / 2)), most = fmaxf(kFoot, v);
        if (seen > most) to_z = (v - most * c->distance / (c->distance + most)) * counts;
        const float s = c->distance / (c->distance - fminf(v - to_z, c->distance / 2)), edge = fmaxf(half - kSide, fabsf(x));
        if (fabsf(x) * s > edge) to_x = (x - copysignf(edge / s, x)) * counts;
    }
    const float ease = room == s_now.room ? Ease(0.2f) : 1;
    over_x += (to_x - over_x) * ease, over_z += (to_z - over_z) * ease;
    room = s_now.room;
    c->x += over_x, c->z += over_z;
}

/* While measuring: the holes of a picture, those that lie in the room, and where most of them are. */
static void LogHoles(const M3dCamera *camera, int w, int h, int all)
{
    enum { kRim = 8, kPart = 32, kParts = 16 };
    static int part[kParts * kParts];
    const int dot = kPart * s_drawn_scale;
    int inside = 0, best = 0;
    memset(part, 0, sizeof part);
    for (int y = 0; all && y < h; y++)
        for (int x = 0; x < w; x++) {
            if (s_depth[(size_t)y * (size_t)w + (size_t)x] < 1e8f) continue;
            const float rx = ((float)x - camera->half_w) / camera->scale + camera->x, row = ((float)y - camera->half_h) / camera->scale + camera->z;
            if (rx < kRim || row < kRim || rx >= (float)(s_world.w - kRim) || row >= (float)(s_world.h - kRim)) continue;
            const int i = (y / dot < kParts ? y / dot : kParts - 1) * kParts + (x / dot < kParts ? x / dot : kParts - 1);
            inside++;
            if (++part[i] > part[best]) best = i;
        }
    fprintf(stderr, "[maps3d] holes: %d dots inside, %d in all, most near %.0f,%.0f\n", inside / (s_drawn_scale * s_drawn_scale), all,
            (double)((float)(best % kParts * kPart + kPart / 2) - camera->half_w / camera->scale + camera->x), (double)((float)(best / kParts * kPart + kPart / 2) - camera->half_h / camera->scale + camera->z));
}

/* The lines of the model that is shown instead of its paint, under the characters. */
static void DrawBones(const M3dCamera *camera, int w, int h)
{
    const int known = s_world.room == s_now.room && s_world.measured;
    uint64_t stamp = s_shown == &s_model ? s_built.hash : s_world.built;
    const int part[] = { s_now.room, s_shown == &s_model, s_shown->vertices, known, s_world.built_x, s_world.built_y, s_world.built_flat };
    for (size_t i = 0; i < sizeof part / sizeof *part; i++) stamp = (stamp ^ (uint64_t)(uint32_t)part[i]) * 0x100000001B3u;
    static uint64_t told;
    const uint64_t start = SDL_GetPerformanceCounter();
    const int lines = M3dBonesFind(s_shown, known ? &s_world : NULL, s_shown == &s_model, stamp);
    if (Log() && told != stamp)
        fprintf(stderr, "[maps3d] room $%02X: %d triangles, %d lines of its skeleton in %.1f ms\n", s_now.room, s_shown->vertices / 3, lines,
                1000.0 * (double)(SDL_GetPerformanceCounter() - start) / (double)SDL_GetPerformanceFrequency());
    M3dBonesDraw(s_window, s_depth, w, h, s_drawn_scale, camera, (float)s_now.brightness[31] / 255);
    const M3dFaults *f = M3dBonesFaults();
    if (Log() && told != stamp)
        fprintf(stderr, "[maps3d] room $%02X faults: %d dots see through, %d tears (first at %d,%d), %d jumps (worst %.0f px at %d,%d)\n", s_now.room, f->dots,
                f->tears, f->tear_x, f->tear_row, f->jumps, (double)f->worst, f->x, f->row);
    if (Every() > 1 && told != stamp) M3dBonesTell(stderr);
    told = stamp;
    if (Every() > 1) LogHoles(camera, w, h, f->dots);
}

void SoeMaps3dEndFrame(uint8_t *field, unsigned number)
{
    DebugKeys(number);
    if (!field || !s_now.ready || number % (unsigned)Every()) return;
    uint32_t *px = (uint32_t *)(void *)field;
    s_drawn_w = s_frame_w;
    s_drawn_scale = s_scale;
    const int w = s_drawn_w * s_scale, h = kLines * s_scale;
    Shot("game", px, s_drawn_w, kLines, number);
    const uint64_t start = s_since = SDL_GetPerformanceCounter();
    const int hud_line = SoeHudCapturedFrom();
    ReadSprites(hud_line);
    Wade();
    if (Water()) FindFigures();
    if (!UpdateModel() || !Buffers(w, h)) return;
    Took(kTimeModel);

    const float distance = Distance();
    M3dCamera camera = { (float)(s_now.scroll_x + 128), (float)(s_now.scroll_y + kLines / 2), distance, (float)s_scale,
                               (float)w / 2, (float)h / 2, ViewLevel() };
    Follow(&camera);
    if (!M3dLookAt(s_shown, &camera, w, h)) return;
    if (s_shown == &s_world_model) {
        M3dWorldPaint(&s_world, &s_world_model, s_now.vram, s_now.tiles1, s_now.tiles2, &s_now.colours);
        Took(kTimeModel);
    }
    M3dDraw(distance > 0 && (s_shown == &s_model || s_world.terraces), s_back, s_window, s_depth);
    memset(s_id, kM3dRoom, (size_t)w * (size_t)h);
    const int bones = View() == kM3dBones, painted = !bones && s_world.view != kM3dShape;
    if (bones) DrawBones(&camera, w, h);
    Took(kTimeDraw);
    NameRoom();
    FindHole();
    if (s_lightable) FindLights(&camera);
    DrawSprites(&camera, w, h);
    LogSeen(number, w, h);
    size_t dots = (size_t)w * (size_t)h;
    M3dParallel(Opaque, &dots);
    Took(kTimeSprites);
    if (s_lightable && painted) LightUp(&camera, w, h);
    if (s_world.smoke && painted && s_world.room == s_now.room) DrawSmoke(&camera, w, h);
    if (s_lightable && !s_world.flat && painted && s_world.room == s_now.room) M3dBeamsDraw(s_window, s_depth, w, h, s_drawn_scale, &camera, (float)s_now.brightness[31] / 255);
    if (Airy()) DrawAir(&camera, w, h);
    if (s_now.veil && !s_hole.on && !bones) DrawVeil(w);
    Took(kTimeLight);
    if (s_lightable && View() != kM3dArt) MarkLights(&camera, w, h);
    if (s_lightable) LogLights(number);
    KeepWindows(px, hud_line, w, h);
    s_field = px;
    M3dParallel(Shrink, NULL);
    memcpy(s_after, px, (size_t)s_drawn_w * kLines * 4);
    Took(kTimeRest);
    s_drawn = 1;
    s_drawn_number = number;
    LogTime(SDL_GetPerformanceCounter() - start);
    Shot("field", px, s_drawn_w, kLines, number);
    Shot("window", s_window, w, h, number);
}

int SoeMaps3dPresent(const uint8_t *field, int field_width, int field_height, int drawable_width, int drawable_height,
                     SnesDesktopPresentSurface *out)
{
    (void)drawable_width;
    (void)drawable_height;
    if (!s_drawn || s_drawn_scale < 2 || field_width != s_drawn_w || field_height != kLines) return 0;
    const uint32_t *px = (const uint32_t *)(const void *)field;
    const int n = s_drawn_scale, w = s_drawn_w * n;
    memcpy(s_present, s_window, (size_t)w * (size_t)(kLines * n) * 4);
    /* What the overlay, the labels and the HUD mod drew into the field since lies on top. */
    for (int y = 0; y < kLines; y++)
        for (int x = 0; x < s_drawn_w; x++) {
            const uint32_t c = px[(size_t)y * (size_t)s_drawn_w + (size_t)x];
            if (c == s_after[(size_t)y * (size_t)s_drawn_w + (size_t)x]) continue;
            for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) s_present[(size_t)(y * n + j) * (size_t)w + (size_t)(x * n + i)] = c;
        }
    Shot("present", s_present, w, kLines * n, s_drawn_number);
    *out = (SnesDesktopPresentSurface){ s_present, (size_t)w * 4, w, kLines * n };
    return 1;
}
