cmake_minimum_required(VERSION 3.20)
project(SecretOfEvermoreSNESRecomp C CXX)

set(CMAKE_C_STANDARD 11)

# Release pin for lobby matching. Release builds stamp the VERSION file so two
# peers can prove they are the same build; everything else stamps "dev".
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" _GAME_VER_RAW)
string(STRIP "${_GAME_VER_RAW}" GAME_RELEASE_VERSION)
set(SNESRECOMP_BUILD_VERSION "" CACHE STRING
    "Lobby release pin (empty = Release uses VERSION, else dev)")
if(SNESRECOMP_BUILD_VERSION STREQUAL "")
    get_property(_is_multi GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
    if(_is_multi)
        set(SNESRECOMP_BUILD_VERSION "$<IF:$<CONFIG:Release>,${GAME_RELEASE_VERSION},dev>")
    elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
        set(SNESRECOMP_BUILD_VERSION "${GAME_RELEASE_VERSION}")
    else()
        set(SNESRECOMP_BUILD_VERSION "dev")
    endif()
endif()

set(SNESRECOMP_ROOT "${CMAKE_SOURCE_DIR}/snesrecomp" CACHE PATH
    "Path to the snesrecomp checkout used by this game")
if(NOT EXISTS "${SNESRECOMP_ROOT}/runner/runner.cmake")
    message(FATAL_ERROR
        "snesrecomp submodule missing at ${SNESRECOMP_ROOT}.\n"
        "Run: git submodule update --init --recursive")
endif()
# Mod packages are part of every project, not an option. The launcher's Mods
# page, the .snesmod loader, the trusted-plugin registry and netplay's mod-set
# gate all hang off this one switch; a build without it cannot exchange mods
# with a peer that has them, and the framework says so at every lobby init.
# Must precede the include: runner.cmake reads it to add the loader sources.
set(SNESRECOMP_ENABLE_MODS ON CACHE BOOL
    "Mod package loader + trusted plugins (required for every title)" FORCE)
# Framework build options of round 2 (docs/pr/09, docs/pr/10), defaults for this title; -D overrides them.
# Frameless entry into compiled resume: this game's frame driver stops the CPU often (refresh, vblank edges), so
# without it most of the field loop runs interpreted.
set(SNESRECOMP_AOT_FRAMELESS ON CACHE BOOL "Enter compiled resume variants where no frame was recorded")
include(${SNESRECOMP_ROOT}/runner/runner.cmake)
# The per-clock S-DSP in the native build: the sound driver reads ENDX and audio RAM back, and the sample-level mixer
# parts replay 01 from MesenCE at NMI 1 (S-DSP), 366 (ARAM) and 1492 (WRAM). snesrecomp's build profile forces the
# sample-level mixer in every native build (SNESRECOMP_DSP_MIX_IMPL, no per-title choice since main 79a2afb4), so the
# two S-DSP sources get the per-clock model here, where runner.cmake set the choice.
option(SOE_PER_CLOCK_DSP "Run the per-clock S-DSP in the native build (MesenCE parity)" ON)
if(SOE_PER_CLOCK_DSP)
    foreach(_soe_dsp_source dsp.c dsp_clock.c)
        set(_soe_dsp_file "${SNESRECOMP_ROOT}/runner/src/snes/${_soe_dsp_source}")
        get_source_file_property(_soe_dsp_defs "${_soe_dsp_file}" COMPILE_DEFINITIONS)
        if(NOT _soe_dsp_defs MATCHES "SNESRECOMP_DSP_NATIVE_MIX=")
            message(FATAL_ERROR "runner.cmake no longer sets SNESRECOMP_DSP_NATIVE_MIX on ${_soe_dsp_source}")
        endif()
        list(TRANSFORM _soe_dsp_defs REPLACE "^SNESRECOMP_DSP_NATIVE_MIX=.*$" "SNESRECOMP_DSP_NATIVE_MIX=0")
        set_source_files_properties("${_soe_dsp_file}" PROPERTIES COMPILE_DEFINITIONS "${_soe_dsp_defs}")
    endforeach()
    message(STATUS "Secret of Evermore: per-clock S-DSP in the native build")
endif()

add_executable(SecretOfEvermoreSNESRecomp
    ${SNESRECOMP_RUNNER_SOURCES}
    src/main.c
    src/host_contract.c
    src/game_rtl.c
    src/soe_frame_driver.c
    src/soe_ppu_fixes.c
    src/soe_mesen_rules.c
    src/soe_bind_check.c
    src/soe_state_capture.c
    src/soe_bindings.c
    src/soe_cost.c
    src/soe_mesen_state.c
    src/soe_widescreen.c
    src/soe_ws_sprites.c
    src/soe_ws_alive.c
    src/soe_cheats.c
    src/soe_god_mode.c
    src/soe_room_tour.c
    src/soe_start_script.c
    src/soe_convenience.c
    src/soe_hud.c
    src/soe_maps3d.c
    src/soe_maps3d_scene.c
    src/soe_maps3d_raster.c
    src/soe_maps3d_interior.c
    src/soe_maps3d_outdoor.c
    src/soe_maps3d_profiles.c
    src/soe_maps3d_tiles.c src/soe_maps3d_tree.c
    src/soe_maps3d_world.c
    src/soe_maps3d_class.c
    src/soe_maps3d_light.c
    src/soe_maps3d_water.c
    src/soe_maps3d_body.c
    src/soe_maps3d_lava.c
    src/soe_maps3d_props.c
    src/soe_maps3d_hedge.c
    src/soe_maps3d_block.c
    src/soe_maps3d_wood.c
    src/soe_maps3d_boss.c
    src/soe_maps3d_panel.c
    src/soe_maps3d_smoke.c
    src/soe_maps3d_bones.c
    src/soe_maps3d_beam.c
    src/soe_maps3d_stone.c
    src/soe_maps3d_hall.c
    src/soe_maps3d_side.c
    src/soe_maps3d_terrace.c
    src/soe_maps3d_hidden.c
    src/soe_maps3d_weather.c src/soe_maps3d_air.c src/soe_maps3d_motes.c src/soe_maps3d_fauna.c src/soe_maps3d_sand.c src/soe_maps3d_snow.c src/soe_maps3d_relief.c
    src/soe_debug_overlay.c
    src/soe_anim_walk.c
    src/soe_combat_rng.c
    src/gen_stubs.c
)

# 3D maps draws every dot itself: worth optimising in the quick build too, which is -O1. Its loops over pixels are written to be done four or
# eight at a time; GCC does so only when no trap and no errno can come of it.
if(NOT MSVC)
    set_source_files_properties(src/soe_maps3d.c src/soe_maps3d_scene.c src/soe_maps3d_raster.c src/soe_maps3d_world.c src/soe_maps3d_class.c
        src/soe_maps3d_light.c src/soe_maps3d_water.c src/soe_maps3d_lava.c src/soe_maps3d_body.c src/soe_maps3d_props.c src/soe_maps3d_hedge.c src/soe_maps3d_block.c src/soe_maps3d_wood.c src/soe_maps3d_boss.c src/soe_maps3d_panel.c src/soe_maps3d_smoke.c src/soe_maps3d_bones.c src/soe_maps3d_beam.c src/soe_maps3d_stone.c src/soe_maps3d_hall.c src/soe_maps3d_side.c src/soe_maps3d_terrace.c src/soe_maps3d_hidden.c
        src/soe_maps3d_weather.c src/soe_maps3d_air.c src/soe_maps3d_motes.c src/soe_maps3d_fauna.c src/soe_maps3d_sand.c src/soe_maps3d_snow.c src/soe_maps3d_relief.c PROPERTIES COMPILE_OPTIONS "-O2;-fno-math-errno;-fno-trapping-math")
endif()

# Routines replaced with reconstructed C (src/soe_bindings.c, docs/game-rtl.md 4b). src/bound-c/ is an imported copy:
# everscript-vscode's reconstructed-c is the source, tools/import.mts refreshes the copy. Point SOE_RECONSTRUCTED_C
# at that folder to try C before exporting it.
set(SOE_RECONSTRUCTED_C "${CMAKE_SOURCE_DIR}/src/bound-c" CACHE PATH "Folder with the bound routines' C and include/")
# The hand-written helpers' C (src/soe_bindings.c); the generic rows' files and the whole manifest come from
# src/soe_leaves.cmake, written by tools/bindings.mts (recomp/bindings.txt).
set(SOE_BOUND_C 80/80859B_random_number_generator.c 8F/8FA914_update_entity_plane.c 90/909DE8_eval_tile_collision.c
    80/809685_init_entity_pool.c 8F/8FC773_entity_sprite_depth.c
    8F/8F9F05_companion_metatile_raycast_line_stepper.c 8F/8F9817_field_spare_time_loop.c
    80/80858C_wait_for_nmi.c 80/808650_vram_dma_upload_tile_block.c
    90/90A1B4_map_anim_tile_channel_tick_and_vram_stream.c 80/80960A_oam_depth_sorted_sprite_insert_node.c
    8F/8FC6C5_sprite_sorting_canopy_occlusion_and_render_depth.c 8F/8FAA51_direction_index_from_signed_byte_pair.c
    90/908124_anim_start_record.c 8F/8FA723_companion_waypoint_history_poll.c
    8E/8EE5FC_audio_master_volume_fade_tick.c 8F/8FA963_elevation_vector_shear_step.c
    8F/8FA97D_elevation_manhattan_distance_eval.c 8F/8FA999_elevation_compass_direction_resolve.c)
include("${CMAKE_SOURCE_DIR}/src/soe_leaves.cmake")
list(APPEND SOE_BOUND_C ${SOE_GENERIC_C})
list(REMOVE_DUPLICATES SOE_BOUND_C)
foreach(f ${SOE_BOUND_C})
    target_sources(SecretOfEvermoreSNESRecomp PRIVATE "${SOE_RECONSTRUCTED_C}/${f}")
    set_source_files_properties("${SOE_RECONSTRUCTED_C}/${f}" PROPERTIES COMPILE_DEFINITIONS SOE_COST)
endforeach()
# Gate G0 for every routine the manifest knows, bound or not: each file compiles with the glue's flags (never linked).
option(SOE_REFERENCE_C "Compile all imported reconstructed C (gate G0)" ON)
if(SOE_REFERENCE_C)
    set(_soe_ref "")
    foreach(f ${SOE_REFERENCE_C})
        list(APPEND _soe_ref "${SOE_RECONSTRUCTED_C}/${f}")
    endforeach()
    add_library(soe_reference_c OBJECT ${_soe_ref})
    target_include_directories(soe_reference_c PRIVATE "${SOE_RECONSTRUCTED_C}/include")
    target_compile_definitions(soe_reference_c PRIVATE SOE_COST)
    target_compile_options(soe_reference_c PRIVATE -Wall -Werror -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable)
endif()
target_include_directories(SecretOfEvermoreSNESRecomp PRIVATE "${SOE_RECONSTRUCTED_C}/include")
target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_RECONSTRUCTED_C)
# MesenCE's brightness rule for picture compares (SOE_COMPARE_FADE) needs a framework that has the switch
# (docs/imperfections/fade-rounding.md); plain upstream main rounds as bsnes does.
file(READ "${SNESRECOMP_ROOT}/runner/src/snes/ppu_brightness.h" _soe_ppu_brightness_h)
if(_soe_ppu_brightness_h MATCHES "g_ppu_brightness_truncate")
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_HAVE_BRIGHTNESS_TRUNCATE)
endif()
# A framework that reads the PPUs' undriven bits from their open buses: a MesenCE state's open buses are loaded into
# them (docs/imperfections/mmo-reset-start.md). Since main 79a2afb4 (1dd84d2a) both chips' latches are ppu1Mdr/ppu2Mdr
# and always on; round2/register-fidelity before it had ppu2OpenBus behind SNESRECOMP_PPU2_OPEN_BUS.
file(READ "${SNESRECOMP_ROOT}/runner/src/snes/ppu.h" _soe_ppu_h)
if(_soe_ppu_h MATCHES "ppu2Mdr")
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_HAVE_PPU_MDR SOE_FW_PPU2_OPEN_BUS)
elseif(_soe_ppu_h MATCHES "ppu2OpenBus")
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_HAVE_PPU2_OPEN_BUS)
endif()
# The PPU and register rules src/soe_ppu_fixes.c applies from outside, each skipped when the framework has it
# (docs/pr/11-register-fidelity.md); plain upstream main has none of them.
file(READ "${SNESRECOMP_ROOT}/runner/src/snes/ppu.c" _soe_ppu_c)
file(READ "${SNESRECOMP_ROOT}/runner/src/snes/snes.c" _soe_snes_c)
foreach(_rule CGRAM_15BIT PPU2_OPEN_BUS PPU_RENDER_VRAM_WRITES)
    if(_soe_ppu_c MATCHES "SNESRECOMP_${_rule}")
        target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_FW_${_rule})
    endif()
endforeach()
if(_soe_snes_c MATCHES "SNESRECOMP_HVBJOY_OPEN_BUS")
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_FW_HVBJOY_OPEN_BUS)
endif()
# Since main 79a2afb4 the open-bus rule is always on and its switch is gone: find it by its function. The CGRAM write
# rule is gone (5180ba20 keeps writes on the CPU's address), so the fix here takes every such DMA.
if(_soe_snes_c MATCHES "snes_regOpenBus")
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_FW_HVBJOY_OPEN_BUS)
endif()

# Tests (docs/testing.md). compare_units needs node only; the others your own ROM: -DSOE_TEST_ROM=/path/to/rom.sfc.
enable_testing()
# The weather of the 3D maps by itself: no ROM, no framework (docs/renderer/weather.md)
add_executable(maps3d_weather_test tests/maps3d_weather_test.c src/soe_maps3d_weather.c)
target_include_directories(maps3d_weather_test PRIVATE src)
if(UNIX)
    target_link_libraries(maps3d_weather_test PRIVATE m)
endif()
add_test(NAME maps3d_weather COMMAND maps3d_weather_test)
add_executable(maps3d_snow_test tests/maps3d_snow_test.c src/soe_maps3d_snow.c)
target_include_directories(maps3d_snow_test PRIVATE src)
if(UNIX)
    target_link_libraries(maps3d_snow_test PRIVATE m)
endif()
add_test(NAME maps3d_snow COMMAND maps3d_snow_test)
find_program(SOE_NODE node)
if(SOE_NODE)
    add_test(NAME compare_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/compare-units.test.mts)
    add_test(NAME import_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/import.test.mts)
    add_test(NAME renderer_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/renderer.test.mts)
    add_test(NAME rooms_3d_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/rooms-3d.test.mts)
    add_test(NAME maps3d_options COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/maps3d-options.test.mts)
    add_test(NAME room_tour_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/room-tour.test.mts)
    add_test(NAME release_units COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/release.test.mts)
    # AGENTS.md and .agents/: loadable, small, and every path and switch they name exists
    add_test(NAME ai_context COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tests/ai-context.test.mts)
    # the generated bindings (src/soe_leaves.*, the hle block) match recomp/bindings.txt and the imported manifest
    add_test(NAME bindings_generated COMMAND ${SOE_NODE} ${CMAKE_SOURCE_DIR}/tools/bindings.mts --check)
endif()
set(SOE_TEST_ROM "" CACHE FILEPATH "Your own ROM, for the ROM-backed ctest tests (empty: none run)")
if(SOE_TEST_ROM)
    add_test(NAME reset_equals_boot
             COMMAND bash ${CMAKE_SOURCE_DIR}/tests/reset_equals_boot.sh
                     $<TARGET_FILE:SecretOfEvermoreSNESRecomp> ${SOE_TEST_ROM})
    set_tests_properties(reset_equals_boot PROPERTIES TIMEOUT 120)
    add_test(NAME save_state_resume
             COMMAND bash ${CMAKE_SOURCE_DIR}/tests/save_state_resume.sh
                     $<TARGET_FILE:SecretOfEvermoreSNESRecomp> ${SOE_TEST_ROM})
    set_tests_properties(save_state_resume PROPERTIES TIMEOUT 240)
    if(SOE_NODE)
        foreach(replay 01-no-inputs-1-loop 02-new-game-to-flowers)
            string(SUBSTRING ${replay} 0 2 n)
            add_test(NAME replay_${n}_recorded
                     COMMAND bash ${CMAKE_SOURCE_DIR}/tests/replay_recorded.sh
                             $<TARGET_FILE:SecretOfEvermoreSNESRecomp> ${SOE_TEST_ROM} ${replay})
            set_tests_properties(replay_${n}_recorded PROPERTIES TIMEOUT 1800)
            # The same stored MesenCE run with widescreen on (21:9), the adaptive HUD at the top and
            # the screen edges, and the debug overlay: all may change only how the frame is drawn,
            # never the game (docs/widescreen/progress.md, docs/mods/hud.md, docs/mods/debug-overlay.md).
            add_test(NAME replay_${n}_widescreen
                     COMMAND bash ${CMAKE_SOURCE_DIR}/tests/replay_recorded.sh
                             $<TARGET_FILE:SecretOfEvermoreSNESRecomp> ${SOE_TEST_ROM} ${replay})
            set_tests_properties(replay_${n}_widescreen PROPERTIES TIMEOUT 1800
                                 ENVIRONMENT "SOE_WIDESCREEN=1;SNESRECOMP_WS_EXTRA=96;SOE_HUD=1;SOE_HUD_POSITION=top;SOE_HUD_LAYOUT=edges;SOE_DEBUG_OVERLAY=1;SOE_MAPS3D=1;SOE_MAPS3D_SCALE=1")
            # The interpreter runs what is not compiled, and everything in the small pack without our C: it has to play
            # the same. The small build itself (SOE_INTERPRETER_ONLY) runs it in every test above.
            if(NOT SOE_INTERPRETER_ONLY)
                add_test(NAME replay_${n}_interpreted
                         COMMAND bash ${CMAKE_SOURCE_DIR}/tests/replay_recorded.sh
                                 $<TARGET_FILE:SecretOfEvermoreSNESRecomp> ${SOE_TEST_ROM} ${replay} --interpreted)
                set_tests_properties(replay_${n}_interpreted PROPERTIES TIMEOUT 1800)
            endif()
        endforeach()
    endif()
endif()

# ROM identity. rom_identity.txt is the one place the digests live: the build
# turns it into snesrecomp_rom_identity.h (SNESRECOMP_ROM_EXPECTED_SHA256 and
# friends) for src/main.c, and tools/regen.sh, scripts/package_release.sh and
# the release workflow read the same file. A revision bump is one edit there.
snesrecomp_rom_identity(SecretOfEvermoreSNESRecomp ${CMAKE_SOURCE_DIR}/rom_identity.txt)

# Generated recompiler output. Not committed: it is derived from a copyrighted
# ROM, so every developer regenerates it locally from their own copy -- and a
# release does not ship it either. With -DSNESRECOMP_SETUP_HOST=ON and an empty
# src/gen/, this builds the SETUP HOST instead: the same executable minus the
# recompiled code, whose only path is the launcher's Generate & rebuild wizard.
# That is what release zips contain; the player's machine produces the
# playable binary from their own ROM. Without the option an empty src/gen/ is
# still a hard error (the framework owns the message). SOE_GEN_DIR builds a variant
# that tools/regen.sh --out-dir generated elsewhere (docs/testing.md, Variants).
set(SOE_GEN_DIR ${CMAKE_SOURCE_DIR}/src/gen CACHE PATH "Generated C to build (tools/regen.sh --out-dir)")
# SOE_INTERPRETER_ONLY builds the small pack's game instead: no generated code, the interpreter runs the player's ROM
# (docs/small-pack.md). It takes no generated C into account, so it refuses a folder that holds some.
option(SOE_INTERPRETER_ONLY "Build the game without generated code: the interpreter runs the ROM" OFF)
if(SOE_INTERPRETER_ONLY)
    file(GLOB _soe_gen_c "${SOE_GEN_DIR}/*.c")
    if(_soe_gen_c)
        message(FATAL_ERROR "SOE_INTERPRETER_ONLY=ON but ${SOE_GEN_DIR} holds generated C, which this build must never "
            "carry. Point SOE_GEN_DIR at an empty folder: -DSOE_GEN_DIR=${CMAKE_BINARY_DIR}/no-gen")
    endif()
    target_sources(SecretOfEvermoreSNESRecomp PRIVATE src/no_generated_code.c)
    target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE SOE_INTERPRETER_ONLY=1)
    message(STATUS "Secret of Evermore: interpreter only, no generated code")
else()
    snesrecomp_target_generated_code(SecretOfEvermoreSNESRecomp ${SOE_GEN_DIR})
endif()

# The mod catalog. This names WHERE the packages are; the framework owns the
# layout they are staged into beside the executable, and stages them on every
# build OF THE EXECUTABLE -- including the launcher's own Generate & rebuild on
# a player's machine, which builds only this target and would skip a sibling
# ALL target. mods/preloaded/packages/ holds reviewed, default-disabled
# packages; players install .snesmod archives through the launcher.
# snesrecomp/docs/MOD_PACKAGES.md.
#
# It used to be `snesrecomp_target_stage_dir(... ${CMAKE_SOURCE_DIR}/mods mods)`
# -- the destination spelled per title, which is how three ports in the same
# workspace ended up shipping an empty Mods page and nothing said so. Declaring
# it is now also enforced: a project with packages that never calls this fails
# to configure.
snesrecomp_target_mod_catalog(SecretOfEvermoreSNESRecomp ${CMAKE_SOURCE_DIR}/mods/preloaded)
# Any other directory the game reads exe-relative (a translations/ table, ...)
# is staged with snesrecomp_target_stage_dir, never with a separate ALL target.

target_include_directories(SecretOfEvermoreSNESRecomp PRIVATE
    ${SNESRECOMP_RUNNER_INCLUDE_DIRS}
    # common_rtl.c includes "config.h": the desktop key-map / Config contract
    # the framework host supplies (snesrecomp_target_desktop_host below).
    ${SNESRECOMP_ROOT}/runner/src/desktop
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/recomp
)
target_link_libraries(SecretOfEvermoreSNESRecomp PRIVATE ${SNESRECOMP_RUNNER_LIBRARIES})
target_compile_definitions(SecretOfEvermoreSNESRecomp PRIVATE
    SNES_GAME_VERSION="${SNESRECOMP_BUILD_VERSION}"
    SNES_GAME_TITLE="Secret of Evermore"
)
snesrecomp_target_sdl(SecretOfEvermoreSNESRecomp)

# The desktop host: launcher flow, ROM resolution, config.ini + [KeyMap],
# window + SDL/OpenGL presenters, audio, gamepads, the save-state browser and
# rewind filmstrip, the pacing clock, crash handlers and the post-mortem
# report. src/main.c is the shim that names this title and supplies its
# hooks; the host is the framework's and improves on a submodule pull.
# Add TIER2 once this port reads the interpreter-gap manifest after each run.
snesrecomp_target_desktop_host(SecretOfEvermoreSNESRecomp)
# rom.cfg (the ROM the wizard set this project up from; git-ignored) is
# staged beside the executable when none is there yet, so the first launch
# opens on that dump rather than asking for one.
snesrecomp_target_rom_cache(SecretOfEvermoreSNESRecomp)

# Shared Dear ImGui pre-boot launcher (ROM picker, verification, display /
# audio / input settings). Self-contained: it brings its own ImGui, GL link and
# staged assets, and defines RECOMP_LAUNCHER so src/main.c compiles its GUI path.
set(RECOMP_UI_ROOT "${CMAKE_SOURCE_DIR}/recomp-ui" CACHE PATH
    "Root directory of the recomp-ui launcher repo" FORCE)
if(NOT EXISTS "${RECOMP_UI_ROOT}/recomp_ui.cmake")
    message(FATAL_ERROR
        "recomp-ui missing at ${RECOMP_UI_ROOT}.\n"
        "Run: git submodule update --init --recursive recomp-ui")
endif()
include(${RECOMP_UI_ROOT}/recomp_ui.cmake)
# BOXART stages launcher_assets/img/boxart.tga beside the exe; the launcher
# shows assets/img/boxart.tga by default. EXISTS-guarded in recomp_ui.cmake,
# so this configures cleanly before any art is fetched.
recomp_target_launcher_ui(SecretOfEvermoreSNESRecomp CONSOLE snes
    BOXART "${CMAKE_SOURCE_DIR}/launcher_assets/img/boxart.tga")

# Generate & rebuild from inside the launcher: pick ROM -> recompile locally
# -> cmake --build -> relaunch. The implementation is the framework's; this
# project contributes no configuration (snesrecomp_codegen_host_autowire in
# src/main.c). recomp-ui/src is on the include path because the host speaks
# RecompLauncherCGameInfo.
# The interpreter-only build has nothing to generate: host_main.c offers the step only when it finds this header.
if(NOT SOE_INTERPRETER_ONLY)
    target_sources(SecretOfEvermoreSNESRecomp PRIVATE
        ${SNESRECOMP_ROOT}/host/snesrecomp_codegen_host.c)
    target_include_directories(SecretOfEvermoreSNESRecomp PRIVATE ${SNESRECOMP_ROOT}/host)
endif()
target_include_directories(SecretOfEvermoreSNESRecomp PRIVATE ${RECOMP_UI_ROOT}/src)

# Netplay is not built into this target.
# No multitap: two seats, one controller per port.
