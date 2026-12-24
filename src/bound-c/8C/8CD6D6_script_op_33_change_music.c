/*
 * $8C:D6D6 script_op_33_change_music, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x33 changes music.
 *
 * The operand byte is used directly as the byte offset into the signed word table at `$8C:8442`; the handler does not
 * scale it. Negative entries leave the song unchanged after the preceding APU setup commands.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define NMITIMEN    0x4200u

SOE_OWN_DB(script_op_33_change_music)

SOE_BIND(script_op_33_change_music, 0x8CD6D6, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xD6D6);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->db = 0x80u;
    saved_a = r->a & 0x00FFu;
    SOE_PUSH(0xD6E1, saved_a);
    r->a = 0x001Au;
    r->y = 0u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    soe_io_write8(NMITIMEN, 0u);
    r->a = 0x002Au;
    r->y = 0x00A0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = 0x002Cu;
    r->y = 0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = ROM16(0x8C8442u + saved_a);
    r->x = saved_a;
    soe_nz16(r, r->a);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xD70E);
        soe_call_rtl(0x8C828Fu, r);   /* play_music_track */
    }
    SOE_AT(0xD712);
    soe_set_a8(r, RAM8(NMITIMEN_MIRROR_ADDR));
    soe_io_write8(NMITIMEN, SOE_A8(r));
    r->db = 0x7Eu;
    soe_nz8(r, 0x7Eu);
    soe_carry(r, true);
}
