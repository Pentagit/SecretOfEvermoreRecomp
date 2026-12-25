/* The snow of the 3D maps by itself (src/soe_maps3d_snow.c), on a small made-up room: it lies on ground and crowns, never on a wall or at a fire, and
 * whoever walks through it leaves prints. No ROM needed. */
#include "soe_maps3d_weather.h"
#include "soe_maps3d_lava.h"
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

enum { kCells = 32, kNodes = kCells * 4, kAll = kNodes * kNodes, kWho = 7 };

static M3dSky s_sky;
static M3dHearth s_pit = { 0x100000, 400, 400, 0, 9, 1, 0 };
static M3dLight s_torch = { .id = 0x20001, .kind = kLightFlame, .age = 10, .x = 100, .y = 2, .z = 400, .r = 1, .g = 0.7f, .b = 0.3f };
const M3dSky *M3dSkyNow(void) { return &s_sky; }
int M3dHearths(const M3dHearth **out) { *out = &s_pit; return 1; }
int M3dLights(const M3dLight **out) { *out = &s_torch; return 1; }
float M3dLavaHeat(float x, float y, float z) { (void)x, (void)y, (void)z; return 0; }
float M3dDrift(float x, float y) { return 0.4f * sinf(x * 0.21f) * cosf(y * 0.17f); }
int M3dTreeAt(int cell) { (void)cell; return 0; }

static int s_faults;
static void Must(int ok, const char *what, double got) { if (!ok) s_faults++; printf("%s %s (%.4g)\n", ok ? "ok  " : "FAIL", what, got); }

static M3dWorld s_world;
static uint8_t s_walk[kAll], s_cover[kAll], s_ground[kAll], s_over[kAll], s_marks[kAll];
static float s_low[kAll], s_high[kAll], s_level[kAll], s_crown[kAll];
static const M3dTile *s_tile1[kCells * kCells], *s_tile2[kCells * kCells];

/* The most (or least) snow on a rectangle of the map. */
static float Snow(int x0, int row0, int x1, int row1, float up, float bright, int least)
{
    float found = least ? 2 : 0;
    for (int row = row0; row < row1; row++)
        for (int x = x0; x < x1; x++) {
            const int i = row / kM3dNode * kNodes + x / kM3dNode;
            const float h = s_cover[i] ? s_high[i] : s_low[i];
            M3dSnow snow;
            (void)M3dSnowAt(&s_world, (float)x + 0.5f, h, (float)row + 0.5f + h, up, bright, &snow);
            found = least ? fminf(found, snow.much) : fmaxf(found, snow.much);
        }
    return found;
}
static float Trodden(int x0, int row0, int x1, int row1)
{
    float most = 0;
    for (int row = row0; row < row1; row++) for (int x = x0; x < x1; x++) { M3dSnow snow; (void)M3dSnowAt(&s_world, (float)x + 0.5f, 0, (float)row + 0.5f, 1, 0, &snow); most = fmaxf(most, snow.trodden); }
    return most;
}

int main(void)
{
    s_world = (M3dWorld){ .cells_w = kCells, .cells_h = kCells, .w = kCells * 16, .h = kCells * 16, .nodes_w = kNodes, .nodes_h = kNodes, .walk = s_walk, .cover = s_cover, .ground = s_ground,
                          .over = s_over, .marks = s_marks, .low = s_low, .high = s_high, .level = s_level, .crown = s_crown, .tile1 = s_tile1, .tile2 = s_tile2, .outdoors = 1, .measured = 1 };
    /* All floor; a cliff 48 high from row 160 to 208, level ground above it; a crown over the floor at 300..364, 260..308. */
    for (int i = 0; i < kAll; i++) {
        const int x = i % kNodes * kM3dNode, row = i / kNodes * kM3dNode;
        s_ground[i] = kM3dFloor, s_walk[i] = 1;
        if (row < 160) s_low[i] = s_level[i] = 48;
        else if (row < 208) s_ground[i] = kM3dWall, s_walk[i] = 0, s_low[i] = (float)(208 - row);
        if (x >= 300 && x < 364 && row >= 260 && row < 308) s_cover[i] = 1, s_over[i] = kM3dCanopy, s_high[i] = 44;
        else s_high[i] = s_low[i];
    }
    s_sky = (M3dSky){ .room = 0x25, .open = 1, .busy = 1, .snow = 1, .white = 1 };
    M3dSnowStep(&s_sky, &s_world);
    Must(Snow(40, 40, 480, 120, 1, 0, 1) > 0.8f, "level ground is white everywhere", Snow(40, 40, 480, 120, 1, 0, 1));
    Must(Snow(40, 168, 480, 200, 0.7f, 0, 0) < 0.02f, "none on a wall", Snow(40, 168, 480, 200, 0.7f, 0, 0));
    Must(Snow(378, 382, 422, 414, 1, 0.1f, 0) < 0.02f, "none on a fire pit that only smokes", Snow(378, 382, 422, 414, 1, 0.1f, 0));
    Must(Snow(90, 390, 110, 406, 1, 0.1f, 0) < 0.02f, "none at a torch", Snow(90, 390, 110, 406, 1, 0.1f, 0));
    Must(Snow(308, 264, 356, 280, 1, 0.08f, 0) > 0.6f, "some on the top of a crown", Snow(308, 264, 356, 280, 1, 0.08f, 0));
    Must(Snow(308, 264, 356, 300, 1, -0.12f, 0) < 0.1f, "its shaded parts stay green", Snow(308, 264, 356, 300, 1, -0.12f, 0));

    Must(Trodden(200, 330, 300, 350) == 0, "untouched before anybody came", 0);
    for (int x = 200; x < 300; x++) M3dSnowTread(&s_world, kWho, (float)x, 340, 0);
    Must(Trodden(200, 330, 300, 350) > 0.9f, "whoever walks leaves prints", Trodden(200, 330, 300, 350));
    for (int x = 370; x < 430; x++) M3dSnowTread(&s_world, kWho + 1, (float)x, 400, 0);
    Must(Trodden(380, 390, 420, 410) < 0.02f, "none where the ground is bare", Trodden(380, 390, 420, 410));
    for (int i = 0; i < 60 * 600; i++) M3dSnowStep(&s_sky, &s_world);
    Must(Trodden(200, 330, 300, 350) < 0.1f, "ten minutes of snow fill them", Trodden(200, 330, 300, 350));
    s_sky.white = s_sky.snow = 0;
    M3dSnowStep(&s_sky, &s_world);
    Must(Snow(40, 40, 480, 120, 1, 0, 0) == 0, "none without snow", Snow(40, 40, 480, 120, 1, 0, 0));
    return s_faults != 0;
}
