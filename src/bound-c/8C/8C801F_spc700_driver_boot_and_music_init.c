/*
 * $8C:801F spc700_driver_boot_and_music_init, RTL, 16-bit A, 16-bit X and Y.
 * SPC700 audio driver bootloader and music initialization.
 *
 * Boots the SPC700 sound coprocessor and initializes music playback during startup or room transitions. Disables
 * interrupts and clears HDMA channels, streams the main sound driver binary `$81:80DC` to the APU via `$8C:810E`,
 * executes the IPL handshake via `$8C:805B`, and issues music playback command `$02` via `apu_command_handshake`
 * (`$8C:81FD`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define HDMAEN      0x420Cu
#define NMITIMEN    0x4200u

void apu_wait_ready_timeout_bind(soe_regs r);   /* $8C:81D4 */

SOE_ENTRY_DB(spc700_driver_boot_and_music_init, 0x8C810E, 0x8C81FD, 0x8C805B, 0x8C81D4)

SOE_BIND(spc700_driver_boot_and_music_init, 0x8C801F, RTL)
{
    uint8_t saved_p;

    SOE_AT(0x801F);
    saved_p = r->p;
    SOE_PUSH(0x801F, saved_p);
    r->p |= SOE_I;
    soe_db_write8(r, NMITIMEN, 0u);
    soe_db_write8(r, HDMAEN, 0u);
    r->a = 0x0081u;
    r->x = 0x80DCu;
    soe_nz16(r, r->a);
    soe_call_rts(0x8C810Eu, r);   /* spc700_stream_data_block_and_handshake */
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = ROM16(0x819905u) & 0x00FFu;
    r->x = ROM16(0x819903u);
    soe_nz16(r, r->a);
    soe_call_rts(0x8C805Bu, r);   /* spc700_ipl_stream_uploader */
    apu_wait_ready_timeout_bind(soe_pass(r));
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    apu_wait_ready_timeout_bind(soe_pass(r));
    r->p = saved_p;
}
