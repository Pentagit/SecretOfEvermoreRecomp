/*
 * $8C:8000 upload_sound_driver_mirror_cc8000, RTL, 16-bit A, 16-bit X and Y.
 * Sound driver uploader and SPC700 initialization routines (HiROM linear bank mirror).
 *
 * Sound driver upload and SPC700 bootloader routines in HiROM Bank `$CC` (`$CC:8000..$CC:8361`). Linear bank mirror of
 * FastROM routines at `$8C:8000..$8C:8361` (`upload_sound_driver`, `spc700_driver_boot_and_music_init`,
 * `spc700_ipl_bootloader_handshake_block`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define HDMAEN      0x420Cu
#define NMITIMEN    0x4200u

SOE_ENTRY_DB(upload_sound_driver_mirror_cc8000, 0x8C810E)

SOE_BIND(upload_sound_driver_mirror_cc8000, 0x8C8000, RTL)
{
    uint8_t saved_p;

    SOE_AT(0x8000);
    saved_p = r->p;
    SOE_PUSH(0x8000, saved_p);
    r->p |= SOE_I;
    soe_db_write8(r, NMITIMEN, 0u);
    soe_db_write8(r, HDMAEN, 0u);
    ABS16(r, APU_TRANSFER_DEPTH_ADDR) = 0u;
    ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) = 0u;
    r->a = 0x0081u;
    r->x = 0x8000u;
    soe_nz16(r, r->a);
    soe_call_rts(0x8C810Eu, r);   /* spc700_stream_data_block_and_handshake */
    r->p = saved_p;
}
