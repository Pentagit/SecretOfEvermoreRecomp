/*
 * $91:C5EE alchemy_vfx_allocate_palette_and_link, RTS, 16-bit A, 16-bit X and Y.
 * Allocate CGRAM palette slot and link alchemy VFX effect.
 *
 * Allocates a CGRAM palette slot for alchemy visual effects. Advances bytecode script offset `+$14,Y` by 4 bytes and
 * retrieves palette index from `$91:0002,X`. For high entity indices (`+$2E,Y >= $4E89`), commits palette to hardware
 * slots `$0C` or `$0E` via `load_sprite_palette` (`$90:CF3A`); otherwise borrows slot 4 via `palette_steal_slot_4`
 * (`$90:CE92`). Links slot via `func_90CE15`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void palette_slot_assign_to_entity_bind(soe_regs r);   /* $90:CE15 */

SOE_ENTRY_DB(alchemy_vfx_allocate_palette_and_link, 0x90CE15)

SOE_BIND(alchemy_vfx_allocate_palette_and_link, 0x91C5EE, RTS)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xC5EE);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->x = r->a;
    SOE_LOAD(0xC5F1, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    ABSI16(r, 0x0014u, r->y) = r->a;
    saved_y = r->y;
    r->a = LONG16(0x910002u + r->x);
    r->x = ABSI16(r, 0x002Eu, r->y);
    soe_cmp16(r, r->x, 0x4E89u);
    if (r->x < 0x4E89u) {
        SOE_AT(0xC61E);
        soe_call_rtl(0x90CE92u, r);   /* palette_steal_slot_4 */
    } else {
        SOE_AT(0xC606);
        saved_a = r->a;
        SOE_PUSH(0xC606, saved_a);
        r->a = 0x000Cu;
        soe_cmp16(r, r->x, 0x4E89u);
        if (r->x != 0x4E89u) {
            SOE_AT(0xC60F);
            r->a = 0x000Eu;
        }
        SOE_AT(0xC612);
        r->x = r->a;
        SOE_LOAD(0xC612, r->x);
        ABSI16(r, SOUND_COMMAND_MAILBOX_ADDR, r->x) = saved_a;
        r->a = saved_a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x90CF3Au, r);   /* load_sprite_palette */
        r->a = r->x;
    }
    SOE_AT(0xC622);
    ABSI16(r, 0x000Cu, r->y) = r->a;
    r->x = r->y;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xC62E, r);
        r->y = ABSI16(r, 0x002Eu, r->x);
        soe_nz16(r, r->y);
        if (r->y != 0) {
            SOE_AT(0xC628);
            palette_slot_assign_to_entity_bind(soe_pass(r));
            r->x += 2u;
            soe_nz16(r, r->x);
        } else {
            SOE_AT(0xC633);
            r->y = saved_y;
            soe_nz16(r, r->y);
            soe_carry(r, true);
            return;
        }
    }
}
