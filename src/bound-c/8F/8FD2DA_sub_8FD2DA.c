/*
 * $8F:D2DA sub_8FD2DA, RTL, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:D2DA.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */

SOE_ENTRY_DB(sub_8FD2DA, 0x908124, 0x90811B, 0x90828E)

SOE_BIND(sub_8FD2DA, 0x8FD2DA, RTL)
{
    SOE_AT(0xD2DA);
    r->a = ABSI16(r, 0x0014u, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    if ((r->a & 0x1000u) != 0) {
        SOE_AT(0xD342);
        ABSI8(r, 0x0005u, r->y)++;
        r->x = r->y;
        soe_nz8(r, ABSI8(r, 0x0005u, r->y));
        return;
    }
    SOE_AT(0xD2E2);
    soe_bit_imm(r, r->a, 0x2000u);
    if ((r->a & 0x2000u) != 0) {
        SOE_AT(0xD328);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD2E7);
    r->a = ABSI16(r, 0x0078u, r->y);
    soe_cmp16(r, r->a, 0x0016u);
    if (r->a == 0x0016u) {
        SOE_AT(0xD2EF);
        ABSI16(r, 0x007Eu, r->y)--;
        r->x = r->y;
        soe_nz16(r, ABSI16(r, 0x007Eu, r->y));
        if ((int16_t)ABSI16(r, 0x007Eu, r->y) >= 0) {
            SOE_AT(0xD2F5);
            return;
        }
    }
    SOE_AT(0xD2F6);
    r->x = ABSI16(r, 0x0060u, r->y);
    soe_nz16(r, r->x);
    random_number_generator_bind(soe_pass(r));
    ABSI16(r, 0x0022u, r->y) = r->a & 0x000Eu;
    r->a = ABS16(r, RNG_SEED_0_ADDR);
    if ((r->a & 0x0070u) == 0) {
        SOE_AT(0xD331);
        ABSI16(r, 0x0078u, r->y) = 7u;
        r->a = LONG16(0x8E003Au + r->x);
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xD328);
            entity_start_default_action_anim_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD33D);
        r->x = r->a;
        soe_nz16(r, r->x);
        entity_set_flag_0040_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD30B);
    r->a = soe_adc16(r, ABS16(r, RNG_SEED_0_ADDR + 1u) & 0x001Fu, 0x001Eu);
    ABSI16(r, 0x007Eu, r->y) = r->a;
    ABSI16(r, 0x0078u, r->y) = 0x0016u;
    r->a = ABS16(r, RNG_SEED_0_ADDR);
    soe_nz16(r, r->a);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xD328);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD322);
    r->a = LONG16(0x8E0034u + r->x);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xD32C);
        r->x = r->a;
        soe_nz16(r, r->x);
        anim_start_record_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD328);
    entity_start_default_action_anim_bind(soe_pass(r));
}
