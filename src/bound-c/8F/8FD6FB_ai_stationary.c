/*
 * $8F:D6FB ai_stationary, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $08 STATIONARY — engage test, face 4 ways, attack.
 *
 * Never moves. When charged it rolls its `+$15` chance each decision and attacks a living party member inside its `+$13`
 * square, turned toward it in one of the four cardinal directions.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void face_cardinal_bind(soe_regs r);   /* $80:AE78 */
void select_attack_level_by_stamina_bind(soe_regs r);   /* $90:82D8 */

SOE_ENTRY_DB(ai_stationary, 0x8FD69B, 0x9082D8)

SOE_BIND(ai_stationary, 0x8FD6FB, RTL)
{
    SOE_AT(0xD6FB);
    soe_call_rts(0x8FD69Bu, r);   /* enemy_ai_check_aggro */
    face_cardinal_bind(soe_pass(r));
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
