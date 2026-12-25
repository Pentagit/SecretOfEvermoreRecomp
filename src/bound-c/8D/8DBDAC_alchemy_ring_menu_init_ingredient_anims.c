/*
 * $8D:BDAC alchemy_ring_menu_init_ingredient_anims, RTL, 16-bit A, 16-bit X and Y.
 * Initialize alchemy formula ring menu ingredient sprite animations.
 *
 * Initializes animation VM records for the 9 ingredient slots on the alchemy ring menu. Iterates slots `$0AD2..$0ADA` in
 * data bank `$7E`. For each assigned ingredient, configures animation record `$7E:06A3 + Y*16`, binds sprite graphic
 * index from `$C4:5E25,X`, and seeds animation state via `anim_vm_tick` (`$90:80CE`) using definition table
 * `$C4:5D99,X`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(alchemy_ring_menu_init_ingredient_anims)

SOE_BIND(alchemy_ring_menu_init_ingredient_anims, 0x8DBDAC, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_y;

    SOE_AT(0xBDAC);
    caller_db = r->db;
    r->db = 0x7Eu;
    saved_a = 0x06A3u;
    r->a = 0x06A3u;
    r->y = 8u;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xBDB9, r);
        r->a = RAM16(RING_EQUIPPED_ALCH_0_ADDR + r->y) & 0x00FFu;
        if ((r->a & 0x0080u) == 0) {
            SOE_AT(0xBDC4);
            saved_y = r->y;
            SOE_PUSH(0xBDC4, saved_y);
            soe_carry(r, false);
            r->x = r->a;
            r->a = soe_adc16(r, saved_a, 0x0010u);
            r->y = saved_a;
            saved_a = r->a;
            SOE_PUSH(0xBDCD, saved_a);
            RAM16(0x000Cu + r->y) = ROM16(0xC45E25u + r->x);
            r->a = ROM16(0xC45D99u + r->x);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_call_rtl(0x9080CEu, r);   /* anim_vm_tick */
            r->y = saved_y;
        }
        SOE_AT(0xBDE0);
        r->y--;
        soe_nz16(r, r->y);
    } while ((int16_t)r->y >= 0);
    SOE_AT(0xBDE3);
    r->db = caller_db;
    r->a = saved_a;
    soe_nz8(r, caller_db);
}
