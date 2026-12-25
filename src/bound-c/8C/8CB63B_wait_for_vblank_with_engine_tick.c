/*
 * $8C:B63B wait_for_vblank_with_engine_tick, RTL, 16-bit A, 16-bit X and Y.
 * Synchronous VBlank wait loop with background engine tick.
 *
 * Blocks execution until the next VBlank NMI (`$80:858C`) while keeping background audio streaming and input timers
 * running via `$8E:E5FC` and `$8C:8619`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void audio_master_volume_fade_tick_bind(soe_regs r);   /* $8E:E5FC */
void audio_music_fade_step_bind(soe_regs r);   /* $8C:8619 */

SOE_ENTRY_DB(wait_for_vblank_with_engine_tick, 0x80858C)

SOE_BIND(wait_for_vblank_with_engine_tick, 0x8CB63B, RTL)
{
    SOE_AT(0xB63B);
    audio_master_volume_fade_tick_bind(soe_pass(r));
    audio_music_fade_step_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
}
