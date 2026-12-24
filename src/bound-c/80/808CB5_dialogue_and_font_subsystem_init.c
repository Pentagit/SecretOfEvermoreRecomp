/*
 * $80:8CB5 dialogue_and_font_subsystem_init, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue and font subsystem bootstrapper.
 *
 * Initializes the game font, dialogue window tilemaps, and text rendering subsystem during system startup. Resets PPU
 * registers via `$80:85D8`, initializes font metrics from Bank `$C4` via `font_metrics_table_setup` (`$8C:9DAF`),
 * uploads window border patterns via `$8C:AB10`, and sets up the proportional font blitter via `$8C:B743`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void font_metrics_table_setup_bind(soe_regs r);   /* $8C:9DAF */

SOE_ENTRY_DB(dialogue_and_font_subsystem_init, 0x8C9DAF, 0x8CAB10, 0x8CB743)

SOE_BIND(dialogue_and_font_subsystem_init, 0x808CB5, RTL)
{
    SOE_AT(0x8CB5);
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    r->x = 0u;
    soe_nz16(r, r->x);
    font_metrics_table_setup_bind(soe_pass(r));
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
}
