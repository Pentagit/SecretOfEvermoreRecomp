/*
 * $8E:91EF ring_menu_equip_item_and_confirm, RTS, 16-bit A, 16-bit X and Y.
 * Ring menu item equip/use handler with SFX confirmation.
 *
 * Equips or activates an inventory item selected from the ring menu. Plays confirmation sound effect `$12` via
 * `$8C:82DC`, records equipped item ID in `$7E:2349`, configures formula slot `$7E:2441 = $001A`, and commits action
 * execution via `$8E:AD67`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(ring_menu_equip_item_and_confirm, 0x8E91EF, RTS)
{
    SOE_AT(0x91EF);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->y = DP16(r, 0x95u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
    r->x = ABSI16(r, DP16(r, 0x95u), r->a);
    SOE_LOAD(0x9209, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x920E, r->x);
    r->y = r->a;
    r->a = LONG16(0x8E0006u + r->x);
    RAM8(AMMO_SELECTED_TYPE_ADDR) = (uint8_t)LONG16(0x8E0006u + r->x);
    ABS16(r, PENDING_TALK_TARGET_PTR_ADDR) = 0xFFFFu;
    RAM16(ROOM_TILESET_GRAPHIC_BANK_ADDR) = 0x001Au;
    r->a = 0x001Au;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EAD67u, r);   /* ring_close */
}
