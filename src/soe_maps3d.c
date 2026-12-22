/*
 * 3D maps: the mod itself (docs/mods/maps3d.md): when it draws, what it reads, and how the picture is put together.
 *
 *   room       a room with a profile (soe_maps3d_profiles.c) becomes a model, built again whenever a cell of its grid
 *              changes (an opened gourd). Its textures are painted every frame from VRAM and CGRAM: animation and fades
 *              follow by themselves.
 *   camera     the game's scroll, never turned; it only gets depth (option Depth)
 *   characters stay the game's flat sprites. Which of their dots show is the PPU's rule (OAM order, priorities), so
 *              whatever hid a character in the game still hides them; each dot stands above its owner's feet.
 *   windows    BG3 (HUD, dialogue) and sprites without an owner stay where the game put them
 *
 * The field gets the picture at the game's resolution (dumps, screenshots, the other mods draw on it); the window gets it
 * sharper, through the host's present_frame, with whatever the other mods drew since on top.
 *
 * Anything else (menus with other modes, Mode 7, a room being loaded, a room that does not look as its profile says) is left
 * as the game draws it. Test overrides: SOE_MAPS3D=0|1, SOE_MAPS3D_DEPTH=subtle|normal|strong|flat (flat: the game's own
 * projection, unlit: must equal the vanilla picture), SOE_MAPS3D_SCALE=1..4 (dots per game pixel), SOE_MAPS3D_LOG=1,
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
#include "soe_hud.h"
#include "soe_maps3d_model.h"

#define kModPackage "soe.enhancement.maps3d"
#define kModFeature "maps3d"

enum {
    kLines = 224, kMaxScale = 4, kSharpScale = 3,
    kRoomId = 0x0ADB, kCellsW = 0x08EE, kScrollBg2H = 0x0112, kScrollBg2V = 0x0114,
    kAwakeHead = 0x3DDF, kSlotFirst = 0x3DE5, kSlotEnd = 0x4FE5, kBoy = 0x4E89, kDog = 0x4F37,
    kProjectiles = 0x6387, kProjectileCount = 8, kProjectileStride = 44,
    kBoyPortrait = 0x080, kDogPortrait = 0x082,
    kMaxOwners = 48, kRetryFrames = 30,
};

/* ---- options ---------------------------------------------------------------------------------- */

static struct { int on; } s_mod;

static void ModActivate(void) { s_mod.on = 1; }
static void ModReset(void) { s_mod.on = 0; }

SNES_MOD_CONSTRUCTOR(soe_register_maps3d_plugin)
{
    (void)snes_mod_register_reset_callback(ModReset);
    (void)snes_mod_register_presentation_plugin("soe.maps3d", ModActivate);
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
    const char *v = Option("depth", "SOE_MAPS3D_DEPTH", b, sizeof b);
    return !strcmp(v, "flat") ? 0 : !strcmp(v, "subtle") ? 1000 : !strcmp(v, "strong") ? 400 : 600;
}

/* ---- what this frame is drawn with ------------------------------------------------------------ */

/* Someone who has sprites: feet and height in room pixels, the sprite records of the body and the shadow. */
typedef struct Owner { int16_t x, y, z; uint32_t body, shadow; } Owner;
typedef struct Owners { int count; Owner o[kMaxOwners]; } Owners;

static struct {
    int ready, room, scroll_x, scroll_y;
    uint8_t obsel, main;
    uint16_t bg3_map, bg3_tiles, bg3_h, bg3_v;
    uint32_t tiles1, tiles2;
    uint16_t vram[0x8000], cgram[0x100], oam[0x100];
    uint8_t high[0x20], brightness[32];
    M3dColours colours;
    Owners owners;
} s_now;

static Owners s_next_owners;      /* read now, in the picture one frame later (soe_ws_sprites.c, Timing) */
static int s_scale = 1, s_frame_w = 256, s_frame_ok;

static M3dScene s_scene;
static M3dModel s_model;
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

/* An entity: +$06 body, +$09 shadow (24-bit), +$1A/+$1C x, y, +$1E height in 1/16 pixels. */
static void AddEntity(Owners *o, uint32_t e)
{
    if (o->count >= kMaxOwners) return;
    o->o[o->count++] = (Owner){ (int16_t)W(e + 0x1A), (int16_t)W(e + 0x1C), (int16_t)((int16_t)W(e + 0x1E) >> 4), Long(e + 0x06), Long(e + 0x09) };
}

static void ReadOwners(Owners *o)
{
    o->count = 0;
    AddEntity(o, kBoy);
    AddEntity(o, kDog);
    uint16_t e = W(kAwakeHead);
    for (int guard = 0; guard < 40 && e >= kSlotFirst && e < kSlotEnd; guard++, e = W(e + 0x5Eu))
        if (e != kBoy && e != kDog) AddEntity(o, e);
    for (uint32_t p = kProjectiles; p < kProjectiles + kProjectileCount * kProjectileStride; p += kProjectileStride)
        if (W(p + 0x10) && o->count < kMaxOwners)
            o->o[o->count++] = (Owner){ (int16_t)((int16_t)W(p + 0x14) >> 4), (int16_t)((int16_t)W(p + 0x16) >> 4),
                                        (int16_t)((int16_t)W(p + 0x18) >> 4), Long(p + 0x06), 0 };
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

void SoeMaps3dBeginFrame(void)
{
    s_now.ready = 0;
    s_drawn = 0;
    if (!g_ppu || !Enabled()) return;
    s_now.owners = s_next_owners;
    ReadOwners(&s_next_owners);
    /* The field's own mode: BG1 and BG2 with 16x16 tiles, BG3 on top, the maps where the engine keeps them. */
    if (!s_frame_ok || (g_ppu->inidisp & 0x80) || g_ppu->bgmode != 0x39 || g_ppu->bgXsc[0] != 0x00 || g_ppu->bgXsc[1] != 0x04 ||
        (g_ppu->screenEnabled[0] & 3) != 3 || !M3dProfileOf(W(kRoomId))) return;
    s_now.room = W(kRoomId);
    s_now.scroll_x = DrawnScroll(g_ppu->hScroll[1], W(kScrollBg2H));
    s_now.scroll_y = DrawnScroll(g_ppu->vScroll[1], W(kScrollBg2V)) + 1;      /* line 0 of the field is scanline 1 */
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
static int GridIsShown(void)
{
    int cells = 0, same = 0;
    for (int y = 0; y < kLines; y += 16)
        for (int x = 0; x < 256; x += 16) {
            const int cx = (s_now.scroll_x + x) >> 4, cy = (s_now.scroll_y + y) >> 4;
            if (cx < 0 || cy < 0 || cx >= s_scene.cells_w || cy >= s_scene.cells_h) continue;
            const int at = (cy & 31) * 32 + (cx & 31), i = cy * s_scene.cells_w + cx;
            cells++;
            same += s_now.vram[at] == s_scene.bg1[i] && s_now.vram[0x400 + at] == s_scene.bg2[i];
        }
    return cells >= 64 && same * 10 >= cells * 9;
}

static int Log(void) { const char *v = getenv("SOE_MAPS3D_LOG"); return v && atoi(v); }

/* The model of the room as it is now; 0 leaves the frame to the game. */
static int UpdateModel(void)
{
    if (!M3dReadRoom(&s_scene, g_ram) || !GridIsShown()) return 0;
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
    return 1;
}

static int Buffers(int w, int h)
{
    const size_t n = (size_t)w * (size_t)h;
    if (n <= s_window_size) return 1;
    free(s_window); free(s_present); free(s_depth);
    s_window = malloc(n * 4);
    s_present = malloc(n * 4);
    s_depth = malloc(n * sizeof *s_depth);
    s_window_size = s_window && s_present && s_depth ? n : 0;
    return s_window_size != 0;
}

/* ---- sprites and windows ---------------------------------------------------------------------- */

static uint32_t Colour(uint16_t v)
{
    return 0xFF000000u | (uint32_t)s_now.brightness[v & 31] << 16 | (uint32_t)s_now.brightness[v >> 5 & 31] << 8 | s_now.brightness[v >> 10 & 31];
}

static int Round(float v) { return (int)floorf(v + 0.5f); }

static void Fill(int x0, int y0, int x1, int y1, uint32_t c, int w, int h)
{
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    for (int y = y0; y < y1 && y < h; y++) for (int x = x0; x < x1 && x < w; x++) s_window[(size_t)y * (size_t)w + (size_t)x] = c;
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

/* Whose sprite this is: by the sprite records the game drew it from, the previous slot's owner first (an entity's sprites
 * lie side by side in OAM); else the one whose feet are nearest below its middle. -1: the HUD's, a menu's. */
static int OwnerOf(int tile, int x, int y, int size, int before)
{
    if (tile == kBoyPortrait || tile == kDogPortrait) return -1;
    for (int k = before >= 0 ? -1 : 0; k < s_now.owners.count; k++) {
        const int i = k < 0 ? before : k;
        const Owner *o = &s_now.owners.o[i];
        const int ox = o->x - s_now.scroll_x, oy = o->y - s_now.scroll_y;
        for (int slack = 0; slack <= 1; slack++)      /* the drawn camera may be a line off the entity's */
            if (RecordHas(o->body, ox, oy - o->z + slack, x, y, size) || RecordHas(o->shadow, ox, oy + slack, x, y, size)) return i;
    }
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

/* The PPU's sprite picture: per screen dot the CGRAM index, the priority and the owner + 1 of the first sprite there. */
static struct { uint8_t dot[kLines][256], priority[kLines][256], owner[kLines][256]; } s_sprites;

static void ReadSprites(int hud_line)
{
    static const uint8_t kSizes[8][2] = { { 8, 16 }, { 8, 32 }, { 8, 64 }, { 16, 32 }, { 16, 64 }, { 32, 64 }, { 16, 32 }, { 16, 32 } };
    const uint32_t first = (uint32_t)(s_now.obsel & 7) << 13, second = first + ((uint32_t)((s_now.obsel & 0x18) + 8) << 9);
    memset(&s_sprites, 0, sizeof s_sprites);
    if (!(s_now.main & 0x10)) return;
    int owner = -1;
    for (int i = 0; i < 128; i++) {
        const uint16_t pos = s_now.oam[2 * i], attr = s_now.oam[2 * i + 1];
        const int hi = s_now.high[i >> 2] >> ((i & 3) * 2), size = kSizes[s_now.obsel >> 5][hi >> 1 & 1], tile = attr & 0x1FF;
        const int x = (pos & 255) - (hi & 1 ? 256 : 0), y = pos >> 8;
        /* The HUD mod took the portraits: it draws them itself. */
        if ((tile == kBoyPortrait || tile == kDogPortrait) && y >= hud_line) continue;
        if (y >= kLines && y < 240) continue;
        owner = OwnerOf(tile, x, y >= 240 ? y - 256 : y, size, owner);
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
            }
        }
    }
}

/* A sprite dot's colour, 0 where the room covers it. Mode 1: OBJ3, BG1 high, BG2 high, OBJ2, BG1 low, BG2 low, OBJ1,
 * OBJ0. In a window's glow BG2 covers a character and colour math adds them back onto it: they stand in the light. */
static uint32_t SpriteColour(int sx, int sy)
{
    const int priority = s_sprites.priority[sy][sx];
    const uint16_t own = s_now.cgram[s_sprites.dot[sy][sx]];
    const int x = sx + s_now.scroll_x, y = sy + s_now.scroll_y;
    if (priority == 3 || x < 0 || y < 0 || x >= s_scene.w || y >= s_scene.h) return Colour(own);
    const int cell = (y >> 4) * s_scene.cells_w + (x >> 4);
    const size_t o = (size_t)y * (size_t)s_scene.w + (size_t)x;
    const int one = s_scene.dots1[o] != 0, two = s_scene.dots2[o] != 0;
    if (one && (s_scene.bg1[cell] & 0x2000)) return 0;
    const int over_bg1 = priority == 2 || !one;
    if (two && (s_scene.bg2[cell] & 0x2000))
        return over_bg1 && M3dGlows(&s_now.colours, 0x10)
            ? Colour(M3dAdd(s_now.cgram[s_scene.dots2[o]], own, s_now.colours.cgadsub & 0x40)) : 0;
    return priority == 2 || (!one && !two) ? Colour(own) : 0;
}

static void DrawSprites(const M3dCamera *camera, int w, int h)
{
    const int n = s_drawn_scale, extra = (s_drawn_w - 256) / 2;
    for (int sy = 0; sy < kLines; sy++)
        for (int sx = 0; sx < 256; sx++) {
            const uint32_t colour = s_sprites.dot[sy][sx] ? SpriteColour(sx, sy) : 0;
            if (!colour) continue;
            const int owner = s_sprites.owner[sy][sx] - 1;
            if (owner < 0) {
                Fill((sx + extra) * n, sy * n, (sx + extra + 1) * n, (sy + 1) * n, colour, w, h);
                continue;
            }
            /* Above the feet the dot stands upright there; below them (a shadow) it lies on the ground. */
            const float x = (float)(sx + s_now.scroll_x), row = (float)(sy + s_now.scroll_y), feet = s_now.owners.o[owner].y;
            const float z0 = fmaxf(row, feet), z1 = fmaxf(row + 1, feet);
            float x0, y0, x1, y1, unused, d;
            M3dProject(camera, x, z0 - row, z0, &x0, &y0, &d);
            /* The right edge at the top edge's depth, so it is the next dot's left edge: else holes, a black grid. */
            M3dProject(camera, x + 1, z0 - row, z0, &x1, &unused, &d);
            M3dProject(camera, x, z1 - row - 1, z1, &unused, &y1, &d);
            Fill(Round(x0), Round(y0), Round(x1), Round(y1), colour, w, h);
        }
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
            Fill((sx + extra) * n, sy * n, (sx + extra + 1) * n, (sy + 1) * n, field[(size_t)sy * (size_t)s_drawn_w + (size_t)(sx + extra)], w, h);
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
        return;
    }
}

/* SOE_MAPS3D_LOG: what a drawn frame costs, every 100 of them. */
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
    sum = worst = 0;
    n = 0;
}

/* The window's picture at the game's resolution: each dot the mean of its block. */
static void Shrink(uint32_t *field, int n)
{
    const int w = s_drawn_w * n;
    for (int y = 0; y < kLines; y++)
        for (int x = 0; x < s_drawn_w; x++) {
            unsigned r = 0, g = 0, b = 0;
            for (int j = 0; j < n; j++)
                for (int i = 0; i < n; i++) {
                    const uint32_t c = s_window[(size_t)(y * n + j) * (size_t)w + (size_t)(x * n + i)];
                    r += c >> 16 & 255, g += c >> 8 & 255, b += c & 255;
                }
            const unsigned k = (unsigned)(n * n);
            field[(size_t)y * (size_t)s_drawn_w + (size_t)x] = 0xFF000000u | r / k << 16 | g / k << 8 | b / k;
        }
}

void SoeMaps3dEndFrame(uint8_t *field, unsigned number)
{
    if (!field || !s_now.ready) return;
    uint32_t *px = (uint32_t *)(void *)field;
    s_drawn_w = s_frame_w;
    s_drawn_scale = s_scale;
    const int w = s_drawn_w * s_scale, h = kLines * s_scale;
    Shot("game", px, s_drawn_w, kLines, number);
    const uint64_t start = SDL_GetPerformanceCounter();
    if (!UpdateModel() || !Buffers(w, h)) return;

    const float distance = Distance();
    const M3dCamera camera = { (float)(s_now.scroll_x + 128), (float)(s_now.scroll_y + kLines / 2), distance, (float)s_scale,
                               (float)w / 2, (float)h / 2 };
    const int hud_line = SoeHudCapturedFrom();
    /* Around the model: what surrounds the room in the game, the picture's corner. */
    M3dDraw(&s_model, &camera, distance > 0, 0xFF000000u | s_pictures[0], s_window, s_depth, w, h);
    ReadSprites(hud_line);
    DrawSprites(&camera, w, h);
    KeepWindows(px, hud_line, w, h);
    Shrink(px, s_scale);
    memcpy(s_after, px, (size_t)s_drawn_w * kLines * 4);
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
