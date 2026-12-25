/*
 * $8F:C1F0 entity_damage_reaction_or_death_cleanup, RTL, 16-bit A, 16-bit X and Y.
 * Entity hit-reaction recovery or death state finalizer.
 *
 * Finalizes entity damage reaction states. If entity HP `+$2A,Y` has reached zero, clears active combat reaction flags
 * on `+$12,Y` (`AND #$FB87`) and resets damage accumulator `+$76,Y`. If the entity is alive, clears knockback stun bit
 * `$0400` on `+$12,Y` and triggers recovery motion via `$8C:CE4D`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(entity_damage_reaction_or_death_cleanup, 0x8CCE4D, 0x90D858, 0x908124)

SOE_BIND(entity_damage_reaction_or_death_cleanup, 0x8FC1F0, RTL)
{
    SOE_AT(0xC1F0);
    r->y = DP16(r, 0x4Cu);
    if (ABSI16(r, 0x002Au, r->y) != 0) {
        SOE_AT(0xC205);
        r->a = ABSI16(r, 0x0012u, r->y);
        if ((r->a & 0x0400u) == 0) {
            SOE_AT(0xC220);
            ABS16(r, ENTITY_TICK_FLAGS_12_ADDR) = r->a;
            ABSI16(r, 0x0012u, r->y) = r->a & 0xFB87u;
            r->a = ABSI16(r, 0x0016u, r->y);
            if ((r->a & 1u) != 0) {
                SOE_AT(0xC231);
                r->a = ABSI16(r, 0x0076u, r->y);
                soe_nz16(r, r->a);
                if (r->a == 0) {
                    SOE_AT(0xC236);
                    return;
                }
            }
            SOE_AT(0xC237);
            soe_carry(r, true);
            r->a = soe_sbc16(r, ABSI16(r, 0x002Au, r->y), ABSI16(r, 0x0076u, r->y));
            if (r->p & SOE_N) {
                SOE_AT(0xC240);
                r->a = r->d;
            }
            SOE_AT(0xC241);
            ABSI16(r, 0x002Au, r->y) = r->a;
            r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
            if ((r->a & 0x0010u) != 0) {
                SOE_AT(0xC24C);
                r->a = ABSI16(r, 0x0076u, r->y);
                r->x = 0x017Fu;
                soe_nz16(r, r->x);
                soe_call_rtl(0x90D858u, r);   /* combat_damage_popup_number_enqueue */
            }
            SOE_AT(0xC256);
            r->x = DP16(r, 0x4Cu);
            SOE_LOAD(0xC256, r->x);
            soe_cmp16(r, r->x, 0x4E89u);
            if (r->x >= 0x4E89u) {
                SOE_AT(0xC25D);
                ABSI16(r, 0x00AAu, r->x) = ABSI16(r, 0x0076u, r->x);
                r->a = ABSI16(r, 0x008Eu, r->x);
                soe_nz16(r, r->a);
                if (r->a != 0) {
                    SOE_AT(0xC268);
                    soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
                    r->x = DP16(r, 0x4Cu);
                    SOE_LOAD(0xC26C, r->x);
                }
            }
            SOE_AT(0xC26E);
            ABSI16(r, 0x0076u, r->x) = 0u;
            r->y = r->x;
            if (ABSI16(r, 0x002Au, r->x) != 0) {
                SOE_AT(0xC277);
                r->a = ABSI16(r, 0x0016u, r->y);
                if ((r->a & 1u) != 0) {
                    SOE_AT(0xC27F);
                    r->a = ABSI16(r, 0x0010u, r->y);
                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                    soe_bit_imm(r, r->a, 0x0040u);
                    if ((r->a & 0x0040u) != 0) {
                        SOE_AT(0xC28F);
                        return;
                    }
                }
                SOE_AT(0xC287);
                r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 0x0020u);
                if ((r->a & 0x0020u) == 0) {
                    SOE_AT(0xC28F);
                    return;
                }
            }
            SOE_AT(0xC290);
            r->x = ABSI16(r, 0x0036u, r->y);
            SOE_LOAD(0xC290, r->x);
            if (r->x != 0) {
                SOE_AT(0xC295);
                ABSI16(r, 0x0022u, r->y) = ABSI16(r, 0x0022u, r->x) ^ 8u;
            }
            SOE_AT(0xC29E);
            ABSI16(r, 0x0010u, r->y) = (ABSI16(r, 0x0010u, r->y) & 0xDFFEu) | 0x0040u;
            ABSI16(r, 0x0012u, r->y) &= 0xFCFFu;
            soe_cmp16(r, r->y, 0x4E89u);
            if (r->y >= 0x4E89u) {
                SOE_AT(0xC2B8);
                ABSI16(r, 0x0014u, r->y) |= 0x0400u;
            }
            SOE_AT(0xC2C1);
            r->x = ABSI16(r, 0x0060u, r->y);
            SOE_LOAD(0xC2C1, r->x);
            r->x = LONG16(0x8E0040u + r->x);
            ABSI16(r, 0x0078u, r->y) = r->d;
            r->a = r->d;
            soe_nz16(r, r->a);
            anim_start_record_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xC20D);
        ABSI16(r, 0x0012u, r->y) = r->a & 0xFBFFu;
        r->a = ABSI16(r, 0x0068u, r->y) & 0x0100u;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xC21F);
            return;
        }
        SOE_AT(0xC21B);
        soe_call_rtl(0x8CCE4Du, r);   /* script_start_entity_event_script */
        SOE_AT(0xC21F);
        return;
    }
    SOE_AT(0xC1F7);
    ABSI16(r, 0x0012u, r->y) &= 0xFB87u;
    ABSI16(r, 0x0076u, r->y) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
