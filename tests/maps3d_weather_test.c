/* The weather of the 3D maps by itself (src/soe_maps3d_weather.c), hours of it in a second: what each place gets, that nothing jumps, and that lightning
 * never flickers. No ROM needed. */
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { kHour = 60 * 60 * 60, kJungle = 0x38, kDesert = 0x1B, kCastle = 0x7B, kHut = 0x34, kSwampRoom = 0x65, kNoRoom = -1 };

static int s_faults;
static void Must(int ok, const char *what, double got)
{
    if (!ok) s_faults++;
    printf("%s %s (%.4g)\n", ok ? "ok  " : "FAIL", what, got);
}

static M3dWish Wish(M3dWeatherKind weather, M3dSunKind sun, int thunder)
{
    return (M3dWish){ .weather = weather, .sun = sun, .clouds = 1, .rain = 1, .snow = 1, .thunder = thunder, .fog = 1, .swamp = 1, .bog = 1, .beams = 1, .fireflies = 1, .ants = 1,
                      .insects = 1, .sandstorm = kSandAtTimes, .machines = 1, .sand = 1 };
}

typedef struct Share { double cover, rain, snow, storm, sand, jump, flash_jump; int flashes; } Share;

/* So long in one room: which part of the time it has what, and the largest step from one frame to the next. */
static Share Live(const M3dWish *wish, int room, int frames)
{
    Share s = { 0 };
    static unsigned edge[4096];
    int edges = 0, dark = 1;
    (void)M3dWeatherStep(wish, room, 0, 1);
    M3dSky was = *M3dSkyNow();
    for (int i = 0; i < frames; i++) {
        const M3dSky *k = M3dWeatherStep(wish, room, 0, 1);
        s.cover += k->cover > 0.5f, s.rain += k->rain > 0.1f, s.snow += k->snow > 0.1f, s.storm += k->storm > 0.2f, s.sand += k->sand > 0.4f;
        s.jump = fmax(s.jump, fmax(fabsf(k->cover - was.cover), fmax(fabsf(k->rain - was.rain), fmax(fabsf(k->snow - was.snow), fmax(fabsf(k->sand - was.sand), fmax(fabsf(k->wet - was.wet), fabsf(k->white - was.white)))))));
        s.flash_jump = fmax(s.flash_jump, fabsf(k->flash - was.flash));
        if (dark && k->flash > 0.25f) {
            dark = 0;
            edge[edges++ & 4095] = (unsigned)i;
            int near = 0;
            for (int e = edges - 1; e >= 0 && e > edges - 20; e--) near += (unsigned)i - edge[e & 4095] < 60;
            if (near > s.flashes) s.flashes = near;
        }
        if (k->flash < 0.15f) dark = 1;
        was = *k;
    }
    s.cover /= frames, s.rain /= frames, s.snow /= frames, s.storm /= frames, s.sand /= frames;
    return s;
}

int main(void)
{
#ifdef _WIN32
    _putenv("SOE_MAPS3D_SEED=7");
#else
    setenv("SOE_MAPS3D_SEED", "7", 1);
#endif
    M3dWish changing = Wish(kWeatherChanging, kSunDrawn, kThunderGentle);
    Share jungle = Live(&changing, kJungle, 12 * kHour), desert = Live(&changing, kDesert, 12 * kHour), castle = Live(&changing, kCastle, 12 * kHour), hut = Live(&changing, kHut, kHour);
    Must(jungle.rain > 0.05 && jungle.rain < 0.30, "it rains in the jungle now and then", jungle.rain);
    Must(jungle.cover < 0.5, "and mostly the sun shines", jungle.cover);
    Must(jungle.storm > 0.005 && jungle.storm < 0.2, "a thunderstorm is rare", jungle.storm);
    Must(jungle.snow == 0 && jungle.sand == 0, "no snow and no sand there", jungle.snow + jungle.sand);
    Must(desert.rain == 0 && desert.snow == 0, "no rain on the desert", desert.rain);
    Must(desert.sand > 0.05 && desert.sand < 0.5, "a sandstorm now and then", desert.sand);
    Must(castle.snow > 0.03, "snow round the castle", castle.snow);
    Must(hut.rain == 0 && hut.cover == 0, "no weather in a hut", hut.rain);
    Must(jungle.jump < 0.01 && desert.jump < 0.01 && castle.jump < 0.01, "nothing jumps", fmax(jungle.jump, fmax(desert.jump, castle.jump)));
    Must(jungle.flash_jump < 0.03, "gentle lightning rises slowly", jungle.flash_jump);

    M3dWish storm = Wish(kWeatherStorm, kSunDrawn, kThunderFull);
    const Share full = Live(&storm, kJungle, 2 * kHour);
    Must(full.flashes >= 1 && full.flashes <= 2, "full lightning: at most two flashes in any second", full.flashes);
    storm.thunder = kThunderOff;
    Must(Live(&storm, kJungle, kHour / 4).flash_jump == 0, "no lightning when it is off", 0);

    /* Everything off: the light is what it was. */
    const M3dWish off = Wish(kWeatherOff, kSunDrawn, kThunderOff);
    (void)Live(&off, kSwampRoom, 10);
    M3dLighting l = { .ambient = 0.57f, .sun = 0.45f, .sun_x = -0.45f, .sun_y = 0.78f, .sun_z = 0.435f, .clouds = 0.55f, .power = 0.8f };
    M3dSkyLight(&l);
    Must(l.ambient == 0.57f && l.sun == 0.45f && l.power == 0.8f && l.clouds == 0.55f && l.sun_x == -0.45f && l.sun_y == 0.78f && l.sun_z == 0.435f && l.sky_rgb[0] == 1 && l.sky_rgb[2] == 1 &&
         l.sun_rgb[0] == 1 && !l.wet && !l.snow && !l.flash, "without weather the light stays as it was", l.ambient);

    /* A day passes without a jump, and never so dark that one cannot see. */
    const M3dWish day = Wish(kWeatherClear, kSunDay, kThunderOff);
    float last = -1, step = 0, least = 9;
    for (int i = 0; i < 60 * 60 * 21; i++) {
        (void)M3dWeatherStep(&day, kJungle, 0, 1);
        l = (M3dLighting){ .ambient = 0.57f, .sun = 0.45f, .power = 0.8f };
        M3dSkyLight(&l);
        const float all = l.ambient * l.sky_rgb[1] + l.sun * l.sun_rgb[1] * fmaxf(0, l.sun_y);
        if (last >= 0) step = fmaxf(step, fabsf(all - last));
        least = fminf(least, all), last = all;
    }
    Must(step < 0.01f, "the light of a day never jumps", step);
    Must(least > 0.2f, "the night can be played in", least);

    (void)M3dWeatherStep(&changing, kNoRoom, 0, 1);
    Must(!M3dSkyNow()->busy && !M3dSkyNow()->rain, "no room, no weather", 0);
    int places = 0;
    for (int r = 0; r < 0x7F; r++) places += M3dPlaceOf(r) != kPlacePlain;
    Must(places > 100, "rooms with a place", places);
    printf("%d faults\n", s_faults);
    return s_faults != 0;
}
