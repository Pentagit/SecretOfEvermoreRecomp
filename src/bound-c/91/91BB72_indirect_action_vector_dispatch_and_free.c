/*
 * $91:BB72 indirect_action_vector_dispatch_and_free, RTS, 16-bit A, 16-bit X and Y.
 * Dispatch indirect action routine vector and free slot.
 *
 * Action/particle hook execution and deallocation. Strips high bit (`AND #$7FFF`), sets direct-page slot offsets `<$60`
 * (`Y + $48`) and `<$62` (`Y + $4A`), sets re-entrancy lock `$15D2 = $FFFF`, executes routine at `($AE33,X)`, clears
 * lock `$15D2 = 0`, and frees particle slot via `func_91BB01`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(indirect_action_vector_dispatch_and_free, 0x91BB01)

SOE_BIND(indirect_action_vector_dispatch_and_free, 0x91BB72, RTS)
{
    uint16_t saved_y;
    uint16_t saved_x;

    SOE_AT(0xBB72);
    r->x = r->a & 0x7FFFu;
    SOE_LOAD(0xBB75, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, 0x0048u);
    DP16(r, 0x60u) = r->a;
    DP16(r, 0x62u) = (uint16_t)(r->a + 2u);
    saved_y = r->y;
    saved_x = r->x;
    SOE_PUSH(0xBB82, saved_x);
    ABS16(r, AUDIO_MUTING_FLAG_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    soe_nz16(r, r->a);
    soe_call_rts(0x910000u | LONG16(0x910000u | (0xAE33u + r->x)), r);
    ABS16(r, AUDIO_MUTING_FLAG_ADDR) = 0u;
    r->x = saved_x;
    soe_nz16(r, r->x);
    soe_call_rts(0x91BB01u, r);   /* player_or_dog_palette_and_sprite_sync */
    r->y = saved_y;
    soe_nz16(r, r->y);
}
