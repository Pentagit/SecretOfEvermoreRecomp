/*
 * $91:BB27 entity_clear_all_particle_effect_slots, RTL, 16-bit A, 16-bit X and Y.
 * Release and clear all attached particle/status slots on entity.
 *
 * Releases attached particle and status effect slots from an entity during despawn or state transitions. Frees palette
 * resources via `func_90CDDC`, then iterates through four attachment pointers (`+$46,Y`, `+$4C,Y`, `+$52,Y`, `+$58,Y`).
 * Calls deallocator `func_91BB72` for any active slots and resets their pointers to `$FFFF`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_apply_palette_slot_bind(soe_regs r);   /* $90:CDDC */

SOE_ENTRY_DB(entity_clear_all_particle_effect_slots, 0x90CDDC)

SOE_BIND(entity_clear_all_particle_effect_slots, 0x91BB27, RTL)
{
    uint16_t saved_y;

    SOE_AT(0xBB27);
    saved_y = r->y;
    entity_apply_palette_slot_bind(soe_pass(r));
    r->a = ABSI16(r, 0x0046u, saved_y);
    r->y = saved_y;
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBB35);
        soe_call_rts(0x91BB72u, r);   /* indirect_action_vector_dispatch_and_free */
        ABSI16(r, 0x0046u, r->y) = 0xFFFFu;
    }
    SOE_AT(0xBB3E);
    r->a = ABSI16(r, 0x004Cu, r->y);
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBB46);
        soe_call_rts(0x91BB72u, r);   /* indirect_action_vector_dispatch_and_free */
        ABSI16(r, 0x004Cu, r->y) = 0xFFFFu;
    }
    SOE_AT(0xBB4F);
    r->a = ABSI16(r, 0x0052u, r->y);
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xBB57);
        soe_call_rts(0x91BB72u, r);   /* indirect_action_vector_dispatch_and_free */
        ABSI16(r, 0x0052u, r->y) = 0xFFFFu;
    }
    SOE_AT(0xBB60);
    r->a = ABSI16(r, 0x0058u, r->y);
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a == 0xFFFFu) {
        SOE_AT(0xBB71);
        return;
    }
    SOE_AT(0xBB68);
    soe_call_rts(0x91BB72u, r);   /* indirect_action_vector_dispatch_and_free */
    ABSI16(r, 0x0058u, r->y) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    SOE_AT(0xBB71);
}
