/*
 * $8F:973E weapon_mastery_skill_level_experience_tick, RTL, 16-bit A, 16-bit X and Y.
 * Awards weapon mastery proficiency points on hit procs, checking milestone thresholds for weapon level up.
 *
 * Low confidence — Awards weapon mastery proficiency points on hit procs, checking milestone thresholds for weapon level
 * up.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_BIND(weapon_mastery_skill_level_experience_tick, 0x8F973E, RTL)
{
    uint16_t saved_a;
    bool kept;

    SOE_AT(0x973E);
    r->x = ABS16(r, EQUIPPED_WEAPON_ADDR);
    soe_cmp16(r, r->x, 0x001Au);
    if (r->x == 0x001Au) {
        SOE_AT(0x9763);
        return;
    }
    SOE_AT(0x9746);
    r->a = ABSI16(r, WEAPON_SKILL_FIST_ADDR, r->x);
    soe_cmp16(r, r->a, 0x0300u);
    if ((int16_t)(r->a - 0x0300u) >= 0) {
        SOE_AT(0x9763);
        return;
    }
    SOE_AT(0x974E);
    DP16(r, 0x12u) = r->a;
    soe_cmp16(r, r->a, 0x0200u);
    if (r->a < 0x0200u) {
        SOE_AT(0x9755);
        r->a += 2u;
    }
    SOE_AT(0x9757);
    r->a += 2u;
    ABSI16(r, WEAPON_SKILL_FIST_ADDR, r->x) = r->a;
    r->a = (r->a ^ DP16(r, 0x12u)) & 0xFF00u;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x9764);
        r->a = ABSI16(r, WEAPON_SKILL_FIST_ADDR, r->x) & 0xFF00u;
        saved_a = r->a;
        SOE_PUSH(0x976A, saved_a);
        ABS16(r, BOY_STATS_ADDR + 0x2Cu) = (uint16_t)(r->a << 2);
        r->x = ROM16(0xC43874u + r->x);
        DP16(r, 0x26u) = ROM16(0xC40002u + r->x);
        DP16(r, 0x28u) = 0x00C4u;
        kept = ((r->a << 1) & 0x8000u) != 0;
        r->a = 0x00C4u;
        soe_nz16(r, r->a);
        soe_carry(r, kept);
        soe_call_rtl(0x80B37Au, r);   /* alloc_circular_hud_text_buffer_slot */
        r->a = DP16(r, 0x22u);
        DP16(r, 0x12u) = r->a;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        DP16(r, 0x22u) = r->a;
        DP16(r, 0x26u) = 0x97B1u;
        DP16(r, 0x28u) = 0x008Fu;
        r->a = 0x008Fu;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(saved_a << 8 | saved_a >> 8), 0x0030u);
        LONG16(SOE_DPPTR(r, 0x22u) + r->y) = r->a;
        r->a = DP16(r, 0x12u);
        SOE_AT(0x97AA);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        return;
    }
    SOE_AT(0x9763);
}
