/*
 * $90:DC35 — projectile_entity_slot_allocate_and_init (RTS)
 */

#include "soe.h"
#include "soe_ram.h"

void scale_damage_by_stamina_bind(soe_regs r);   /* $8F:C02B */
void anim_record_init_with_variant_lookup_bind(soe_regs r);   /* $90:819A */
void sprite_palette_allocator_bind(soe_regs r);   /* $90:CD80 */

SOE_ENTRY_DB(projectile_entity_slot_allocate_and_init, 0x8FC02B, 0x90819A)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(projectile_entity_slot_allocate_and_init, 0x90DC35, RTS)
{
    SOE_AT(0xDC35);
    r->y = ABS16(r, PROJECTILE_SLOT_CURSOR_ADDR);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x002Cu);
    soe_cmp16(r, r->a, 0x64E7u);
    if (r->a >= 0x64E7u) {
        SOE_AT(0xDC42);
        r->a = 0x6387u;
    }
    SOE_AT(0xDC45);
    ABS16(r, PROJECTILE_SLOT_CURSOR_ADDR) = r->a;
    r->a = DP16(r, 0x4Cu);
    ABSI16(r, 0x0010u, r->y) = r->a;
    r->x = r->a;
    SOE_LOAD(0xDC4D, r->x);
    ABSI16(r, 0x001Au, r->y) = ABSI16(r, 0x0022u, r->x);
    ABSI16(r, 0x000Cu, r->y) = ABSI16(r, 0x000Cu, r->x);
    ABSI16(r, 0x0014u, r->y) = DP16(r, 0x46u);
    ABSI16(r, 0x0016u, r->y) = DP16(r, 0x48u);
    ABSI16(r, 0x0018u, r->y) = DP16(r, 0x4Au);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDC69, r->x);
    r->a = LONG16(0x900016u + r->x);
    if (r->a == 0) {
        SOE_AT(0xDC71);
        r->x = DP16(r, 0x4Cu);
        soe_nz16(r, r->x);
        scale_damage_by_stamina_bind(soe_pass(r));
    }
    SOE_AT(0xDC77);
    ABSI16(r, 0x0028u, r->y) = r->a;
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xDC7A, r->x);
    ABSI16(r, 0x002Au, r->y) = LONG16(0x900014u + r->x);
    r->a = LONG16(0x900000u + r->x);
    if (r->a != 0) {
        SOE_AT(0xDC89);
        r->x = r->a;
        r->a = ABSI16(r, 0x001Au, r->y);
        soe_nz16(r, r->a);
        anim_record_init_with_variant_lookup_bind(soe_pass(r));
        r->x = DP16(r, 0x06u);
        SOE_LOAD(0xDC91, r->x);
    }
    SOE_AT(0xDC93);
    r->a = LONG16(0x900002u + r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xDCA3);
        return;
    }
    SOE_AT(0xDC99);
    sprite_palette_allocator_bind(soe_pass(r));
    ABSI16(r, 0x000Cu, r->y) = r->x;
    r->a = r->x;
    r->x = DP16(r, 0x06u);
    soe_nz16(r, r->x);
    SOE_AT(0xDCA3);
}
