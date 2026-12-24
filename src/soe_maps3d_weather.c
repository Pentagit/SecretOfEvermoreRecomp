/*
 * 3D maps, weather (docs/renderer/weather.md): one front of weather goes over the whole world, and each kind of place makes its own of it. The
 * sun has fixed states or goes round. Both end up in the numbers the light is traced with.
 */
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Every room, 0x00 to 0x7E, 16 a row. Capitals lie under the open sky.
 *   . a picture, a test map   T town   J jungle   V village   W swamp   B bog   L volcano   D desert and ruins   C coast   N Nobilia
 *   F dark forest   G castles, outside   h halls and houses   k caves and ruins, dry   q the same, damp   d dome   s station   l volcano, inside */
static const char kPlaceOf[] =
    "sWTTCDDCNNNNhhhh" "hhqFh.kkkGqDNNkF" "FFFkkVJDkkkDkkkD" "hTTVhkJGJGNlllll"
    "WJssdsssssskNhGC" ".hL.skkkkDWJJGhh" "h.GhkWWBCL.CGqhh" "GhhqqqGhhqGGGhs";
_Static_assert(sizeof kPlaceOf == 0x80, "a letter per room");

M3dPlace M3dPlaceOf(int room)
{
    if (room < 0 || room > 0x7E) return kPlacePlain;
    switch (kPlaceOf[room]) {
    case 'T': return kPlaceTown;
    case 'J': return kPlaceJungle;
    case 'V': return kPlaceVillage;
    case 'W': return kPlaceSwamp;
    case 'B': return kPlaceBog;
    case 'L': case 'l': return kPlaceVolcano;
    case 'D': return kPlaceDesert;
    case 'C': return kPlaceCoast;
    case 'N': return kPlaceCity;
    case 'F': return kPlaceForest;
    case 'G': return kPlaceCastle;
    case 'h': return kPlaceHall;
    case 'k': return kPlaceCave;
    case 'q': return kPlaceDamp;
    case 'd': return kPlaceDome;
    case 's': return kPlaceStation;
    default: return kPlacePlain;
    }
}

int M3dSkyOver(int room) { return room >= 0 && room <= 0x7E && kPlaceOf[room] >= 'A' && kPlaceOf[room] <= 'Z'; }

/* How bad the front has to be, 0 to 1, until clouds close, rain falls, thunder comes; 2: never. Then until sand is blown. */
typedef struct Taste { float clouds, rain, storm, sand; } Taste;
static const Taste kTaste[kPlaces] = {
    [kPlaceTown] = { 0.40f, 0.58f, 0.84f, 2 }, [kPlaceJungle] = { 0.45f, 0.60f, 0.85f, 2 }, [kPlaceVillage] = { 0.45f, 0.60f, 0.82f, 2 },
    [kPlaceSwamp] = { 0.25f, 0.50f, 0.88f, 2 }, [kPlaceBog] = { 0.25f, 0.62f, 0.90f, 2 }, [kPlaceVolcano] = { 0.50f, 2, 2, 2 },
    [kPlaceDesert] = { 0.80f, 2, 2, 0.55f }, [kPlaceCoast] = { 0.50f, 0.70f, 0.90f, 2 }, [kPlaceCity] = { 0.50f, 0.72f, 0.92f, 2 },
    [kPlaceForest] = { 0.25f, 0.52f, 0.70f, 2 }, [kPlaceCastle] = { 0.30f, 0.52f, 0.74f, 2 },
};

/* The sun's states: the way to it, its colour and strength against the game's own, the sky's colour and strength, and how much more lamps show. */
typedef struct Hour { float at, x, y, z, sun[3], much, sky[3], fill, lamps, night; } Hour;
static const Hour kHours[kSuns] = {
    [kSunDrawn]   = { 0, -0.45f, 0.78f, 0.435f, { 1, 0.97f, 0.88f }, 1, { 1, 1, 1 }, 1, 1, 0 },
    [kSunMorning] = { 0, 0.70f, 0.46f, 0.545f, { 1.16f, 0.90f, 0.74f }, 1.55f, { 0.88f, 0.88f, 1.06f }, 0.92f, 1, 0 },
    [kSunNoon]    = { 0, -0.20f, 0.94f, 0.28f, { 1.04f, 1.02f, 0.94f }, 1.12f, { 1, 1.01f, 1.05f }, 1.02f, 0.95f, 0 },
    [kSunEvening] = { 0, -0.78f, 0.40f, 0.48f, { 1.34f, 0.84f, 0.48f }, 1.75f, { 0.90f, 0.78f, 0.96f }, 0.84f, 1.1f, 0.25f },
    [kSunNight]   = { 0, 0.42f, 0.78f, 0.465f, { 0.46f, 0.62f, 1.10f }, 0.62f, { 0.40f, 0.50f, 0.88f }, 0.70f, 1.35f, 1 },
};
/* A day of its own, by those states and what lies between them: the light goes before it changes sides. */
static const Hour kDay[] = {
    { 0.00f, 0.86f, 0.24f, 0.45f, { 1.20f, 0.72f, 0.62f }, 0, { 0.62f, 0.62f, 0.94f }, 0.78f, 1.2f, 0.6f },
    { 0.10f, 0.70f, 0.46f, 0.545f, { 1.16f, 0.90f, 0.74f }, 1.55f, { 0.88f, 0.88f, 1.06f }, 0.92f, 1, 0 },
    { 0.34f, -0.20f, 0.94f, 0.28f, { 1.04f, 1.02f, 0.94f }, 1.12f, { 1, 1.01f, 1.05f }, 1.02f, 0.95f, 0 },
    { 0.60f, -0.78f, 0.40f, 0.48f, { 1.34f, 0.84f, 0.48f }, 1.75f, { 0.90f, 0.78f, 0.96f }, 0.84f, 1.1f, 0.25f },
    { 0.68f, -0.88f, 0.20f, 0.43f, { 1.30f, 0.60f, 0.42f }, 0, { 0.62f, 0.54f, 0.92f }, 0.76f, 1.25f, 0.7f },
    { 0.681f, 0.42f, 0.78f, 0.465f, { 0.46f, 0.62f, 1.10f }, 0, { 0.62f, 0.54f, 0.92f }, 0.76f, 1.25f, 0.7f },
    { 0.75f, 0.42f, 0.78f, 0.465f, { 0.46f, 0.62f, 1.10f }, 0.62f, { 0.40f, 0.50f, 0.88f }, 0.70f, 1.35f, 1 },
    { 0.93f, 0.42f, 0.78f, 0.465f, { 0.46f, 0.62f, 1.10f }, 0.62f, { 0.40f, 0.50f, 0.88f }, 0.70f, 1.35f, 1 },
    { 0.999f, 0.42f, 0.78f, 0.465f, { 0.46f, 0.62f, 1.10f }, 0, { 0.62f, 0.62f, 0.94f }, 0.78f, 1.2f, 0.6f },
};
enum { kDayFrames = 60 * 60 * 20, kStrikes = 8 };

static M3dSky s_sky;
static struct {
    int started;
    float front, to;             /* 0 fine, 1 the worst; where it goes */
    int stay;                    /* frames until it goes elsewhere */
    int snows;                   /* where it can snow, this front brings snow */
    int next, since;             /* frames to the next lightning; since the last one */
    float hard;                  /* how near that was */
    Hour hour;
    float outside[2];            /* clouds and lightning out there, for windows */
    float gust;
    uint32_t seed;
} s;

static float Chance(void) { s.seed = s.seed * 1664525u + 1013904223u; return (float)(s.seed >> 8) / 16777216.0f; }
static float Mix(float a, float b, float t) { return a + (b - a) * t; }
static float Over(float v, float from, float wide) { return M3dSmoothstep((v - from) / wide); }
static float To(float now, float to, float step) { return now < to ? fminf(to, now + step) : fmaxf(to, now - step); }

const M3dSky *M3dSkyNow(void) { return &s_sky; }

static Hour HourNow(M3dSunKind sun, unsigned time)
{
    if (sun != kSunDay) return kHours[sun];
    const float t = fmodf((float)(time % kDayFrames) / kDayFrames + 0.12f, 1);
    int i = 0;
    while (i + 1 < (int)(sizeof kDay / sizeof *kDay) && kDay[i + 1].at <= t) i++;
    const Hour *a = &kDay[i], *b = i + 1 < (int)(sizeof kDay / sizeof *kDay) ? &kDay[i + 1] : &kDay[0];
    const float k = M3dSmoothstep((t - a->at) / fmaxf(1e-3f, (b == kDay ? 1 : b->at) - a->at));
    Hour h = *a;
    const float *from = &a->x, *to = &b->x;
    float *out = &h.x;
    for (int n = 0; n < (int)((sizeof(Hour) - sizeof(float)) / sizeof(float)); n++) out[n] = Mix(from[n], to[n], k);
    const float len = sqrtf(h.x * h.x + h.y * h.y + h.z * h.z);
    h.x /= len, h.y /= len, h.z /= len;
    return h;
}

/* The front: it stays a few minutes, then moves on, mostly to something mild. */
static void Front(void)
{
    if (--s.stay <= 0) {
        const float bad = Chance();
        s.to = bad < 0.55f ? 0.35f * Chance() : bad < 0.86f ? 0.45f + 0.3f * Chance() : 0.78f + 0.22f * Chance();
        s.stay = 60 * (100 + (int)(140 * Chance()));
        if (s.front < 0.45f) s.snows = Chance() < 0.5f;
    }
    s.front = To(s.front, s.to, 1.0f / (60 * 40));
}

/* Lightning: a flash, mostly a second one right after, then darkness for some seconds. Gentle: a slow glow instead, never sudden. */
static void Lightning(void)
{
    s.since++;
    if (s_sky.storm > 0.2f && s_sky.wish.thunder != kThunderOff && --s.next <= 0) {
        s.next = (int)(60 * (4 + 12 * Chance())), s.since = 0, s.hard = 0.45f + 0.55f * Chance() * s_sky.storm, s_sky.flash_x = Chance() < 0.5f ? -1 : 1;
    }
    const float t = (float)s.since;
    if (s_sky.wish.thunder == kThunderFull) {
        const float second = t > 9 ? expf(-(t - 9) / 11) * 0.8f : 0;
        s_sky.flash = s.hard * (expf(-t / 4.5f) + second);
    } else s_sky.flash = t < 90 ? 0.20f * s.hard * sinf(t / 90 * 3.1416f) : 0;
    if (s_sky.flash < 0.004f || s_sky.wish.thunder == kThunderOff) s_sky.flash = 0;
}

const M3dSky *M3dWeatherStep(const M3dWish *wish, int room, int veil, float fade)
{
    if (!s.started) {
        const char *seed = getenv("SOE_MAPS3D_SEED");
        s.started = 1, s.seed = seed ? (uint32_t)strtoul(seed, NULL, 10) : (uint32_t)time(NULL), s.next = 120, s.since = 1 << 20;
        s.stay = 60 * 150, s.front = s.to = 0.15f;
        for (int i = 0; i < 4; i++) (void)Chance();
    }
    const int entered = room != s_sky.room || !s_sky.time, other = entered || memcmp(&s_sky.wish, wish, sizeof *wish);
    s_sky.time++;
    s_sky.wish = *wish, s_sky.room = room, s_sky.place = veil ? kPlacePlain : M3dPlaceOf(room), s_sky.open = !veil && M3dSkyOver(room), s_sky.fade = fade;
    s_sky.busy = s_sky.place != kPlacePlain;
    Front();

    /* What this place makes of the front, or what the player chose. */
    const int inside = !s_sky.open;
    const Taste *t = &kTaste[inside ? kPlaceCastle : s_sky.place];
    const float f = s.front;
    float cover = 0, rain = 0, storm = 0, snow = 0, sand = 0;
    switch (wish->weather) {
    case kWeatherChanging:
        cover = Over(f, t->clouds, 0.15f), rain = wish->rain || (wish->snow && s_sky.place == kPlaceCastle) ? Over(f, t->rain, 0.15f) : 0, storm = wish->rain ? Over(f, t->storm, 0.08f) : 0;
        if (s_sky.place == kPlaceCastle && wish->snow && (s.snows || !wish->rain)) snow = rain, rain = storm = 0, cover = fminf(cover, 0.62f);
        break;
    case kWeatherCloudy: cover = 1; break;
    case kWeatherRain: cover = 1, rain = 0.75f; break;
    case kWeatherStorm: cover = 1, rain = 1, storm = 1; break;
    case kWeatherSnow: cover = 0.62f, snow = 1; break;
    default: break;
    }
    if (s_sky.place == kPlaceDesert && !rain && !snow) sand = wish->sandstorm == kSandAlways ? 0.85f : wish->sandstorm == kSandAtTimes ? 0.10f + 0.8f * Over(f, t->sand, 0.2f) : 0;
    if (s_sky.place == kPlacePlain) cover = rain = storm = snow = sand = 0;
    /* A room one comes into has had this weather for a while. */
    const float step = other ? 1 : 1.0f / 240;
    s.outside[0] = To(s.outside[0], cover, step);
    s_sky.cover = inside ? 0 : s.outside[0], s_sky.storm = To(s_sky.storm, storm, step), s_sky.sand = inside ? 0 : To(s_sky.sand, sand, step);
    s_sky.rain = inside ? 0 : To(s_sky.rain, rain, step), s_sky.snow = inside ? 0 : To(s_sky.snow, snow, step);
    s_sky.wet = inside ? 0 : other ? s_sky.rain : To(s_sky.wet, s_sky.rain > 0.05f ? fminf(1, s_sky.rain * 1.3f) : 0, s_sky.rain > 0.05f ? 1.0f / 500 : 1.0f / 2400);
    s_sky.white = inside ? 0 : other ? s_sky.snow : To(s_sky.white, s_sky.snow > 0.05f ? s_sky.snow : 0, s_sky.snow > 0.05f ? 1.0f / 1200 : 1.0f / 1800);
    /* Wind: a breeze that swells and dies down, harder in a storm. */
    s.gust += (Chance() - 0.5f) * 0.03f - s.gust * 0.004f;
    s_sky.wind = 0.25f + M3dClamp(s.gust, -0.4f, 0.4f) + 0.7f * s_sky.rain + 0.9f * s_sky.storm + 0.4f * s_sky.snow + 5.5f * s_sky.sand;
    Lightning();
    s.outside[1] = s_sky.flash;
    if (inside) s_sky.flash = 0;

    s.hour = HourNow(wish->sun, s_sky.time);
    /* The dark forest is painted as a night already. */
    if (s_sky.place == kPlaceForest && wish->sun != kSunDrawn) {
        const Hour *own = &kHours[kSunDrawn];
        for (int k = 0; k < 3; k++) s.hour.sky[k] = Mix(s.hour.sky[k], own->sky[k], 0.5f);
        s.hour.fill = Mix(s.hour.fill, 1, 0.6f);
    }
    s_sky.night = s.hour.night;
    /* A window shows what is out there: grey light under clouds, the sky's colour at night, a flash. */
    for (int k = 0; k < 3; k++) {
        static const float kGrey[3] = { 0.52f, 0.62f, 0.74f }, kFlash[3] = { 1.6f, 1.9f, 2.3f };
        const float hour = wish->sun == kSunDrawn ? 1 : Mix(s.hour.sun[k], s.hour.sky[k] * 0.45f, s.hour.night);
        s_sky.day[k] = hour * Mix(1, kGrey[k], s.outside[0]) + kFlash[k] * s.outside[1];
    }
    return &s_sky;
}

void M3dSkyLight(M3dLighting *l)
{
    const M3dSky *k = &s_sky;
    const Hour *h = &s.hour;
    for (int c = 0; c < 3; c++) l->sun_rgb[c] = kHours[kSunDrawn].sun[c], l->sky_rgb[c] = 1;
    l->flash = l->wet = l->snow = 0;
    if (k->busy && (l->sun > 0 || k->open)) {
        const float sun = l->sun;
        l->sun_x = h->x, l->sun_y = h->y, l->sun_z = h->z;
        for (int c = 0; c < 3; c++) l->sun_rgb[c] = h->sun[c], l->sky_rgb[c] = h->sky[c];
        /* Where the picture is too dark for a sun of its own (deep jungle), its colour is in the light from everywhere. */
        for (int c = 0; c < 3 && sun <= 0; c++) l->sky_rgb[c] = Mix(h->sky[c], h->sun[c] / kHours[kSunDrawn].sun[c], 0.4f);
        l->sun = sun * h->much * (1 - 0.88f * k->cover) * (1 - 0.45f * k->sand);
        l->ambient = l->ambient * (sun > 0 ? h->fill : Mix(h->fill, 1, 0.55f)) * (sun > 0 ? 1 : 1 - 0.16f * k->cover - 0.08f * k->storm) + sun * h->fill * (0.42f * k->cover * (1 - 0.35f * k->storm) + 0.35f * k->sand);
        l->power *= Mix(h->lamps, fmaxf(h->lamps, 1.12f), k->cover);
        l->clouds *= 1 - k->cover;
        static const float kGrey[3] = { 0.90f, 0.97f, 1.08f }, kDust[3] = { 1.12f, 0.98f, 0.76f };
        for (int c = 0; c < 3; c++) l->sky_rgb[c] *= Mix(1, kGrey[c], k->cover) * Mix(1, kDust[c], k->sand);
    }
    if (k->busy && k->open) l->flash = k->flash, l->flash_x = k->flash_x, l->wet = k->wet, l->snow = k->white;
    for (int c = 0; c < 3; c++) s_sky.level[c] = l->ambient * l->sky_rgb[c] + 0.8f * l->sun * l->sun_rgb[c] + 0.8f * l->flash;
}
