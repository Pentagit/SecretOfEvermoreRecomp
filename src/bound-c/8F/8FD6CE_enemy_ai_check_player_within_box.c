/*
 * $8F:D6CE enemy_ai_check_player_within_box, RTS, 16-bit A, 16-bit X and Y.
 * Check player presence within rectangular bounding box for enemy AI.
 *
 * Enemy AI aggro check. Checks target HP `+$2A,X != 0`. Computes absolute Manhattan distance $\Delta X = |+$1A,X -
 * +$1A,Y|$ and $\Delta Y = |+$1C,X - +$1C,Y|$. If both deltas are within detection threshold `<$06`, pulls return
 * address from stack to trigger combat engagement.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(enemy_ai_check_player_within_box, 0x8FD6CE, RTS)
{
    uint16_t pulled;

    SOE_AT(0xD6CE);
    r->a = ABSI16(r, 0x002Au, r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xD6FA);
        return;
    }
    SOE_AT(0xD6D3);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->x), ABSI16(r, 0x001Au, r->y));
    DP16(r, 0x02u) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0xD6DE);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xD6E2);
    soe_cmp16(r, r->a, DP16(r, 0x06u));
    if (r->a >= DP16(r, 0x06u)) {
        SOE_AT(0xD6FA);
        return;
    }
    SOE_AT(0xD6E6);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x04u) = r->a;
    if (r->p & SOE_N) {
        SOE_AT(0xD6F1);
        r->a = (uint16_t)((r->a - 1u) ^ 0xFFFFu);
    }
    SOE_AT(0xD6F5);
    soe_cmp16(r, r->a, DP16(r, 0x06u));
    if (r->a >= DP16(r, 0x06u)) {
        SOE_AT(0xD6FA);
        return;
    }
    SOE_AT(0xD6F9);
    pulled = soe_pull16(0x8FD6F9u);
    r->a = pulled;
    soe_nz16(r, r->a);
    SOE_AT(0xD6FA);
}
