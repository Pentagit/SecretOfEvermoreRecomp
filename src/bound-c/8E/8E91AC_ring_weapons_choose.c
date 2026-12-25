/*
 * $8E:91AC ring_weapons_choose, RTS, 16-bit A, 16-bit X and Y.
 * The weapons ring's choice: Bazooka ammunition or WEAPON_REQUEST.
 *
 * Confirms an alchemy formula selection from the ring menu. Plays menu confirmation sound effect `$12` via `$8C:82DC`,
 * validates the formula category from table `$8E:0006`, stores the confirmed formula ID into active formula slot
 * `$7E:2441`, and commits execution via `$8E:AD67`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(ring_weapons_choose, 0x8E91AC, RTS)
{
    SOE_AT(0x91AC);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->y = DP16(r, 0x95u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
    r->x = ABSI16(r, DP16(r, 0x95u), r->a);
    SOE_LOAD(0x91C6, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x91CB, r->x);
    r->y = r->a;
    r->a = LONG16(0x8E0006u + r->x);
    soe_cmp16(r, r->a, 0x001Au);
    if (r->a != 0x001Au) {
        SOE_AT(0x91E8);
        RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) = r->a;
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x91D5);
    soe_call_rtl(0x8E9A2Fu, r);   /* ring_bazooka_ammo_build */
    r->y = DP16(r, 0x97u);
    DP16(r, 0x97u) = 0x99C6u;
    r->a = 8u;
    r->x = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
