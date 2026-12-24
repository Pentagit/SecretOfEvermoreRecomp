/*
 * $8F:D708 ai_stationary_diagonal, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $1C STATIONARY_DIAGONAL — STATIONARY facing a diagonal.
 *
 * `STATIONARY`, but it turns to one of the four diagonals.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */

SOE_ENTRY_DB(ai_stationary_diagonal, 0x8FD69B, 0x9082D8)

SOE_BIND(ai_stationary_diagonal, 0x8FD708, RTL)
{
    SOE_AT(0xD708);
    soe_call_rts(0x8FD69Bu, r);   /* enemy_ai_check_aggro */
    soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
    ABSI16(r, 0x0022u, r->y) = r->a;
    SOE_AT(0xDC1D);
    ABSI16(r, 0x0024u, r->y) = r->x;
    if (ABSI16(r, 0x0080u, r->x) != 0) {
        SOE_AT(0xDC2A);
        ABSI16(r, 0x0078u, r->y) = 7u;
        r->a = 7u;
        soe_nz16(r, r->a);
        select_attack_level_by_stamina_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xDC26);
    ABSI16(r, 0x0080u, r->x) = r->y;
    SOE_AT(0xDC2A);
    ABSI16(r, 0x0078u, r->y) = 7u;
    r->a = 7u;
    soe_nz16(r, r->a);
    select_attack_level_by_stamina_bind(soe_pass(r));
}
