/*
 * $91:9B58 alchemy_particle_slot_clear_anchor_link_entry, RTS, 16-bit A, 16-bit X and Y.
 * Decouple anchor entity link and reset particle animation state.
 *
 * Entry point calling `func_9198E2` (`$91:98E2`) to decouple anchor entity link and reset particle animation state.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void alchemy_effect_slot_deactivate_bind(soe_regs r);   /* $91:9B5C */

SOE_ENTRY_DB(alchemy_particle_slot_clear_anchor_link_entry, 0x9198E2, 0x919B5C)

SOE_BIND(alchemy_particle_slot_clear_anchor_link_entry, 0x919B58, RTS)
{
    SOE_AT(0x9B58);
    soe_call_rtl(0x9198E2u, r);   /* alchemy_particle_slot_clear_anchor_link */
    alchemy_effect_slot_deactivate_bind(soe_pass(r));
}
