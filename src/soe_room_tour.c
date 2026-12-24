/*
 * Room tour (docs/mods/room-tour.md). This CHANGES the game: an ordinary plugin, active only while the launcher's
 * "Room tour" feature is on, and the game is untouched until the first press.
 *
 * The ^ key (left of 1) goes to the next of the ticked rooms at (10, 10), all 127 unless some are unticked, in the
 * order one plays them or shuffled; Shift held is no clip.
 *
 * The way there is a script of the mod's own in a script slot: fade out, free the party, load the room. From the first
 * press on every room's enter script is the one the ROM's own end with: the standard fade-in (global script 0x36,
 * Everscript's fade_in(), which also gives the party back to the player), then the end. So nobody is placed, no scene
 * plays, and a room behind a door is as empty as one of the tour. Only the table of enter scripts in the loaded copy of
 * the ROM changes; it is put back when the game is reset or a save state is loaded.
 *
 * SOE_ROOM_TOUR=0 switches it off, =1 on without the launcher. SOE_ROOM_TOUR_KEYS=<first>-<last>:<n|c>,... holds a key
 * in a run without a keyboard: n next room, c no clip, in field ticks since the start. SOE_ROOM_TOUR_FIRST=<n> begins with the
 * n-th room of the list; SOE_ROOM_TOUR_SEED=<n> makes the shuffle repeatable.
 */
#include "soe_room_tour.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "common_rtl.h"
#include "desktop/sdl_compat.h"
#include "mod_runtime.h"
#include "snes_osd.h"
#include "soe_start_script.h"

/* Every room once, act 0 to act 4, each act in the order of the rooms list in the everscript extension.
 * The launcher's checkboxes are the manifest's options act_<n> and room_<hex>; tests/room-tour.test.mts holds the two together. */
static const uint8_t kRooms[] = {
    0x15, 0x61, 0x31, 0x02, 0x32, 0x03,

    0x38, 0x33, 0x34, 0x5C, 0x25, 0x51, 0x26, 0x5B, 0x59, 0x67, 0x16, 0x17, 0x18, 0x5A, 0x41, 0x27,
    0x69, 0x52, 0x50, 0x66, 0x65, 0x01, 0x3C, 0x3B, 0x3D, 0x3E, 0x3F, 0x36,

    0x53, 0x6A, 0x0A, 0x08, 0x09, 0x1E, 0x1D, 0x4C, 0x0B, 0x4D, 0x3A, 0x0C, 0x1C, 0x1B, 0x6B, 0x05,
    0x07, 0x4F, 0x2E, 0x68, 0x30, 0x04, 0x2F, 0x06, 0x64, 0x55, 0x56, 0x57, 0x58, 0x2B, 0x29, 0x23,
    0x24, 0x2C, 0x2D, 0x28, 0x2A, 0x4B, 0x6D, 0x35,

    0x12, 0x13, 0x40, 0x37, 0x20, 0x1F, 0x22, 0x21, 0x6C, 0x76, 0x7B, 0x7C, 0x7D, 0x4E, 0x62, 0x63,
    0x19, 0x1A, 0x74, 0x0D, 0x0F, 0x11, 0x10, 0x14, 0x39, 0x0E, 0x5D, 0x5E, 0x5F, 0x60, 0x6E, 0x6F,
    0x70, 0x71, 0x72, 0x73, 0x75, 0x79, 0x7A, 0x78, 0x77,

    0x46, 0x48, 0x44, 0x00, 0x43, 0x45, 0x47, 0x42, 0x54, 0x7E, 0x49, 0x4A,
};

enum {
    kRoomCount = sizeof kRooms,
    kX = 10, kY = 10,                             /* where the party lands, in 8-pixel units */
    kBoy = 0x4E89, kDog = 0x4F37, kFlagsHigh = 0x11, kNoClip = 0x04,
    kFieldTicks = 0x0B19,                         /* counts every field tick, 32 bits */
    kPassRunning = 0x1436,                        /* a script pass is open: a text box waits inside it */
    kEnterScripts = 0x12801B, kEnterSize = 5,     /* $92:801B: a packed script pointer and an unused word per room */
    kFadeInScript = 0x005E7B,                     /* packed $92:DE7B: call_id(0x36), end */
    kFadeOut = 0x27, kSleep = 0xA7, kUnfreezeParty = 0xC1, kLoadMap = 0x22, kFadeTicks = 16,
};
_Static_assert(sizeof kRooms == 127, "every room once");
static const uint8_t kActRooms[] = { 6, 28, 40, 41, 12 };   /* how many of kRooms each act has */

static const char kModPackage[] = "soe.practice.room_tour", kModFeature[] = "room_tour";

static int s_on;
static struct {
    int started, wanted, noclip_held;
    uint8_t list[kRoomCount];           /* the ticked rooms, in the order they come */
    int count, shuffle;
    uint32_t random;
    int position;                       /* rooms of the list visited, 0 to count */
    int key_next;
    uint32_t ticks, own_ticks;
    uint8_t clip_before[2];             /* the flag as the game had it when Shift went down */
    uint8_t enter[kRoomCount][3];       /* the ROM's own pointers while ours are in place */
} s_tour;

static uint8_t *EnterPointer(int room) { return (uint8_t *)&g_rom[kEnterScripts + room * kEnterSize]; }

static void EmptyRooms(void)
{
    if (s_tour.started) return;
    for (int r = 0; r < kRoomCount; r++) {
        uint8_t *p = EnterPointer(r);
        memcpy(s_tour.enter[r], p, 3);
        p[0] = (uint8_t)kFadeInScript; p[1] = (uint8_t)(kFadeInScript >> 8); p[2] = (uint8_t)(kFadeInScript >> 16);
    }
    s_tour.started = 1;
}

static void GiveRoomsBack(void)
{
    if (!s_tour.started) return;
    for (int r = 0; r < kRoomCount; r++) memcpy(EnterPointer(r), s_tour.enter[r], 3);
    s_tour.started = 0;
}

/* A reset or a loaded save state is another game than the tour's: its count of field ticks jumps. Asked every host frame,
 * because a reset enters the title's room before the first field tick, and every field tick, because the convenience
 * mod runs many of them in one host frame. */
static void NoticeOtherGame(void)
{
    uint32_t ticks;
    memcpy(&ticks, &g_ram[kFieldTicks], sizeof ticks);
    const int32_t step = (int32_t)(ticks - s_tour.ticks);
    s_tour.ticks = ticks;
    if (step < -8 || step > 8) { GiveRoomsBack(); s_tour.wanted = 0; }
}

static uint32_t Random(uint32_t below)
{
    s_tour.random ^= s_tour.random << 13; s_tour.random ^= s_tour.random >> 17; s_tour.random ^= s_tour.random << 5;
    return s_tour.random % below;
}

/* A new order for the next time round. It does not begin with the room the last one ended with. */
static void Shuffle(void)
{
    uint8_t *list = s_tour.list;
    const int n = s_tour.count, last = n ? list[n - 1] : 0;
    for (int i = n - 1; i > 0; i--) {
        const int j = (int)Random((uint32_t)i + 1);
        const uint8_t was = list[i];
        list[i] = list[j]; list[j] = was;
    }
    if (n > 1 && list[0] == last) { list[0] = list[n - 1]; list[n - 1] = (uint8_t)last; }
}

static void NextRoom(void)
{
    if (!s_tour.count) { snes_osd_push("Room tour: no room is ticked", 0); s_tour.wanted = 0; return; }
    const uint32_t slot = SoeStartScript(0);
    if (!slot) return;                                  /* still wanted: the next tick tries again */
    if (s_tour.position == s_tour.count) { s_tour.position = 0; if (s_tour.shuffle) Shuffle(); }
    const uint8_t room = s_tour.list[s_tour.position];
    const uint8_t script[] = { kFadeOut, kSleep, kFadeTicks, kUnfreezeParty, kLoadMap, kX, kY, room, 0 };
    const uint32_t at = slot + kScriptLocals;
    memcpy(&g_ram[at], script, sizeof script);
    g_ram[slot] = (uint8_t)at; g_ram[slot + 1] = (uint8_t)(at >> 8); g_ram[slot + 2] = 0x7E;
    EmptyRooms();
    s_tour.position++;
    s_tour.wanted = 0;
    char say[48];
    snprintf(say, sizeof say, "Room %d of %d: 0x%02X", s_tour.position, s_tour.count, room);
    snes_osd_push(say, 0);
}

static void HoldNoClip(int held)
{
    static const uint16_t party[2] = { kBoy, kDog };
    for (int i = 0; i < 2; i++) {
        uint8_t *flags = &g_ram[party[i] + kFlagsHigh];
        if (held && !s_tour.noclip_held) s_tour.clip_before[i] = *flags & kNoClip;
        if (held) *flags |= kNoClip;
        else if (s_tour.noclip_held && !s_tour.clip_before[i]) *flags &= (uint8_t)~kNoClip;
    }
    s_tour.noclip_held = held;
}

static int TestKey(char key)
{
    for (const char *p = getenv("SOE_ROOM_TOUR_KEYS"); p && *p; p = strchr(p, ',') ? strchr(p, ',') + 1 : NULL) {
        unsigned first, last;
        char k;
        if (sscanf(p, "%u-%u:%c", &first, &last, &k) == 3 && k == key && s_tour.own_ticks >= first && s_tour.own_ticks <= last) return 1;
    }
    return 0;
}

static void ModActivate(void);

void SoeRoomTourFieldFrame(void)
{
    static int forced = -1;
    if (forced < 0) {
        const char *e = getenv("SOE_ROOM_TOUR");
        forced = e && !strcmp(e, "1");
        if (forced) ModActivate();
    }
    if (!s_on) return;
    s_tour.own_ticks++;
    NoticeOtherGame();
    const uint8_t *keyboard = snesrecomp_sdl_get_keyboard_state();
    const int next = (keyboard && keyboard[SDL_SCANCODE_GRAVE]) || TestKey('n');
    const int shift = (keyboard && (keyboard[SDL_SCANCODE_LSHIFT] || keyboard[SDL_SCANCODE_RSHIFT])) || TestKey('c');
    if (next && !s_tour.key_next) s_tour.wanted = 1;
    s_tour.key_next = next;
    HoldNoClip(shift);
    if (s_tour.wanted && !g_ram[kPassRunning]) NextRoom();
}

static void ModReset(void)
{
    GiveRoomsBack();
    memset(&s_tour, 0, sizeof s_tour);
    s_on = 0;
}

static int Ticked(const char *id, int dflt)
{
    char v[16];
    if (!snes_mod_runtime_feature_option_value_c(kModPackage, kModFeature, id, v, sizeof v)) return dflt;
    return !strcmp(v, "true");
}

static void ReadList(void)
{
    const uint8_t *room = kRooms;
    char id[16];
    s_tour.count = 0;
    for (int act = 0; act < (int)sizeof kActRooms; act++) {
        snprintf(id, sizeof id, "act_%d", act);
        const int whole = Ticked(id, 1);
        for (int i = 0; i < kActRooms[act]; i++, room++) {
            snprintf(id, sizeof id, "room_%02x", *room);
            if (whole && Ticked(id, 1)) s_tour.list[s_tour.count++] = *room;
        }
    }
    const char *seed = getenv("SOE_ROOM_TOUR_SEED");
    s_tour.random = (seed ? (uint32_t)strtoul(seed, NULL, 0) : (uint32_t)time(NULL)) * 2654435761u | 1;
    s_tour.shuffle = Ticked("shuffle", 0);
    if (s_tour.shuffle) Shuffle();
}

static void ModActivate(void)
{
    const char *off = getenv("SOE_ROOM_TOUR");
    const char *first = getenv("SOE_ROOM_TOUR_FIRST");
    s_on = !(off && !strcmp(off, "0"));
    if (s_on) (void)snes_mod_register_frame_callback(NoticeOtherGame);
    ReadList();
    if (first && atoi(first) >= 1 && atoi(first) <= s_tour.count) s_tour.position = atoi(first) - 1;
}

/* Changes the game: registered as an ordinary plugin. */
SNES_MOD_CONSTRUCTOR(soe_register_room_tour_plugin)
{
    (void)snes_mod_register_reset_callback(ModReset);
    (void)snes_mod_register_activation_plugin("soe.room_tour", ModActivate);
}
