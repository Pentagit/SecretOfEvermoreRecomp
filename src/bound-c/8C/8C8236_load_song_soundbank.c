/*
 * $8C:8236 load_song_soundbank, RTL, 16-bit A, 16-bit X and Y.
 * Song soundbank validation & sample loader.
 *
 * Validates whether a requested instrument soundbank is currently resident in SPC700 RAM (`$7E:0E4B`). If a new
 * soundbank is required, it looks up the ROM sample block from table `$81:9903`, sends APU preparation command `0x0E`,
 * streams sample data via the IPL transfer routine `$805B`, finalizes with command `0x02`, and records the active bank
 * ID in `$0E4B`. Full disassembly and clean C reconstruction: `docs/disassembly/audio/spc-handshake.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void apu_wait_ready_timeout_bind(soe_regs r);   /* $8C:81D4 */

SOE_ENTRY_DB(load_song_soundbank, 0x8C81FD, 0x8C805B, 0x8C81D4)

SOE_BIND(load_song_soundbank, 0x8C8236, RTL)
{
    uint16_t saved_a;
    uint16_t saved_a_2;

    SOE_AT(0x8236);
    r->x = r->a;
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0x828E);
        return;
    }
    SOE_AT(0x823E);
    r->a &= 0x00FFu;
    soe_cmp16(r, r->a, ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR));
    if (r->a == ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR)) {
        SOE_AT(0x828E);
        return;
    }
    SOE_AT(0x8246);
    ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) << 1), ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR));
    r->x = r->a;
    SOE_LOAD(0x8251, r->x);
    saved_a = ROM16(0x819903u + r->x);
    SOE_PUSH(0x8256, saved_a);
    saved_a_2 = ROM16(0x819905u + r->x) & 0x00FFu;
    SOE_PUSH(0x825E, saved_a_2);
    r->a = (uint16_t)((ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) << 8 | ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) >> 8) | ABS16(r,
        RESIDENT_SOUNDBANK_ID_ADDR));
    ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) = r->a;
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = saved_a_2;
    r->x = saved_a;
    soe_nz16(r, r->x);
    soe_call_rts(0x8C805Bu, r);   /* spc700_ipl_stream_uploader */
    apu_wait_ready_timeout_bind(soe_pass(r));
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    apu_wait_ready_timeout_bind(soe_pass(r));
    r->a = ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) & 0x00FFu;
    ABS16(r, RESIDENT_SOUNDBANK_ID_ADDR) = r->a;
    soe_nz16(r, r->a);
    SOE_AT(0x828E);
}
