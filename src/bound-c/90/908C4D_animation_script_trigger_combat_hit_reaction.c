/*
 * $90:8C4D animation_script_trigger_combat_hit_reaction, RTS, 8-bit A, 16-bit X and Y.
 * Evaluate controller inputs and trigger combat hit stun / knockback.
 *
 * Checks input button mask `$0100` against `$D03F`. Reads direction `<$80>`, masks to 2 bits, adds 3, and invokes entity
 * hit stun / combat knockback reaction via `func_8FC143` (`$8F:C143`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_add_pending_damage_or_status_proc_bind(soe_regs r);   /* $8F:C143 */

SOE_ENTRY_DB(animation_script_trigger_combat_hit_reaction, 0x8FC143)

SOE_BIND(animation_script_trigger_combat_hit_reaction, 0x908C4D, RTS)
{
    SOE_AT(0x8C4D);
    soe_set_a8(r, ABS8(r, PPU_FRAME_COUNTER_LOW_ADDR) & 0x3Fu);
    soe_nz8(r, SOE_A8(r));
    if (SOE_A8(r) != 0) {
        SOE_AT(0x8C64);
        return;
    }
    SOE_AT(0x8C54);
    r->p &= (uint8_t)~SOE_M;
    random_number_generator_bind(soe_pass(r));
    r->a = soe_adc16(r, r->a & 3u, 3u);
    entity_add_pending_damage_or_status_proc_bind(soe_pass(r));
    SOE_AT(0x8C64);
}
