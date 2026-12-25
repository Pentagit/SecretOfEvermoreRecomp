/*
 * $8F:8310 boy_level_up_milestone_and_stats_advance, RTL, 16-bit A, 16-bit X and Y.
 * Boy character level-up milestone and attribute recalculation.
 *
 * Processes level-up milestones for the Boy protagonist upon gaining sufficient experience. Advances level in $0A50
 * (capped at 99), plays level-up fanfare, floats banner text, recalculates base attack and defense ratings, and refills
 * HP meters.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_WRAM_DB(boy_level_up_milestone_and_stats_advance)

SOE_BIND(boy_level_up_milestone_and_stats_advance, 0x8F8310, RTL)
{
    SOE_AT(0x8310);
    r->a = ABS16(r, BOY_STATS_ADDR + 0x2Au);
    soe_cmp16(r, r->a, 0x0063u);
    if ((int16_t)(r->a - 0x0063u) < 0) {
        SOE_AT(0x831B);
        r->a++;
        ABS16(r, BOY_STATS_ADDR + 0x2Au) = r->a;
        DP16(r, 0x02u) = r->a;
        DP16(r, 0x04u) = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x2Au) = ABS16(r, BOY_STATS_ADDR + 0x0Fu);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(ABS16(r, BOY_STATS_ADDR + 0x2Au) << 1), ABS16(r, BOY_STATS_ADDR + 0x2Au));
        r->x = r->a;
        SOE_LOAD(0x8335, r->x);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x95u) = ROM16(0x8C8BD1u + r->x);
        ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x94u) = ROM16(0x8C8BD0u + r->x);
        DP16(r, 0x27u) = 0x7E22u;
        DP16(r, 0x26u) = 0x2210u;
        r->a = 0x2210u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B37Au, r);   /* alloc_circular_hud_text_buffer_slot */
        r->a = DP16(r, 0x22u);
        DP16(r, 0x12u) = r->a;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        DP16(r, 0x22u) = r->a;
        DP16(r, 0x26u) = 0x8388u;
        DP16(r, 0x28u) = 0x008Fu;
        r->a = 0x008Fu;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        DP16(r, 0x22u) = r->a;
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        r->a = DP16(r, 0x12u);
        DP16(r, 0x22u) = r->a;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        r->x = 0x4E89u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
        SOE_AT(0x8387);
        return;
    }
    SOE_AT(0x8318);
    SOE_AT(0x8387);
}
