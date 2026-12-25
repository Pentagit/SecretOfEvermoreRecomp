/*
 * $90:819A anim_record_init_with_variant_lookup, RTL, 16-bit A, 16-bit X and Y.
 * Animation script descriptor loader with variant lookup.
 *
 * Selects and initializes an animation script variant based on entity action flags. Inspects header flags at
 * `$C4:0002,X`: if bit 7 is set, applies variant offset from table `$90:816B`; if bit 14 is set, applies offset from
 * table `$90:815B`. Passes resolved script pointer into `anim_record_init_from_script_ref` (`$90:817B`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_ENTRY_DB(anim_record_init_with_variant_lookup, 0x90817B)

SOE_BIND(anim_record_init_with_variant_lookup, 0x90819A, RTL)
{
    uint16_t saved_a;

    SOE_AT(0x819A);
    saved_a = r->a;
    r->a = ROM16(0xC40002u + r->x);
    if ((int16_t)r->a < 0) {
        SOE_AT(0x81B3);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, ROM16(0x90816Bu + saved_a));
        r->x = r->a;
        soe_nz16(r, r->x);
        anim_record_init_from_script_ref_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x81A1);
    if ((r->a & 0x4000u) == 0) {
        SOE_AT(0x81B0);
        r->a = saved_a;
        soe_nz16(r, r->a);
        anim_record_init_from_script_ref_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x81A6);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, ROM16(0x90815Bu + saved_a));
    r->x = r->a;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
}
