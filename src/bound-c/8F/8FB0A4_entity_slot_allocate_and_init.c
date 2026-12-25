/*
 * $8F:B0A4 entity_slot_allocate_and_init, RTL, 16-bit A, 16-bit X and Y.
 * Entity Slot Allocator & Attribute Initializer.
 *
 * Initializes an allocated entity slot for new projectiles or NPCs: - Increments active and total entity count registers
 * `$1072` and `$1074`. - Injects origin coordinates `$46` and `$48`. - Cleanses all 4 status effect slots (`+$46`,
 * `+$4C`, `+$52`, `+$58`) by writing `$FFFF` to prevent stale buff/ailment corruption. - Sets parent entity link `+$60`
 * and default heading `+$22 = 0x0008` (Down). Full clean C decompilation: `docs/disassembly/combat/projectiles.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void tile_property_at_pixel_xy_bind(soe_regs r);   /* $90:9815 */
void elevation_ramp_plane_project_bind(soe_regs r);   /* $8F:A93B */
void combat_enemy_defeated_soul_vapor_fx_init_bind(soe_regs r);   /* $90:CCF6 */

SOE_WRAM_DB(entity_slot_allocate_and_init)

SOE_ENTRY_DB(entity_slot_allocate_and_init, 0x8FC2E4, 0x8FC40F)

SOE_BIND(entity_slot_allocate_and_init, 0x8FB0A4, RTL)
{
    SOE_AT(0xB0A4);
    ABS16(r, ROOM_SPAWNED_ENTITY_COUNT_ADDR)++;
    ABS16(r, ROOM_CUMULATIVE_SPAWN_COUNT_ADDR)++;
    r->x = DP16(r, 0x46u);
    r->y = DP16(r, 0x48u);
    soe_nz16(r, r->y);
    tile_property_at_pixel_xy_bind(soe_pass(r));
    elevation_ramp_plane_project_bind(soe_pass(r));
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xB0B8, r->x);
    r->y = DP16(r, 0x4Cu);
    ABSI16(r, 0x0060u, r->y) = r->x;
    ABSI16(r, 0x0010u, r->y) = ABSI16(r, 0x0010u, r->y) | DP16(r, 0x08u) | LONG16(0x8E0005u + r->x);
    ABSI16(r, 0x0022u, r->y) = 8u;
    ABSI16(r, 0x0046u, r->y) = 0xFFFFu;
    ABSI16(r, 0x004Cu, r->y) = 0xFFFFu;
    ABSI16(r, 0x0052u, r->y) = 0xFFFFu;
    ABSI16(r, 0x0058u, r->y) = 0xFFFFu;
    ABSI16(r, 0x006Au, r->y) = 0xFFFFu;
    ABSI16(r, 0x006Cu, r->y) = 0xFFFFu;
    ABSI16(r, 0x0066u, r->y) = 0xFFFFu;
    ABSI16(r, 0x0006u, r->y) = r->d;
    ABSI16(r, 0x0008u, r->y) = r->d;
    ABSI16(r, 0x000Au, r->y) = r->d;
    ABSI16(r, 0x003Eu, r->y) = r->d;
    ABSI16(r, 0x0012u, r->y) = r->d;
    ABSI16(r, 0x0014u, r->y) = r->d;
    ABSI16(r, 0x0082u, r->y) = r->d;
    ABSI16(r, 0x0042u, r->y) = r->d;
    ABSI16(r, 0x0044u, r->y) = r->d;
    ABSI16(r, 0x0048u, r->y) = r->d;
    ABSI16(r, 0x004Au, r->y) = r->d;
    ABSI16(r, 0x004Eu, r->y) = r->d;
    ABSI16(r, 0x0050u, r->y) = r->d;
    ABSI16(r, 0x0054u, r->y) = r->d;
    ABSI16(r, 0x0056u, r->y) = r->d;
    ABSI16(r, 0x005Au, r->y) = r->d;
    ABSI16(r, 0x005Cu, r->y) = r->d;
    ABSI16(r, 0x0068u, r->y) = r->d;
    ABSI16(r, 0x0064u, r->y) = r->d;
    ABSI16(r, 0x0076u, r->y) = r->d;
    ABSI16(r, 0x0078u, r->y) = r->d;
    ABSI16(r, 0x007Au, r->y) = r->d;
    ABSI16(r, 0x007Cu, r->y) = r->d;
    ABSI16(r, 0x007Eu, r->y) = r->d;
    ABSI16(r, 0x001Eu, r->y) = r->d;
    ABSI16(r, 0x0020u, r->y) = r->d;
    ABSI16(r, 0x0080u, r->y) = r->d;
    ABSI16(r, 0x0036u, r->y) = r->d;
    ABSI16(r, 0x0038u, r->y) = r->d;
    ABSI16(r, 0x008Cu, r->y) = r->d;
    ABS16(r, AUDIO_MUTING_FLAG_ADDR) = r->d;
    ABS16(r, DOG_INPUT_MODE_ADDR) = r->d;
    ABSI16(r, 0x002Eu, r->y) = 0x0400u;
    ABSI16(r, 0x0024u, r->y) = ABS16(r, SRAM_BOSS_DEFEATED_FLAGS_ADDR);
    ABS16(r, SRAM_BOSS_DEFEATED_FLAGS_ADDR) = r->d;
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xB159, r->x);
    ABSI16(r, 0x002Au, r->y) = LONG16(0x8E000Fu + r->x);
    ABSI16(r, 0x002Cu, r->y) = LONG16(0x8E0011u + r->x);
    ABSI16(r, 0x0040u, r->y) = LONG16(0x8E0017u + r->x);
    r->a = ABS16(r, QUEUED_ROOM_EXIT_TRIGGER_1_ADDR);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xB175);
        ABSI16(r, 0x0040u, r->y) = r->a;
    }
    SOE_AT(0xB178);
    r->a = ABS16(r, ENTITY_SPAWN_OVERRIDE_X_ADDR);
    soe_cmp16(r, r->a, 0x8000u);
    if (r->a == 0x8000u) {
        SOE_AT(0xB194);
        ABSI16(r, 0x0026u, r->y) = DP16(r, 0x46u);
        r->a = DP16(r, 0x48u);
        ABSI16(r, 0x0028u, r->y) = r->a;
        soe_nz16(r, r->a);
    } else {
        SOE_AT(0xB180);
        ABSI16(r, 0x0026u, r->y) = r->a;
        ABSI16(r, 0x0028u, r->y) = ABS16(r, ENTITY_SPAWN_OVERRIDE_Y_ADDR);
        ABS16(r, ENTITY_SPAWN_OVERRIDE_X_ADDR) = 0x8000u;
        ABS16(r, ENTITY_SPAWN_OVERRIDE_Y_ADDR) = 0x8000u;
        r->a = 0x8000u;
        soe_nz16(r, r->a);
    }
    SOE_AT(0xB19E);
    soe_call_rtl(0x8FC2E4u, r);   /* entity_set_position_with_z */
    soe_call_rts(0x8FC40Fu, r);   /* entity_sleep_wake */
    combat_enemy_defeated_soul_vapor_fx_init_bind(soe_pass(r));
    r->x = DP16(r, 0x4Cu);
    soe_nz16(r, r->x);
}
