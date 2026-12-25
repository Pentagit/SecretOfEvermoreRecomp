/*
 * $8F:D8D2 enemy_ai_filter_untargeted, RTS, 16-bit A, 16-bit X and Y.
 * Enemy AI Aggro Filter for Untargeted Entities.
 *
 * Enemy target acquisition filter: - Tests entity flag bit 5 (`0x0020`). - Prevents monsters and hostile turrets from
 * locking onto props, invisible triggers, or friendly NPCs.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(enemy_ai_filter_untargeted, 0x8FD8D2, RTS)
{
    SOE_AT(0xD8D2);
    r->a = ABSI16(r, 0x0010u, r->x);
    if ((r->a & 0x0020u) != 0) {
        SOE_AT(0xD911);
        ABSI16(r, 0x0024u, r->y) = r->d;
        r->a = r->d;
        r->x = r->d;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0xD8DA);
    r->a = ABSI16(r, 0x0014u, r->x);
    if ((r->a & 0x0100u) != 0) {
        SOE_AT(0xD911);
        ABSI16(r, 0x0024u, r->y) = r->d;
        r->a = r->d;
        r->x = r->d;
        soe_nz16(r, r->x);
        return;
    }
    SOE_AT(0xD8E2);
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->x) - ABSI16(r, 0x001Au, r->y));
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Cu, r->x), ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x04u) = r->a;
    ABSI16(r, 0x0024u, r->y) = r->x;
    r->a = r->x;
    soe_nz16(r, r->a);
}
