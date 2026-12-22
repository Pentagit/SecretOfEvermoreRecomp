/*
 * Secret of Evermore — desktop host shim.
 *
 * Identity and hooks, nothing else. The host itself is the framework's
 * (snesrecomp/runner/src/desktop/host_main.h): the pre-boot launcher, ROM
 * resolution and digest checks, config.ini and keybinds.ini, the window and
 * the SDL / OpenGL presenters, audio, gamepads, the in-game save-state
 * browser and rewind filmstrip, the OSD, the pacing clock, crash handlers and
 * the post-mortem report, mod packages, Generate & rebuild, and the netplay
 * barrier when the project is built with it. A fix there reaches this
 * project on a submodule pull; nothing in this file needs to change for it.
 *
 * This file used to BE the host -- a ~700-line copy made at scaffold time --
 * so every project scaffolded before a fix kept the bug. Two ports of the
 * same game, a week apart, had different hosts.
 *
 * Nothing here ever ships a ROM. The player supplies one; the host makes
 * that easy (launcher, then positional argument, then a copy beside the
 * executable, then the rom.cfg cache, then a file picker) and checks what it
 * is handed against the digests in rom_identity.txt.
 *
 * Grow this file only with what is specific to THIS title: a custom
 * presenter (prepare_frame / draw_frame), an SPC player, a pacing rule
 * (keep_pacing_debt), a Mods provider. See SnesDesktopHostGame for the
 * complete list of hooks and what each is for.
 */

#include <stdlib.h>

#include "host_main.h"
#include "game_rtl.h"
#include "soe_combat_rng.h"
#include "soe_debug_overlay.h"
#include "soe_hud.h"
#include "soe_maps3d.h"
#include "soe_widescreen.h"
void SoeAfterConfig(void);   /* src/game_rtl.c */
void SoePrepareFrame(int drawable_w, int drawable_h, int *frame_w, int *frame_h);   /* src/game_rtl.c */
#include "snesrecomp_rom_identity.h"  /* generated from rom_identity.txt */

#ifndef __ANDROID__
#define SDL_MAIN_HANDLED 1
#endif
#include "desktop/sdl_compat.h"
#ifdef __ANDROID__
/* SDLActivity loads libmain.so and dlsyms its SDL_main. */
#define main SDL_main
#endif

#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif

/* What the PPU is about to draw with. */
static void SoeBeginSimFrame(unsigned number)
{
    SoeWsBeginFrame(number);
    SoeMaps3dBeginFrame();
}

/* After the raster: widescreen blacks the margins outside the room, 3D maps redraws the room, the debug overlay draws over the
 * room, the combat RNG labels over that, then the HUD mod draws the HUD it captured (it may sit in those
 * margins, over the overlay). */
static void SoeEndSimFrame(const uint8_t *field, unsigned number)
{
    SoeWsEndFrame(field, number);
    SoeMaps3dEndFrame((uint8_t *)(uintptr_t)field, number);
    SoeDebugEndFrame(field, number);
    SoeCombatRngEndFrame(field, number);
    SoeHudEndFrame(field, number);
}

static const SnesDesktopHostGame kGameHost = {
    .after_config        = SoeAfterConfig,
    .display_name        = "Secret of Evermore",
    .window_title        = "Secret of Evermore",
    .region              = SNESRECOMP_ROM_REGION,
    .rom_file            = SNESRECOMP_ROM_FILE,
    .expected_sha256_hex = SNESRECOMP_ROM_EXPECTED_SHA256,
    .expected_crc32_hex  = SNESRECOMP_ROM_EXPECTED_CRC32,
    .game_id             = SNESRECOMP_ROM_GAME_ID,
    .build_version       = SNES_GAME_VERSION,
    .game_info           = &kGameInfo,
    .num_players         = 1,
    /* Battery-backed SRAM shows the launcher's SAVES panel. Leave NULL for a
     * title without one. The path is exe-relative. */
    .sram_path           = "saves/save.srm",
    /* Widescreen is the mod package soe.enhancement.widescreen (Mods page), not the legacy
     * launcher switch, so widescreen_supported stays 0 (src/soe_widescreen.c). */
    .native_widescreen   = 1,
    .prepare_frame       = SoePrepareFrame,
    .begin_sim_frame     = SoeBeginSimFrame,
    .end_sim_frame       = SoeEndSimFrame,
    .present_frame       = SoeMaps3dPresent,   /* 0 (the host's own path) unless 3D maps drew this frame */
    .window_base_width   = SoeWsWindowBaseWidth,
};

#ifndef __ANDROID__
#undef main   /* desktop: keep plain main() even if SDL_main.h remapped it */
#endif
int main(int argc, char **argv)
{
    /* Frameless entry into compiled resume is a framework build option now (SNESRECOMP_AOT_FRAMELESS, set in
     * CMakeLists.txt). */
    /* The SPC700 meets the CPU at MesenCE's port edges, with its 3-cycle reset and master clock rate, not bsnes' (the
     * framework's default since main 79a2afb4): with bsnes' the sound differs from MesenCE from NMI 1 of replay 01 and
     * WRAM from NMI 4. Read on the APU's first reset, so set before the host starts; an explicit value (an A/B run)
     * wins. */
    if (!getenv("SNESRECOMP_APU_REFERENCE")) {
#ifdef _WIN32
        _putenv_s("SNESRECOMP_APU_REFERENCE", "mesen");
#else
        setenv("SNESRECOMP_APU_REFERENCE", "mesen", 0);
#endif
    }
    return snesrecomp_desktop_main(&kGameHost, argc, argv);
}
