/*
 * $8C:E66F script_op_99_mode7_scene, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x99: run a Mode 7 scene.
 *
 * Handler of script opcode 0x99. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/99.md`, served at `soe://rom/assets/scripts/opcodes/99.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_OWN_DB(script_op_99_mode7_scene, 0x8CEA43)

SOE_BIND(script_op_99_mode7_scene, 0x8CE66F, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE66F);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS16(r, MODE7_FLIGHT_STATE_ADDR) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS8(r, MODE7_DEPARTURE_MAP_X_ADDR) = SOE_A8(r);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS8(r, MODE7_DEPARTURE_MAP_Y_ADDR) = SOE_A8(r);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS8(r, MODE7_ARRIVAL_MAP_X_ADDR) = SOE_A8(r);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABS8(r, MODE7_ARRIVAL_MAP_Y_ADDR) = SOE_A8(r);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    ABS16(r, MODE7_INITIAL_HEADING_ANGLE_ADDR) = r->a;
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x80BC00u, r);   /* mode7_flight_scene_hardware_init */
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    soe_call_rtl(0x8F87FEu, r);   /* field_hud_meters_refresh_and_reactivate */
    soe_call_rtl(0x808E9Au, r);   /* map_decompression_terrain_collision_words_dma */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
