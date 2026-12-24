/*
 * $90:8E90 reset_per_room_state, RTL, 16-bit A, 16-bit X and Y.
 * Reset per-room state.
 *
 * Called by enter_room $8E:E4E2 before starting room scripts. Clears entity collision and trigger bounding lines, zeroes
 * screen shake and animation counters, configures default camera follow deadzones and speeds, forces camera to follow
 * the main character at $0F42 by setting target coordinates to $FFFF, increments VRAM upload lock $0F3A, and loads room
 * metatile dimensions from ROM table $9F:FDE7.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define CGADD       0x2121u
#define CGADSUB     0x2131u
#define CGDATA      0x2122u
#define CGWSEL      0x2130u
#define MDMAEN      0x420Bu
#define MOSAIC      0x2106u
#define NMITIMEN    0x4200u
#define RDDIVL      0x4214u
#define TM          0x212Cu
#define TS          0x212Du
#define VMADDL      0x2116u
#define VMAIN       0x2115u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

void enable_nmi_auto_joypad_bind(soe_regs r);   /* $80:8507 */
void palette_cycle_setup_bind(soe_regs r);   /* $90:D50F */
void map_tile_anim_and_cuttable_terrain_init_bind(soe_regs r);   /* $90:A320 */
void room_canopy_terrain_tilemap_row_stride_index_bind(soe_regs r);   /* $90:A0B2 */
void tile_family_animation_reset_and_init_bind(soe_regs r);   /* $90:CC1A */
void field_cutscene_dialogue_sound_cleanup_bind(soe_regs r);   /* $8F:89A3 */

SOE_OWN_DB(reset_per_room_state)

SOE_BIND(reset_per_room_state, 0x908E90, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t before;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_x;
    uint16_t saved_a_4;
    uint8_t saved_a_5;
    uint16_t before_2;
    uint16_t before_3;
    bool kept;

    SOE_AT(0x8E90);
    caller_db = r->db;
    r->db = 0x90u;
    soe_nz8(r, 0x90u);
    enable_nmi_auto_joypad_bind(soe_pass(r));
    soe_call_rtl(0x919795u, r);   /* alchemy_all_slots_clear */
    soe_call_rtl(0x8FB229u, r);   /* combat_hitbox_bounds_overlap_test */
    RAM16(CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    RAM16(DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR) = 0u;
    DP16(r, 0xC3u) = 0u;
    DP16(r, 0xC5u) = 0u;
    DP16(r, 0xC7u) = 0u;
    DP16(r, 0xC9u) = 0u;
    RAM16(WEATHER_SYSTEM_ACTIVE_FLAG_ADDR) = 0u;
    RAM16(CAMERA_SUBPIXEL_ACC_ADDR) = 0u;
    RAM16(ENTITY_BATCH_PROCESS_LIMIT_ADDR) = 6u;
    RAM16(ROOM_PALETTE_GROUP_ID_ADDR) = 0x0011u;
    RAM16(CAMERA_DEADZONE_LEFT_ADDR) = 0x0048u;
    RAM16(CAMERA_DEADZONE_RIGHT_ADDR) = 0x0048u;
    RAM16(CAMERA_DEADZONE_TOP_ADDR) = 0x0068u;
    RAM16(CAMERA_DEADZONE_BOTTOM_ADDR) = 0x0038u;
    RAM16(CAMERA_PAN_VELOCITY_ADDR) = 0x0080u;
    RAM16(ROOM_AMBIENT_LIGHT_LEVEL_ADDR) = 0x0015u;
    RAM16(COMPANION_LEASH_RADIUS_ADDR) = 0x2000u;
    RAM16(COMPANION_TETHER_MODE_ADDR) = r->d;
    RAM16(COMPANION_TIGHT_TETHER_ADDR) = r->d;
    RAM16(PACIFIED_ADDR) = r->d;
    RAM16(DOG_PALETTE_ADDR) = r->d;
    RAM16(WEAPON_PALETTE_ADDR) = r->d;
    RAM16(WEATHER_EFFECT_STATE_ADDR) = r->d;
    RAM16(ROOM_TRANSITION_AND_SCRIPT_FLAGS_22EB_ADDR) &= 0xFFFEu;
    RAM16(CAMERA_SCRIPTED_TARGET_X_ADDR) = 0xFFFFu;
    RAM16(CAMERA_SCRIPTED_TARGET_Y_ADDR) = 0xFFFFu;
    RAM16(QUEUED_ROOM_EXIT_TRIGGER_0_ADDR) = 0xFFFFu;
    RAM16(QUEUED_ROOM_EXIT_TRIGGER_1_ADDR) = 0xFFFFu;
    RAM16(ROOM_HOOK_1_SCRIPT_ID_ADDR) = 0xFFFFu;
    RAM16(ROOM_HOOK_2_SCRIPT_ID_ADDR) = 0xFFFFu;
    RAM16(ROOM_HOOK_3_SCRIPT_ID_ADDR) = 0xFFFFu;
    RAM16(ROOM_HOOK_4_SCRIPT_ID_ADDR) = 0xFFFFu;
    RAM16(VRAM_DMA_LOCK_ADDR)++;
    RAM16(CGRAM_DMA_LOCK_ADDR)++;
    RAM16(PENDING_TALK_TARGET_PTR_ADDR) = 0xFFFFu;
    if (RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) == 0) {
        SOE_AT(0x8F46);
        RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) = RAM16(DOG_COMPANION_ATTACK_MODE_ADDR) & 0x00FFu;
    }
    SOE_AT(0x8F51);
    r->a = RAM16(ROOM_METATILE_DESCRIPTOR_PTR_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x8F57);
        r->a = RAM16(DOG_FORM_INDEX_ADDR);
        RAM16(ROOM_METATILE_DESCRIPTOR_PTR_ADDR) = r->a;
        soe_nz16(r, r->a);
    }
    SOE_AT(0x8F5F);
    soe_call_rtl(0x90CBC8u, r);   /* cgram_dma_commit_15_palettes */
    r->x = (uint16_t)(RAM16(CURRENT_ROOM_ID_ADDR) << 2);
    SOE_LOAD(0x8F68, r->x);
    DP16(r, 0x8Bu) = ROM16(0x9FFDE7u + r->x);
    DP16(r, 0x8Cu) = ROM16(0x9FFDE8u + r->x);
    r->p |= SOE_M;
    DP8(r, 0x58u) = 0x7Fu;
    soe_set_a8(r, 0x7Fu);
    r->p &= (uint8_t)~SOE_M;
    RAM16(ROOM_TRIGGER_ORIGIN_X_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + 0u) & 0x00FFu;
    RAM16(ROOM_TRIGGER_ORIGIN_Y_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + 1u) & 0x00FFu;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + 2u) & 0x00FFu;
    RAM16(ROOM_METATILE_WIDTH_ADDR) = r->a;
    r->a = (uint16_t)(r->a << 1);
    RAM16(ROOM_TILE_WIDTH_ADDR) = r->a;
    r->a = (uint16_t)(r->a << 3);
    RAM16(CAMERA_ROOM_BOUND_RIGHT_ADDR) = r->a;
    RAM16(ROOM_PIXEL_WIDTH_ADDR) = r->a;
    RAM16(CAMERA_MAX_ROOM_X_ADDR) = (uint16_t)(r->a - 0x0100u);
    RAM16(CAMERA_ROOM_BOUND_LEFT_ADDR) = r->d;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + 3u) & 0x00FFu;
    RAM16(ROOM_METATILE_HEIGHT_ADDR) = r->a;
    r->a = (uint16_t)(r->a << 4);
    RAM16(CAMERA_ROOM_BOUND_BOTTOM_ADDR) = r->a;
    RAM16(ROOM_PIXEL_HEIGHT_ADDR) = r->a;
    RAM16(CAMERA_MAX_ROOM_Y_ADDR) = (uint16_t)(r->a - 0x00E0u);
    RAM16(CAMERA_ROOM_BOUND_TOP_ADDR) = r->d;
    RAM16(VIEWPORT_CULL_MIN_X_ADDR) = 0x000Eu;
    RAM16(VIEWPORT_CULL_MIN_Y_ADDR) = 7u;
    RAM16(VIEWPORT_CULL_MAX_X_ADDR) = (uint16_t)(RAM16(ROOM_PIXEL_WIDTH_ADDR) - 0x000Eu);
    RAM16(VIEWPORT_CULL_MAX_Y_ADDR) = (uint16_t)(RAM16(ROOM_PIXEL_HEIGHT_ADDR) - 7u);
    RAM16(CAMERA_WORLD_ORIGIN_X_ADDR) = r->d;
    RAM16(CAMERA_WORLD_ORIGIN_Y_ADDR) = r->d;
    RAM16(CAMERA_SCREEN_CENTER_X_ADDR) = r->d;
    RAM16(CAMERA_SCREEN_CENTER_Y_ADDR) = r->d;
    r->p |= SOE_M;
    RAM8(MOSAIC_TRANSITION_STEP_ADDR + 1u) = (uint8_t)r->d;
    soe_io_write8(MOSAIC, (uint8_t)r->d);
    RAM8(CAMERA_ZOOM_SCALE_X_ADDR) = (uint8_t)r->d;
    RAM8(CAMERA_ZOOM_SCALE_Y_ADDR) = (uint8_t)r->d;
    RAM16(ALCHEMY_CAST_EFFECT_ID_ADDR) = 4u;
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x8Bu) + 4u));
    soe_io_write8(TM, SOE_A8(r));
    RAM8(MAP_TM_MIRROR_ADDR) = SOE_A8(r);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x8Bu) + 5u));
    soe_io_write8(TS, SOE_A8(r));
    RAM8(MAP_TS_MIRROR_ADDR) = SOE_A8(r);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x8Bu) + 6u));
    soe_io_write8(CGADSUB, SOE_A8(r));
    RAM8(MAP_CGADSUB_MIRROR_ADDR) = SOE_A8(r);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x8Bu) + 7u));
    soe_io_write8(CGWSEL, SOE_A8(r));
    RAM8(MAP_CGWSEL_MIRROR_ADDR) = SOE_A8(r);
    RAM8(CAMERA_SCROLL_MODE_ADDR) = LONG8(SOE_DPPTR(r, 0x8Bu) + 8u);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x8Bu) + 8u));
    r->p &= (uint8_t)~SOE_M;
    RAM16(MAP_HEADER_FLAGS_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + 9u);
    RAM16(ROOM_METATILE_TRIGGER_COUNT_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + 0x000Du);
    RAM16(ROOM_METATILE_TRIGGER_TABLE_PTR_ADDR + 1u) = DP16(r, 0x8Cu);
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x000Fu, DP16(r, 0x8Bu));
    RAM16(ROOM_METATILE_TRIGGER_TABLE_PTR_ADDR) = r->a;
    r->a = soe_adc16(r, 0x000Fu, RAM16(ROOM_METATILE_TRIGGER_COUNT_ADDR));
    r->y = r->a;
    SOE_LOAD(0x9065, r->y);
    RAM16(ROOM_STEP_TRIGGER_COUNT_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    RAM16(ROOM_STEP_TRIGGER_TABLE_PTR_ADDR + 1u) = DP16(r, 0x8Cu);
    r->y += 2u;
    r->a = soe_adc16(r, r->y, DP16(r, 0x8Bu));
    RAM16(ROOM_STEP_TRIGGER_TABLE_PTR_ADDR) = r->a;
    r->a = soe_adc16(r, r->y, RAM16(ROOM_STEP_TRIGGER_COUNT_ADDR));
    RAM16(MAP_PALETTE_INDEX_ADDR) = r->d;
    RAM16(LOADED_PALETTE_TAG_ADDR) = r->d;
    RAM16(ROOM_PALETTES_STREAM_PTR_ADDR) = r->a;
    r->y = r->a;
    r->a = r->d;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90D020u, r);   /* load_up_to_7_tile_families_from_map_palette */
    r->y = RAM16(ROOM_PALETTES_STREAM_PTR_ADDR);
    SOE_LOAD(0x908C, r->y);
    soe_carry(r, true);
    r->a = soe_adc16(r, (uint16_t)((LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu) << 1), RAM16(ROOM_PALETTES_STREAM_PTR_ADDR));
    r->y = r->a;
    SOE_LOAD(0x9099, r->y);
    RAM16(ROOM_PALETTE_CYCLES_STREAM_PTR_ADDR) = r->y;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu;
    r->y++;
    if (r->a != 0) {
        SOE_AT(0x90A5);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0x90A6, r);
            r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
            DP16(r, 0x04u) = r->a;
            DP16(r, 0x02u) = (r->a & 0x0070u) >> 3;
            DP16(r, 0x04u) &= (uint16_t)~0xFFF0u;
            r->y++;
            DP16(r, 0x06u) = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu;
            r->y++;
            kept = (((r->a & 0x0070u) >> 2) & 1u) != 0;
            r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu;
            DP16(r, 0x08u) = r->a;
            r->y++;
            soe_nz16(r, r->a);
            soe_carry(r, kept);
            palette_cycle_setup_bind(soe_pass(r));
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0x90CF);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 2u);
    RAM16(ROOM_TILE_GRAPHICS_STREAM_PTR_ADDR) = r->a;
    r->a = soe_adc16(r, r->a, LONG16(SOE_DPPTR(r, 0x8Bu) + r->y));
    saved_a = r->a;
    SOE_PUSH(0x90D9, saved_a);
    DP16(r, 0x37u) = DP16(r, 0x8Cu);
    r->y += 2u;
    r->a = soe_adc16(r, r->y, DP16(r, 0x8Bu));
    DP16(r, 0x36u) = r->a;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    before = r->a;
    saved_a_2 = before >> 1;
    SOE_PUSH(0x90E9, saved_a_2);
    DP16(r, 0x3Bu) = 0x7FC3u;
    DP16(r, 0x3Au) = 0xC300u;
    r->a = 0xC300u;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    saved_a_3 = saved_a_2;
    SOE_PUSH(0x90F9, saved_a_3);
    saved_x = r->x;
    r->a = saved_a_2;
    soe_nz16(r, r->a);
    soe_call_rts(0x908E80u, r);   /* room_header_reader_entry_stub */
    saved_a_4 = saved_a_3;
    SOE_PUSH(0x9101, saved_a_4);
    RAM16(ACTIVE_ANIM_CHANNELS_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + saved_a) & 0x00FFu;
    DP16(r, 0xA8u) = DP16(r, 0x8Cu);
    r->y = (uint16_t)(saved_a + 1u);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 2u);
    DP16(r, 0xA7u) = (uint16_t)(r->a + DP16(r, 0x8Bu) + (r->p & SOE_C));
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 2u);
    r->y = (uint16_t)(r->a + LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) + (r->p & SOE_C));
    SOE_LOAD(0x911F, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    r->y++;
    RAM16(ROOM_OBJECTS_TABLE_STREAM_PTR_ADDR) = r->y;
    r->a &= 0x00FFu;
    RAM16(ROOM_OBJECTS_COUNT_ADDR) = r->a;
    DP16(r, 0x12u) = r->y;
    r->a = (uint16_t)((r->a << 1) + DP16(r, 0x12u) + ((r->a & 0x8000u) != 0 ? 1 : 0));
    r->y = r->a;
    SOE_LOAD(0x9131, r->y);
    r->a += 2u;
    RAM16(ROOM_COLLISION_STREAM_PTR_ADDR) = r->a;
    r->a += LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    r->y = r->a;
    SOE_LOAD(0x913A, r->y);
    r->a += 2u;
    RAM16(MINIMAP_POI_TYPE_INDEX_ADDR) = r->a;
    RAM16(ROOM_METATILE_STREAM_PTR_ADDR) = (uint16_t)(r->a + LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) + 2u);
    r->y = RAM16(MINIMAP_POI_TYPE_INDEX_ADDR);
    SOE_AT(0x9148);
    SOE_LOAD(0x9148, r->y);
    RAM16(ROOM_METATILE_LAYER_BIT_DEPTH_ADDR) = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y) & 0x00FFu;
    r->y = (uint16_t)(RAM16(ROOM_METATILE_STREAM_PTR_ADDR) + 1u);
    soe_io_write16(WRDIVL, LONG16(SOE_DPPTR(r, 0x8Bu) + r->y));
    r->p |= SOE_M;
    soe_io_write8(WRDIVB, 3u);
    soe_set_a8(r, 3u);
    r->p &= (uint8_t)~SOE_M;
    r->a = soe_io_read16(RDDIVL);
    RAM16(ROOM_METATILE_COUNT_BYTES_ADDR) = (uint16_t)(r->a << 2);
    DP16(r, 0x37u) = DP16(r, 0x8Cu);
    DP16(r, 0x3Bu) = 0x7F00u;
    r->a = RAM16(ROOM_COLLISION_STREAM_PTR_ADDR);
    soe_carry(r, false);
    r->y = r->a;
    r->a = soe_adc16(r, r->a, DP16(r, 0x8Bu));
    DP16(r, 0x36u) = r->a;
    DP16(r, 0x3Au) = 0u;
    r->y++;
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR) = r->a;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x8Bu), RAM16(ROOM_METATILE_STREAM_PTR_ADDR));
    DP16(r, 0x36u) = r->a;
    r->a = RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR);
    DP16(r, 0x3Au) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    r->p |= SOE_M;
    saved_a_5 = RAM8(NMITIMEN_MIRROR_ADDR);
    SOE_PUSH(0x91A7, saved_a_5);
    RAM8(NMITIMEN_MIRROR_ADDR) = 0u;
    soe_io_write8(NMITIMEN, 0u);
    soe_set_a8(r, RAM8(NMITIMEN_MIRROR_ADDR));
    r->p &= (uint8_t)~SOE_M;
    r->y = (uint16_t)(RAM16(ROOM_METATILE_STREAM_PTR_ADDR) + 1u);
    r->a = LONG16(SOE_DPPTR(r, 0x8Bu) + r->y);
    soe_io_write16(WRDIVL, r->a);
    soe_io_write16(0x4315u, r->a);
    soe_io_write16(VMADDL, 0x2000u);
    soe_io_write16(0x4310u, 0x1801u);
    soe_io_write16(0x4312u, RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR));
    r->p |= SOE_M;
    soe_io_write8(VMAIN, 0x80u);
    soe_io_write8(0x4314u, 0x7Fu);
    soe_io_write8(MDMAEN, 2u);
    soe_io_write8(WRDIVB, 6u);
    soe_set_a8(r, 6u);
    r->p &= (uint8_t)~SOE_M;
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x12u) = r->a;
    r->x = RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR);
    SOE_LOAD(0x91F2, r->x);
    DP16(r, 0x14u) = 0u;
    soe_io_write16(VMADDL, 0x2000u);
    r->db = 0x7Fu;
    r->d = 0x2100u;
    r->y = r->a;
    r->a = DP16(r, 0x39u);
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x9208, r);
        soe_carry(r, false);
        do {
            SOE_AT_LOOP(0x9209, r);
            RAM16(ROOM_METATILE_GRID_ADDR + r->x) = DP16(r, 0x39u);
            r->a = soe_adc16(r, r->x, 8u);
            r->x = r->a;
            SOE_LOAD(0x9212, r->x);
            r->y--;
            soe_nz16(r, r->y);
        } while (r->y != 0);
        SOE_AT(0x9216);
        r->a = (uint16_t)(RAM16(0x0014u) + 2u);
        if (r->a == 6u) {
            break;
        }
        SOE_AT(0x9221);
        RAM16(0x0014u) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR));
        r->x = r->a;
        SOE_LOAD(0x922A, r->x);
        r->a = RAM16(0x0012u);
        r->y = r->a;
        soe_nz16(r, r->y);
    }
    SOE_AT(0x9232);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR));
    r->x = r->a;
    SOE_LOAD(0x9237, r->x);
    r->a = RAM16(0x0012u);
    r->y = r->a;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0x923D, r);
        RAM16(ROOM_METATILE_GRID_ADDR + r->x) = 0u;
        r->a = soe_adc16(r, r->x, 8u);
        r->x = r->a;
        SOE_LOAD(0x9244, r->x);
        r->y--;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0x9248);
    r->d = 0u;
    r->db = 0x90u;
    r->p |= SOE_M;
    soe_io_write8(NMITIMEN, saved_a_5);
    RAM8(NMITIMEN_MIRROR_ADDR) = saved_a_5;
    soe_set_a8(r, saved_a_5);
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0xABu) = DP16(r, 0x8Cu);
    r->a = RAM16(ROOM_METATILE_STREAM_PTR_ADDR);
    r->y = (uint16_t)(r->a - 2u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a + LONG16(SOE_DPPTR(r, 0x8Bu) + r->y)), DP16(r, 0x8Bu));
    DP16(r, 0xAAu) = r->a;
    map_tile_anim_and_cuttable_terrain_init_bind(soe_pass(r));
    DP16(r, 0x27u) = 0x7FC3u;
    DP16(r, 0x26u) = 0xC300u;
    DP16(r, 0x2Eu) = 0x2000u;
    r->a = saved_a_4;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90934Bu, r);   /* vram_stream_16x16_tile_column_batch */
    room_canopy_terrain_tilemap_row_stride_index_bind(soe_pass(r));
    r->a = (uint16_t)(RAM16(ROOM_METATILE_LAYER_BIT_DEPTH_ADDR) << 2);
    before_2 = r->a;
    soe_carry(r, (before_2 & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(before_2 << 1), RAM16(ROOM_COMPRESSED_DATA_SIZE_ADDR));
    RAM16(MINIMAP_METATILE_PROP_THRESH_ADDR) = r->a;
    r->p |= SOE_M;
    soe_io_write8(CGADD, 0u);
    soe_io_write8(CGDATA, 0u);
    soe_io_write8(CGDATA, 0u);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x808E9Au, r);   /* map_decompression_terrain_collision_words_dma */
    tile_family_animation_reset_and_init_bind(soe_pass(r));
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    soe_bit_imm(r, RAM16(HUD_DIRTY_UPDATE_FLAGS_ADDR), 2u);
    RAM16(HUD_DIRTY_UPDATE_FLAGS_ADDR) &= (uint16_t)~2u;
    r->a = 2u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    field_cutscene_dialogue_sound_cleanup_bind(soe_pass(r));
    RAM16(VRAM_DMA_LOCK_ADDR)--;
    RAM16(CGRAM_DMA_LOCK_ADDR)--;
    r->a = RAM16(CAMERA_SCROLL_MODE_ADDR);
    before_3 = r->a;
    r->a = (uint16_t)(before_3 << 1);
    r->x = r->a;
    SOE_LOAD(0x92C1, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before_3 & 0x8000u) != 0);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0x8E74u + r->x)), r);
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
