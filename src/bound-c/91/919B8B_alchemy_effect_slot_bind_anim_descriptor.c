/*
 * $91:9B8B alchemy_effect_slot_bind_anim_descriptor, RTS, 16-bit A, 16-bit X and Y.
 * Clear animation lock flag and bind animation script descriptor.
 *
 * Clears bit 1 in animation flags `+$26,Y`. Advances script PC `+$14,Y` by 4 bytes, reads 16-bit animation descriptor
 * from `$91:0002,X`, and initializes animation state via `func_90817B` (`$90:817B`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_ENTRY_DB(alchemy_effect_slot_bind_anim_descriptor, 0x90817B)

SOE_BIND(alchemy_effect_slot_bind_anim_descriptor, 0x919B8B, RTS)
{
    SOE_AT(0x9B8B);
    ABSI16(r, 0x0026u, r->y) &= 0xFFFDu;
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0x9B97, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    r->a = LONG16(0x910002u + r->x);
    r->x = r->a;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    soe_carry(r, true);
}
