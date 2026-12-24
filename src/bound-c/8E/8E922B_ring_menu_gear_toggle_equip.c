/*
 * $8E:922B ring_menu_gear_toggle_equip, RTS, 16-bit A, 16-bit X and Y.
 * The armour ring's choice: put a piece on or take it off.
 *
 * The ring's item gives X = 2·armour; its record (`$C4:3894,x`) goes into the worn word of its kind by X: below `$1A`
 * body (`$0AC0`), below `$32` helmet (`$0AC2`), below `$4A` arm guard (`$0AC4`), from `$4A` collar (`$0ABE`). The piece
 * already worn is taken off. It then recalculates both characters' stats, still inside the open ring, the Boy's via
 * `$8F:8398` and the Dog's via `$8F:857D`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/combat/defense-buffs.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(ring_menu_gear_toggle_equip, 0x8E922B, RTS)
{
    SOE_AT(0x922B);
    r->a = 0x0012u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->y = DP16(r, 0x95u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0002u, r->y) << 1), 4u);
    r->x = ABSI16(r, DP16(r, 0x95u), r->a);
    SOE_LOAD(0x9245, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x924A, r->x);
    r->x = LONG16(0x8E0006u + r->x);
    SOE_LOAD(0x924F, r->x);
    r->y = r->a;
    r->a = ROM16(0xC43894u + r->x);
    if ((int16_t)(r->x - 0x004Au) < 0) {
        SOE_AT(0x9264);
        if ((int16_t)(r->x - 0x0032u) < 0) {
            SOE_AT(0x9274);
            if ((int16_t)(r->x - 0x001Au) < 0) {
                SOE_AT(0x9284);
                soe_cmp16(r, r->a, ABS16(r, EQUIPPED_ACCESSORY_ADDR));
                if (r->a == ABS16(r, EQUIPPED_ACCESSORY_ADDR)) {
                    SOE_AT(0x9289);
                    r->a = r->d;
                    soe_nz16(r, r->a);
                }
                SOE_AT(0x928A);
                ABS16(r, EQUIPPED_ACCESSORY_ADDR) = r->a;
                SOE_AT(0x928D);
                soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
                soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
                soe_carry(r, false);
                return;
            }
            SOE_AT(0x9279);
            soe_cmp16(r, r->a, ABS16(r, EQUIPPED_BRACERS_ADDR));
            if (r->a == ABS16(r, EQUIPPED_BRACERS_ADDR)) {
                SOE_AT(0x927E);
                r->a = r->d;
                soe_nz16(r, r->a);
            }
            SOE_AT(0x927F);
            ABS16(r, EQUIPPED_BRACERS_ADDR) = r->a;
            SOE_AT(0x928D);
            soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
            soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x9269);
        soe_cmp16(r, r->a, ABS16(r, EQUIPPED_BODY_ARMOR_ADDR));
        if (r->a == ABS16(r, EQUIPPED_BODY_ARMOR_ADDR)) {
            SOE_AT(0x926E);
            r->a = r->d;
            soe_nz16(r, r->a);
        }
        SOE_AT(0x926F);
        ABS16(r, EQUIPPED_BODY_ARMOR_ADDR) = r->a;
        SOE_AT(0x928D);
        soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x9259);
    soe_cmp16(r, r->a, ABS16(r, EQUIPPED_HELMET_ADDR));
    if (r->a == ABS16(r, EQUIPPED_HELMET_ADDR)) {
        SOE_AT(0x925E);
        r->a = r->d;
        soe_nz16(r, r->a);
    }
    SOE_AT(0x925F);
    ABS16(r, EQUIPPED_HELMET_ADDR) = r->a;
    SOE_AT(0x928D);
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
    soe_carry(r, false);
}
