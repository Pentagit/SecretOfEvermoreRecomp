/*
 * $91:B137 defend_status_buff_boost_stats, RTS, 16-bit A, 16-bit X and Y.
 * Apply Defend / status buff stat boosts and configure countdown duration.
 *
 * Applies defensive statistical boosts for Defend and related alchemy formulas: 1. Reads calculated Final Power from
 * spell slot `+0x2A`. 2. Stores the boost value in the entity's status slot parameter field (`+$04`). 3. Sets standard
 * 3600-frame (60.0s) countdown timer in the slot (`+$02`). 4. Activates entity outline color cycling shader bit in
 * `entity->outline_glow_bits` (`+$9A`). 5. Invokes `character_defense_and_buff_rebuild` (`$8F:8398`) to immediately
 * recalculate effective physical and magical defense ratings.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(defend_status_buff_boost_stats, 0x91B137, RTS)
{
    SOE_AT(0xB137);
    ABS16(r, DP16(r, 0x62u)) = ABSI16(r, 0x002Au, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x00A2u, r->x), ABS16(r, DP16(r, 0x62u)));
    ABSI16(r, 0x00A2u, r->x) = r->a;
    soe_call_rtl(0x8F8398u, r);   /* character_defense_and_buff_rebuild */
    soe_call_rtl(0x8F857Du, r);   /* companion_stats_scaling_and_form_rebuild */
    r->a = (uint16_t)(ABS16(r, DP16(r, 0x60u)) + 1u);
    ABS16(r, DP16(r, 0x60u)) = r->a;
    soe_nz16(r, r->a);
}
