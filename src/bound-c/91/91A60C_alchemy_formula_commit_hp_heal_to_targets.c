/*
 * $91:A60C alchemy_formula_commit_hp_heal_to_targets, RTS, 16-bit A, 16-bit X and Y.
 * Commit formula HP healing across target entities and update HUD.
 *
 * Traverses target entities at `+$2E,Y`. Retrieves max HP from character stat record `$8E:000F,X`, adds formula heal
 * amount `+$AA,X` to current HP `+$2A,X` (clamping to max HP), and updates HUD display by invoking
 * `hud_render_entity_hp_string` (`$8F:9144`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_formula_commit_hp_heal_to_targets, 0x91A60C, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA60C);
    DP16(r, 0x6Cu) = r->y;
    for (;;) {
        SOE_AT_LOOP(0xA60E, r);
        r->x = ABSI16(r, 0x002Eu, r->y);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0xA613);
        DP16(r, 0x16u) = ABSI16(r, 0x002Au, r->x);
        DP16(r, 0x1Au) = r->x;
        r->x = ABSI16(r, 0x0060u, r->x);
        DP16(r, 0x18u) = ABSI16(r, 0x000Fu, r->x);
        r->x = DP16(r, 0x1Au);
        r->a = ABSI16(r, 0x00AAu, r->x);
        ABSI16(r, 0x00AAu, r->x) = 0u;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x16u));
        soe_cmp16(r, r->a, DP16(r, 0x18u));
        if (r->a >= DP16(r, 0x18u)) {
            SOE_AT(0xA632);
            r->a = DP16(r, 0x18u);
            soe_nz16(r, r->a);
        }
        SOE_AT(0xA634);
        ABSI16(r, 0x002Au, r->x) = r->a;
        saved_y = r->y;
        SOE_PUSH(0xA637, saved_y);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
        r->y = (uint16_t)(saved_y + 2u);
        soe_nz16(r, r->y);
    }
    SOE_AT(0xA641);
    r->y = DP16(r, 0x6Cu);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
