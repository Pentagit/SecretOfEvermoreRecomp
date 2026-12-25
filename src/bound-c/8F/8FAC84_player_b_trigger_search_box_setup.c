/*
 * $8F:AC84 player_b_trigger_search_box_setup, RTL, 16-bit A, 16-bit X and Y.
 * Player interaction search box projector for B-button triggers.
 *
 * Projects a 16-pixel interaction box in front of the player character when pressing the B button to detect NPC dialogue
 * and interactive objects. Copies player position into `$46`/`$48`, projects 16 pixels forward using facing direction
 * vector table at `($C3FF,X)`, prepares map trigger descriptors from `$1067..$106A`, and branches to trigger cell
 * evaluation routine `$8F:ACCE`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(player_b_trigger_search_box_setup)

SOE_ENTRY_DB(player_b_trigger_search_box_setup, 0x8CCE5C)

SOE_BIND(player_b_trigger_search_box_setup, 0x8FAC84, RTL)
{
    uint16_t before;

    SOE_AT(0xAC84);
    r->y = DP16(r, 0x4Cu);
    SOE_LOAD(0xAC84, r->y);
    DP16(r, 0x46u) = ABSI16(r, 0x001Au, r->y);
    DP16(r, 0x48u) = ABSI16(r, 0x001Cu, r->y);
    DP16(r, 0x12u) = 0x0010u;
    r->x = ABSI16(r, 0x0022u, r->y);
    SOE_LOAD(0xAC95, r->x);
    r->a = 0x0010u;
    soe_nz16(r, r->x);
    soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xC3FFu + r->x)), r);
    DP16(r, 0x26u) = ABS16(r, ROOM_STEP_TRIGGER_TABLE_PTR_ADDR);
    DP16(r, 0x27u) = ABS16(r, ROOM_STEP_TRIGGER_TABLE_PTR_ADDR + 1u);
    DP16(r, 0x12u) = ABS16(r, ROOM_STEP_TRIGGER_COUNT_ADDR);
    DP16(r, 0x14u) = 1u;
    SOE_AT(0xACCE);
    DP16(r, 0x46u) = (uint16_t)((DP16(r, 0x46u) >> 4) + ABS16(r, ROOM_TRIGGER_ORIGIN_X_ADDR));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x48u) >> 4, ABS16(r, ROOM_TRIGGER_ORIGIN_Y_ADDR));
    DP16(r, 0x48u) = r->a;
    r->p |= SOE_M;
    r->y = 0u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xACEB, r);
        soe_cmp16(r, r->y, DP16(r, 0x12u));
        if (r->y >= DP16(r, 0x12u)) {
            goto at_AD4E;
        }
        SOE_AT(0xACEF);
        soe_set_a8(r, DP8(r, 0x48u));
        if (SOE_A8(r) < LONG8(SOE_DPPTR(r, 0x26u) + r->y)) {
            SOE_AT(0xAD44);
            r->y++;
        } else {
            SOE_AT(0xACF5);
            r->y++;
            soe_set_a8(r, DP8(r, 0x46u));
            if (SOE_A8(r) >= LONG8(SOE_DPPTR(r, 0x26u) + r->y)) {
                SOE_AT(0xACFC);
                r->y++;
                soe_set_a8(r, DP8(r, 0x48u));
                if (SOE_A8(r) >= LONG8(SOE_DPPTR(r, 0x26u) + r->y)) {
                    goto at_AD46;
                }
                SOE_AT(0xAD03);
                r->y++;
                soe_set_a8(r, DP8(r, 0x46u));
                if (SOE_A8(r) >= LONG8(SOE_DPPTR(r, 0x26u) + r->y)) {
                    goto at_AD47;
                }
                break;
            }
        }
        SOE_AT(0xAD45);
        r->y++;
    at_AD46:
        SOE_AT(0xAD46);
        r->y++;
    at_AD47:
        SOE_AT(0xAD47);
        r->y += 3u;
        soe_cmp16(r, r->y, DP16(r, 0x12u));
        if (r->y >= DP16(r, 0x12u)) {
            goto at_AD4E;
        }
    }
    SOE_AT(0xAD0A);
    r->p &= (uint8_t)~SOE_M;
    r->y++;
    r->x = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
    r->y = DP16(r, 0x4Cu);
    SOE_LOAD(0xAD10, r->y);
    r->a = DP16(r, 0x14u);
    if (r->a == 0) {
        SOE_AT(0xAD16);
        soe_cmp16(r, r->x, ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR));
        if (r->x == ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR)) {
            SOE_AT(0xAD50);
            return;
        }
        SOE_AT(0xAD1B);
        ABS16(r, TRIGGER_SCRIPT_LOCK_ADDR) = r->x;
    }
    SOE_AT(0xAD1E);
    ABS16(r, ENGINE_CONTEXT_SCRATCH_21_ADDR) = ABSI16(r, 0x001Au, r->y);
    ABS16(r, ENGINE_CONTEXT_SCRATCH_23_ADDR) = ABSI16(r, 0x001Cu, r->y);
    r->a = (ABSI16(r, 0x0018u, r->y) & 0x0030u) >> 3;
    before = r->a;
    ABS16(r, TRIGGER_INTERACTION_FACING_ADDR) = before >> 1;
    r->a = ABSI16(r, 0x0018u, r->y) & 0x0040u;
    ABS16(r, TRIGGER_INTERACTION_FLAGS_ADDR) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, (before & 1u) != 0);
    soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
    return;
at_AD4E:
    SOE_AT(0xAD4E);
    r->p &= (uint8_t)~SOE_M;
    SOE_AT(0xAD50);
}
