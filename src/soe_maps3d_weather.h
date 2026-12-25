/*
 * 3D maps, weather and air (docs/renderer/weather.md): what the sky does over a room, and what hangs, falls, flies and crawls in it.
 * Drawing only: nothing here is known to the game.
 */
#ifndef SOE_MAPS3D_WEATHER_H
#define SOE_MAPS3D_WEATHER_H

#include "soe_maps3d_light.h"

/* What kind of place a room is: it says which weather, which air and which creatures it can have. */
typedef enum M3dPlace { kPlacePlain, kPlaceTown, kPlaceJungle, kPlaceVillage, kPlaceSwamp, kPlaceBog, kPlaceVolcano, kPlaceDesert, kPlaceCoast,
                        kPlaceCity, kPlaceForest, kPlaceCastle, kPlaceHall, kPlaceCave, kPlaceDamp, kPlaceDome, kPlaceStation, kPlaces } M3dPlace;
M3dPlace M3dPlaceOf(int room);
int M3dSkyOver(int room);        /* rain can fall into it */

typedef enum { kWeatherOff, kWeatherChanging, kWeatherClear, kWeatherCloudy, kWeatherRain, kWeatherStorm, kWeatherSnow, kWeathers } M3dWeatherKind;
typedef enum { kSunDrawn, kSunDay, kSunMorning, kSunNoon, kSunEvening, kSunNight, kSuns } M3dSunKind;
enum { kThunderOff, kThunderGentle, kThunderFull };
enum { kSandNever, kSandAtTimes, kSandAlways };

/* What the player wants (options of the mod). */
typedef struct M3dWish {
    M3dWeatherKind weather;
    M3dSunKind sun;
    int clouds, rain, snow, thunder;                 /* what the changing weather may bring */
    int fog, swamp, bog, beams, fireflies, ants, insects, sandstorm, machines, sand;
} M3dWish;

/* The sky of this frame. Parts of one, eased from frame to frame. */
typedef struct M3dSky {
    M3dWish wish;
    M3dPlace place;
    int room, open;              /* rain can fall here */
    int busy;                    /* anything at all is switched on */
    float cover, rain, storm, snow, sand;
    float wet, white;            /* how wet the ground is, how much snow lies */
    float wind;                  /* pixels a frame, to the east */
    float flash, flash_x;        /* lightning, and from which side */
    float night;                 /* 0 by day */
    float level[3];              /* how bright something under the open sky is, per colour */
    float day[3];                /* what comes through a window, 1 as the game has it */
    float fade;                  /* the game's own brightness */
    unsigned time;               /* frames since the start */
} M3dSky;

/* A frame further. Before the lights are looked for. */
const M3dSky *M3dWeatherStep(const M3dWish *wish, int room, int veil, float fade);
const M3dSky *M3dSkyNow(void);
/* Changes the light the room would have without weather into what the sky makes of it. */
void M3dSkyLight(M3dLighting *l);

/* ---- soe_maps3d_air.c: fog, mist, blown sand, beams of light. Per place in the picture ---- */

/* What this frame's air is. 0: clear, M3dAirOver need not be asked. */
int M3dAirFind(const M3dSky *sky, const M3dWorld *w, const M3dCamera *c, const M3dLighting *l);
/* `lit`: what a place gets of its own colour, r g b, and what is laid over it, r g b. open: how much of the sun reaches it. */
/* How much of it is before a place: soft, so what lies between two near places is between them too. Then laid over the light there. */
typedef struct M3dAir { float fog, dust, shaft, spot; } M3dAir;
M3dAir M3dAirAt(float x, float y, float z);
void M3dAirOver(const M3dAir *air, float x, float y, float z, float open, int water, float *lit);
/* Smooth noise that repeats every 256: -1 to 1, most of it near 0. */
float M3dDrift(float x, float y);
/* How deep a puddle is, 0 to 1. up: how level the ground is there. */
float M3dPuddle(const M3dWorld *w, float x, float y, float z, float up);

/* ---- soe_maps3d_snow.c: where snow lies, how thick, and the prints in it ---- */

/* much: 0 to 1 of the ground is hidden; its slope; how far a foot went in; thaw: how much melted here. */
typedef struct M3dSnow { float much, across, down, trodden, thaw; } M3dSnow;
void M3dSnowStep(const M3dSky *sky, const M3dWorld *w);      /* after the lights of the frame before: fires melt it */
void M3dSnowTread(const M3dWorld *w, int who, float x, float row, int paws);
/* bright: how much lighter the drawing is there than around it: leaves bear it where they catch the light. 0: there is no snow in this room. */
int M3dSnowAt(const M3dWorld *w, float x, float y, float z, float up, float bright, M3dSnow *out);

/* ---- soe_maps3d_motes.c: what falls, drifts and sparks ---- */

typedef struct M3dCanvas { uint32_t *px; const float *depth; int w, h, n; const M3dCamera *c; const M3dSky *sky; } M3dCanvas;
void M3dMotesStep(const M3dSky *sky, const M3dWorld *w, const M3dCamera *c);      /* also names the lights among them */
void M3dMotesDraw(const M3dCanvas *v);
/* For whoever draws small things over the finished picture. (x, y, z) in the room; colours 0 to 255; `d` as M3dProject gives it. */
void M3dDab(const M3dCanvas *v, int x, int y, float d, const float rgb[3], float part);          /* one dot of the window, mixed */
void M3dGlow(const M3dCanvas *v, float x, float y, float z, float radius, const float rgb[3], float much);      /* added, round and soft */
void M3dPuff(const M3dCanvas *v, float x, float y, float z, float radius, const float rgb[3], float part);      /* mixed, round and soft */
/* How high the ground, or what stands on it, reaches at (x, z). */
float M3dLands(const M3dWorld *w, float x, float z);
float M3dChance(void);           /* 0 to 1 */

/* ---- soe_maps3d_fauna.c: ants, and what flies ---- */

typedef struct M3dWalker { float x, z, vx, vz; } M3dWalker;
void M3dFaunaStep(const M3dSky *sky, const M3dWorld *w, const M3dCamera *c, const M3dWalker *walker, int walkers);
void M3dFaunaDraw(const M3dCanvas *v);

/* ---- soe_maps3d_sand.c: sand that gives way ---- */

void M3dSandStep(const M3dSky *sky, const M3dWorld *w, const M3dCamera *c, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram);
/* Someone (`who`) stands at a map pixel; paws: four small feet instead of two. */
void M3dSandTread(const M3dWorld *w, int who, float x, float row, int paws);
/* The slope of the sand at a map pixel and how deep it is pressed in; 0 where there is none. */
int M3dSandSlope(float x, float row, float *across, float *down, float *deep);

#endif
