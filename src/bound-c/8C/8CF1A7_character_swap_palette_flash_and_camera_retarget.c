/*
 * $8C:F1A7 character_swap_palette_flash_and_camera_retarget, RTL, 16-bit A, 16-bit X and Y.
 * Handles visual transitions, palette flashes, and companion anchor retargeting when switching active characters.
 *
 * Low confidence — Handles visual transitions, palette flashes, and companion anchor retargeting when switching active
 * characters.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */
void companion_waypoint_anchor_init_bind(soe_regs r);   /* $8F:9937 */
void waypoint_node_release_bind(soe_regs r);   /* $8F:9916 */

SOE_ENTRY_DB(character_swap_palette_flash_and_camera_retarget, 0x8F9937, 0x8F9916)

SOE_BIND(character_swap_palette_flash_and_camera_retarget, 0x8CF1A7, RTL)
{
    uint8_t caller_db;
    uint16_t kept;

    SOE_AT(0xF1A7);
    r->a = ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR);
    ABS16(r, WEAPON_CHARGE_LEVEL_STAGE_ADDR) = 0u;
    if (r->a != 0) {
        SOE_AT(0xF1AF);
        caller_db = r->db;
        r->db = 0x8Cu;
        DP16(r, 0x28u) = 0x007Eu;
        soe_carry(r, false);
        r->a = soe_adc16(r, 0x6187u, 0x01C2u);
        DP16(r, 0x26u) = r->a;
        DP16(r, 0x2Eu) = 0x00E1u;
        r->a = 0x00E1u;
        r->x = 0x003Eu;
        soe_nz16(r, r->x);
        cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
        r->db = caller_db;
    }
    SOE_AT(0xF1CD);
    r->a = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    r->x = r->a;
    r->a ^= 0x01BEu;
    ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR) = r->a;
    r->y = r->a;
    kept = ABSI16(r, 0x002Eu, r->a);
    r->a = 0x0400u;
    soe_cmp16(r, 0x0400u, kept);
    if ((int16_t)(0x0400u - kept) < 0) {
        SOE_AT(0xF1E0);
        ABSI16(r, 0x002Eu, r->y) = r->a;
    }
    SOE_AT(0xF1E3);
    ABSI16(r, 0x0012u, r->x) &= 0xF7FFu;
    r->a = ABSI16(r, 0x0098u, r->y);
    ABSI16(r, 0x0098u, r->x) = r->a;
    DP16(r, 0x4Eu) = r->a;
    ABSI16(r, 0x0098u, r->y) = 0xFFFFu;
    DP16(r, 0x4Cu) = r->x;
    r->a = r->x;
    r->x = DP16(r, 0x4Eu);
    ABSI16(r, ACTOR_PARENT_LINKS_ADDR, r->x) = r->a;
    soe_nz16(r, r->x);
    companion_waypoint_anchor_init_bind(soe_pass(r));
    r->y = ABS16(r, CAMERA_TARGET_ACTOR_PTR_ADDR);
    r->x = ABSI16(r, 0x006Au, r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xF215);
        return;
    }
    SOE_AT(0xF20E);
    waypoint_node_release_bind(soe_pass(r));
    ABSI16(r, 0x006Au, r->y) = r->a;
    SOE_AT(0xF215);
}
