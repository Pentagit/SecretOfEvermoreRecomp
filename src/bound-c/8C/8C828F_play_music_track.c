/*
 * $8C:828F play_music_track, RTL, 16-bit A, 16-bit X and Y.
 * Music track dispatcher & playback loader.
 *
 * Top-level music track driver routine. Sets up stereo panning / master volume via APU command `0x1C`, mutes previous
 * track playback via command `0x1A`, indexes ROM metadata at `$81:9900` to determine the required instrument soundbank,
 * triggers soundbank streaming via `load_song_soundbank` (`$8C:8236`), and finally triggers song playback via APU
 * command `0x06`. Full disassembly and clean C reconstruction: `docs/disassembly/audio/spc-handshake.md`. Primary
 * injection point for MSU-1 CD audio streaming (`docs/msu1/README.md`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(play_music_track, 0x8C81FD, 0x8C8236)

SOE_BIND(play_music_track, 0x8C828F, RTL)
{
    SOE_AT(0x828F);
    ABS16(r, ACTIVE_MUSIC_TRACK_ID_ADDR) = r->a;
    r->a = 0x001Cu;
    r->y = 0x8080u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = 0x001Au;
    r->y = 0u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
    r->a = (uint16_t)((ROM16(0x819900u) & 0x00FFu) + 1u);
    DP16(r, 0xA0u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)((r->a << 1) + DP16(r, 0xA0u) + 0x9903u), ABS16(r, ACTIVE_MUSIC_TRACK_ID_ADDR));
    DP16(r, 0xA0u) = r->a;
    DP8(r, 0xA2u) = 0x81u;
    soe_set_a8(r, 0x81u);
    r->a = LONG16(SOE_DPPTR(r, 0xA0u)) & 0x00FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C8236u, r);   /* load_song_soundbank */
    r->a = 6u;
    r->y = ABS16(r, ACTIVE_MUSIC_TRACK_ID_ADDR);
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
}
