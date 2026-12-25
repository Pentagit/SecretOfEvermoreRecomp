/*
 * $8E:9DAE ring_menu_inventory_item_availability_filter, RTL, 16-bit A, 16-bit X and Y.
 * Build the four armour rings (body, helm, gloves, collar).
 *
 * Fills `RING_ARMOUR_BODY`, `RING_ARMOUR_HELM`, `RING_ARMOUR_GLOVES` for the Boy (collars cleared) and
 * `RING_ARMOUR_COLLAR` for the Dog (the others cleared), each through the armour → ring item table `$C4:5ABE`; the
 * cursor on what is equipped.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(ring_menu_inventory_item_availability_filter, 0x8E9DAE, RTL)
{
    SOE_AT(0x9DAE);
    r->a = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    soe_cmp16(r, r->a, 0x4E89u);
    if (r->a == 0x4E89u) {
        SOE_AT(0x9DB9);
        ABS16(r, RING_ARMOUR_GLOVES_COUNT_ADDR) = 0u;
        ABS16(r, RING_ARMOUR_GLOVES_CURSOR_ADDR) = 0u;
        r->x = 0x0048u;
        r->y = 0u;
        soe_nz16(r, r->y);
        do {
            SOE_AT_LOOP(0x9DC5, r);
            DP16(r, 0x12u) = r->x;
            r->x = (uint16_t)((r->x >> 1) - 1u);
            SOE_LOAD(0x9DCA, r->x);
            r->a = RAM16(ARMOR_QTY_GRASS_VEST_ADDR + r->x);
            r->x = DP16(r, 0x12u);
            SOE_LOAD(0x9DCF, r->x);
            if ((r->a & 0x00FFu) != 0) {
                SOE_AT(0x9DD6);
                ABSI16(r, RING_ARMOUR_GLOVES_ITEMS_ADDR, r->y) = ROM16(0xC45ABEu + r->x);
                ABS16(r, RING_ARMOUR_GLOVES_COUNT_ADDR)++;
                r->y += 2u;
            }
            SOE_AT(0x9DE2);
            r->a = ROM16(0xC43894u + r->x);
            if (r->a == ABS16(r, EQUIPPED_BODY_ARMOR_ADDR)) {
                SOE_AT(0x9DEB);
                r->a = (uint16_t)(ABS16(r, RING_ARMOUR_GLOVES_COUNT_ADDR) - 1u);
                ABS16(r, RING_ARMOUR_GLOVES_CURSOR_ADDR) = r->a;
            }
            SOE_AT(0x9DF2);
            r->x -= 2u;
            soe_cmp16(r, r->x, 0x0030u);
        } while (r->x != 0x0030u);
        SOE_AT(0x9DF9);
        ABS16(r, RING_ARMOUR_HELM_COUNT_ADDR) = 0u;
        ABS16(r, RING_ARMOUR_HELM_CURSOR_ADDR) = 0u;
        r->y = 0u;
        soe_nz16(r, r->y);
        do {
            SOE_AT_LOOP(0x9E02, r);
            DP16(r, 0x12u) = r->x;
            r->x = (uint16_t)((r->x >> 1) - 1u);
            SOE_LOAD(0x9E07, r->x);
            r->a = RAM16(ARMOR_QTY_GRASS_VEST_ADDR + r->x);
            r->x = DP16(r, 0x12u);
            SOE_LOAD(0x9E0C, r->x);
            if ((r->a & 0x00FFu) != 0) {
                SOE_AT(0x9E13);
                ABSI16(r, RING_ARMOUR_HELM_ITEMS_ADDR, r->y) = ROM16(0xC45ABEu + r->x);
                ABS16(r, RING_ARMOUR_HELM_COUNT_ADDR)++;
                r->y += 2u;
            }
            SOE_AT(0x9E1F);
            r->a = ROM16(0xC43894u + r->x);
            if (r->a == ABS16(r, EQUIPPED_BRACERS_ADDR)) {
                SOE_AT(0x9E28);
                r->a = (uint16_t)(ABS16(r, RING_ARMOUR_HELM_COUNT_ADDR) - 1u);
                ABS16(r, RING_ARMOUR_HELM_CURSOR_ADDR) = r->a;
            }
            SOE_AT(0x9E2F);
            r->x -= 2u;
            soe_cmp16(r, r->x, 0x0018u);
        } while (r->x != 0x0018u);
        SOE_AT(0x9E36);
        ABS16(r, RING_ARMOUR_BODY_COUNT_ADDR) = 0u;
        ABS16(r, RING_ARMOUR_BODY_CURSOR_ADDR) = 0u;
        r->y = 0u;
        soe_nz16(r, r->y);
        do {
            SOE_AT_LOOP(0x9E3F, r);
            DP16(r, 0x12u) = r->x;
            r->x = (uint16_t)((r->x >> 1) - 1u);
            SOE_LOAD(0x9E44, r->x);
            r->a = RAM16(ARMOR_QTY_GRASS_VEST_ADDR + r->x);
            r->x = DP16(r, 0x12u);
            SOE_LOAD(0x9E49, r->x);
            if ((r->a & 0x00FFu) != 0) {
                SOE_AT(0x9E50);
                ABSI16(r, RING_ARMOUR_BODY_ITEMS_ADDR, r->y) = ROM16(0xC45ABEu + r->x);
                ABS16(r, RING_ARMOUR_BODY_COUNT_ADDR)++;
                r->y += 2u;
            }
            SOE_AT(0x9E5C);
            r->a = ROM16(0xC43894u + r->x);
            soe_cmp16(r, r->a, ABS16(r, EQUIPPED_ACCESSORY_ADDR));
            if (r->a == ABS16(r, EQUIPPED_ACCESSORY_ADDR)) {
                SOE_AT(0x9E65);
                r->a = (uint16_t)(ABS16(r, RING_ARMOUR_BODY_COUNT_ADDR) - 1u);
                ABS16(r, RING_ARMOUR_BODY_CURSOR_ADDR) = r->a;
            }
            SOE_AT(0x9E6C);
            r->x -= 2u;
            soe_nz16(r, r->x);
        } while (r->x != 0);
        SOE_AT(0x9E70);
        ABS16(r, RING_ARMOUR_COLLAR_COUNT_ADDR) = 0u;
        return;
    }
    SOE_AT(0x9DB6);
    SOE_AT(0x9E74);
    ABS16(r, RING_ARMOUR_COLLAR_COUNT_ADDR) = 0u;
    ABS16(r, RING_ARMOUR_COLLAR_CURSOR_ADDR) = 0u;
    r->x = 0x0050u;
    r->y = 0u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0x9E80, r);
        DP16(r, 0x12u) = r->x;
        r->x = (uint16_t)((r->x >> 1) - 1u);
        SOE_LOAD(0x9E85, r->x);
        r->a = RAM16(ARMOR_QTY_GRASS_VEST_ADDR + r->x);
        r->x = DP16(r, 0x12u);
        SOE_LOAD(0x9E8A, r->x);
        if ((r->a & 0x00FFu) != 0) {
            SOE_AT(0x9E91);
            ABSI16(r, RING_ARMOUR_COLLAR_ITEMS_ADDR, r->y) = ROM16(0xC45ABEu + r->x);
            ABS16(r, RING_ARMOUR_COLLAR_COUNT_ADDR)++;
            r->y += 2u;
        }
        SOE_AT(0x9E9D);
        r->a = ROM16(0xC43894u + r->x);
        if (r->a == ABS16(r, EQUIPPED_HELMET_ADDR)) {
            SOE_AT(0x9EA6);
            r->a = (uint16_t)(ABS16(r, RING_ARMOUR_COLLAR_COUNT_ADDR) - 1u);
            ABS16(r, RING_ARMOUR_COLLAR_CURSOR_ADDR) = r->a;
        }
        SOE_AT(0x9EAD);
        r->x -= 2u;
        soe_cmp16(r, r->x, 0x0048u);
    } while (r->x != 0x0048u);
    SOE_AT(0x9EB4);
    ABS16(r, RING_ARMOUR_BODY_COUNT_ADDR) = 0u;
    ABS16(r, RING_ARMOUR_HELM_COUNT_ADDR) = 0u;
    ABS16(r, RING_ARMOUR_GLOVES_COUNT_ADDR) = 0u;
}
