/**
 * Routine: $90:8317 (anim_select_attack_tier3)
 * Bank: $90 (ROM Offset: $108317)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_ram.h"

#define AMMO_BASED_ATTACK_ANIM_ID 0x41CAu
#define UNARMED_FALLBACK_ANIM_ID  0x3EEEu
#define ANIM_RECORD_ROM_BASE      0xC40000u
#define ANIM_MIRROR_FACING_BIT    0x4000u
#define ANIM_FACING_SWAP_TABLE    0x90815Bu

void entity_set_flag_0040_bind(soe_regs r);

/**
 * Dispatches attack animation A on entity DB:Y: returns immediately if A == 0,
 * consumes Bazooka ammo if A == $41CA (falling back to $3EEE when empty),
 * toggles mirrored facing if the animation record carries bit $4000, and
 * tail-jumps to entity_set_flag_0040 ($90:811B).
 */
SOE_WRAM_DB(anim_select_attack_tier3)

SOE_ENTRY_DB(anim_select_attack_tier3, 0x90811B)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(anim_select_attack_tier3, 0x908317, RTL)
{
    uint16_t before;

    SOE_AT(0x8317);
    if (r->p & SOE_Z) {
        SOE_AT(0x8359);
        return;
    }
    SOE_AT(0x8319);
    soe_cmp16(r, r->a, 0x41CAu);
    if (r->a == 0x41CAu) {
        SOE_AT(0x831E);
        r->a = ABS16(r, AMMO_SELECTED_TYPE_ADDR) & 0x00FEu;
        before = r->a;
        r->x = before >> 1;
        SOE_LOAD(0x8325, r->x);
        r->a = ABSI16(r, AMMO_THUNDER_BALL_ADDR, r->x) & 0x00FFu;
        soe_carry(r, (before & 1u) != 0);
        if (r->a != 0) {
            SOE_AT(0x8333);
            ABSI8(r, AMMO_THUNDER_BALL_ADDR, r->x) = (uint8_t)(SOE_A8(r) - 1u);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) - 1u));
            r->a = 0x41CAu;
        } else {
            SOE_AT(0x832E);
            r->a = 0x3EEEu;
        }
    }
    SOE_AT(0x833E);
    r->x = r->a;
    SOE_LOAD(0x833E, r->x);
    r->a = ROM16(0xC40002u + r->x);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x4000u);
    if ((r->a & 0x4000u) == 0) {
        SOE_AT(0x8356);
        entity_set_flag_0040_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x8348);
    DP16(r, 0x12u) = r->x;
    r->x = ABSI16(r, 0x0022u, r->y);
    SOE_LOAD(0x834A, r->x);
    r->a = ROM16(0x90815Bu + r->x);
    ABSI16(r, 0x0022u, r->y) = r->a;
    r->x = DP16(r, 0x12u);
    soe_nz16(r, r->x);
    SOE_AT(0x8356);
    entity_set_flag_0040_bind(soe_pass(r));
}
