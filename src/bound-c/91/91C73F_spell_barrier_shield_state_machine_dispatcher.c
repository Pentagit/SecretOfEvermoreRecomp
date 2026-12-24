/*
 * $91:C73F spell_barrier_shield_state_machine_dispatcher, RTL, 16-bit A, 16-bit X and Y.
 * State machine dispatcher for active Barrier and Defend magical shield effects.
 *
 * Low confidence — State machine dispatcher for active Barrier and Defend magical shield effects.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(spell_barrier_shield_state_machine_dispatcher)

SOE_BIND(spell_barrier_shield_state_machine_dispatcher, 0x91C73F, RTL)
{
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0xC73F);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->a = RAM16(BARRIER_STATE_OR_LIFETIME_ADDR);
    if (r->a == 0) {
        SOE_AT(0xC7A6);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC74D);
    if (r->a == 1u) {
        SOE_AT(0xC7C2);
        RAM16(BARRIER_WINDOW_CENTER_X_ADDR) = RAM16(BARRIER_CENTER_X_ADDR);
        RAM16(BARRIER_SCANLINE_OFFSET_ADDR) = RAM16(BARRIER_CENTER_Y_ADDR);
        RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = 2u;
        r->a = RAM16(BARRIER_EXPANSION_RATE_ADDR);
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xC7E7);
            r->a = (uint16_t)((r->a ^ 0xFFFFu) + 1u);
            RAM16(BARRIER_WINDOW_ALIGN_PAD_ADDR) = r->a;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            soe_call_rtl(0x91C7F5u, r);   /* spell_barrier_collision_box_clear_and_init */
            r->db = caller_db;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xC7DD);
        RAM16(BARRIER_WINDOW_EXPANSION_RATE_ADDR) = r->a;
        soe_carry(r, true);
        soe_call_rtl(0x91C7F5u, r);   /* spell_barrier_collision_box_clear_and_init */
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC752);
    soe_cmp16(r, r->a, 2u);
    if (r->a == 2u) {
        SOE_AT(0xC7A0);
        soe_call_rtl(0x91C899u, r);   /* collision_tilemap_spatial_raycast_and_barrier_test */
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC757);
    if (r->a == 3u) {
        SOE_AT(0xC76C);
        RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = 2u;
        RAM16(BARRIER_WINDOW_CENTER_X_ADDR) = RAM16(BARRIER_CENTER_X_ADDR);
        r->a = RAM16(BARRIER_CENTER_Y_ADDR);
        before = r->a;
        RAM16(BARRIER_SCANLINE_OFFSET_ADDR) = (uint16_t)(before << 1);
        r->a = RAM16(BARRIER_EXPANSION_RATE_ADDR);
        soe_carry(r, (before & 0x8000u) != 0);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xC793);
            RAM16(BARRIER_WINDOW_ALIGN_PAD_ADDR) = (uint16_t)((r->a ^ 0xFFFFu) + 1u);
            RAM16(BARRIER_WINDOW_MODE_ADDR) = r->d;
            r->db = caller_db;
            r->a = r->d;
            soe_nz8(r, caller_db);
            return;
        }
        SOE_AT(0xC788);
        RAM16(BARRIER_WINDOW_EXPANSION_RATE_ADDR) = r->a;
        RAM16(BARRIER_WINDOW_MODE_ADDR) = 1u;
        r->db = caller_db;
        r->a = 1u;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC75C);
    soe_cmp16(r, r->a, 4u);
    if (r->a == 4u) {
        SOE_AT(0xC7A8);
        RAM16(PPU_SHADOW_W12SEL_ADDR) = r->d;
        RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = r->d;
        r->a = r->d;
        RAM8(PPU_SHADOW_WOBJSEL_ADDR) = SOE_A8(r);
        soe_set_a8(r, DP8(r, 0x72u) & 0xDFu);
        DP8(r, 0x72u) = SOE_A8(r);
        RAM16(PPU_WINDOW_LOGIC_FLAG_ADDR) = 0u;
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0xC761);
    r->a = (uint16_t)(RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) - 1u);
    RAM16(BARRIER_STATE_OR_LIFETIME_ADDR) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
