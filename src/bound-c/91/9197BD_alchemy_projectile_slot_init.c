/*
 * $91:97BD alchemy_projectile_slot_init, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy projectile/spell slot descriptor initializer.
 *
 * Initializes an alchemy projectile or particle effect slot (`Y`). If animation script index `X` is valid (not `$FFFF`),
 * binds animation bytecode via `anim_record_init_from_script_ref` (`$90:817B`). Clears projectile active flag bit 1 in
 * `+$26,Y`, clears frame and coordinate offsets `+$06..+$0C`, and points sub-slot link field `+$2C,Y` to internal
 * sub-record `Y + $2E`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_ENTRY_DB(alchemy_projectile_slot_init, 0x90817B)

SOE_BIND(alchemy_projectile_slot_init, 0x9197BD, RTL)
{
    SOE_AT(0x97BD);
    soe_cmp16(r, r->x, 0xFFFFu);
    if (r->x != 0xFFFFu) {
        SOE_AT(0x97C2);
        anim_record_init_from_script_ref_bind(soe_pass(r));
    }
    SOE_AT(0x97C6);
    ABSI16(r, 0x0026u, r->y) = 0xFFFDu & ABSI16(r, 0x0026u, r->y);
    ABSI16(r, 0x0006u, r->y) = r->d;
    ABSI16(r, 0x0008u, r->y) = r->d;
    ABSI16(r, 0x000Au, r->y) = r->d;
    ABSI16(r, 0x000Cu, r->y) = r->d;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Eu);
    ABSI16(r, 0x002Cu, r->y) = r->a;
}
