/*
 * $91:9B62 alchemy_effect_slot_advance_script_or_tick, RTS, 16-bit A, 16-bit X and Y.
 * Evaluate alchemy effect slot duration and advance bytecode script.
 *
 * Evaluates effect slot status via `func_9197E5`. If carry set, advances script counter `+$14,Y` by 2 and returns. If
 * duration timer `+$54,Y` is positive, decrements it; when it reaches 0, branches to script destination `+$56,Y`;
 * otherwise initializes/resets animation record via `func_9080D2` (`$90:80D2`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_effect_slot_advance_script_or_tick, 0x9197E5, 0x9080D2)

SOE_BIND(alchemy_effect_slot_advance_script_or_tick, 0x919B62, RTS)
{
    SOE_AT(0x9B62);
    soe_call_rtl(0x9197E5u, r);   /* alchemy_effect_check_target_proximity */
    if (!(r->p & SOE_C)) {
        SOE_AT(0x9B72);
        r->a = ABSI16(r, 0x0054u, r->y);
        soe_nz16(r, r->a);
        if ((int16_t)r->a < 0) {
            SOE_AT(0x9B85);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x9B77);
        r->a--;
        ABSI16(r, 0x0054u, r->y) = r->a;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0x9B85);
            soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x9B7D);
        r->a = ABSI16(r, 0x0056u, r->y);
        ABSI16(r, 0x0014u, r->y) = r->a;
        soe_nz16(r, r->a);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x9B68);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, r->y) + 2u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
