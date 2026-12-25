/*
 * $80:84C9 fatal_reset_recovery_handler, RTL, 16-bit A, 16-bit X and Y.
 * Fatal engine fault recovery and warm reset trampoline.
 *
 * Fatal error recovery and warm system reset trampoline: - Clears the APU IPC mutex lock `$7E:0E65`. - Forces PPU screen
 * display blanking with brightness $50 (`STA $2100`). - Disables hardware interrupts, auto-joypad, and HDMA (`STZ
 * $4200`, `STZ $0E6B`, `STZ $420C`). - Reinitializes the CPU stack pointer to `$1FFF` (`LDX #$1FFF; TXS`). - Pushes
 * reset status parameter (`PEA $0001`). - Disables interrupts (`SEI`) and executes long jump directly into warm boot
 * init sequence at `$80:8034`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define BG12NBA     0x210Bu
#define BG1HOFS     0x210Du
#define BG1SC       0x2107u
#define BG1VOFS     0x210Eu
#define BG2HOFS     0x210Fu
#define BG2SC       0x2108u
#define BG2VOFS     0x2110u
#define BG34NBA     0x210Cu
#define BG3HOFS     0x2111u
#define BG3SC       0x2109u
#define BG3VOFS     0x2112u
#define BG4HOFS     0x2113u
#define BG4SC       0x210Au
#define BG4VOFS     0x2114u
#define BGMODE      0x2105u
#define CGADSUB     0x2131u
#define CGDATAREAD  0x213Bu
#define CGWSEL      0x2130u
#define COLDATA     0x2132u
#define HDMAEN      0x420Cu
#define HTIMEL      0x4207u
#define INIDISP     0x2100u
#define M7A         0x211Bu
#define M7B         0x211Cu
#define M7C         0x211Du
#define M7D         0x211Eu
#define M7SEL       0x211Au
#define M7X         0x211Fu
#define M7Y         0x2120u
#define MDMAEN      0x420Bu
#define MEMSEL      0x420Du
#define MOSAIC      0x2106u
#define NMITIMEN    0x4200u
#define OAMDATAREAD 0x2138u
#define OBSEL       0x2101u
#define OPHCT       0x213Cu
#define OPVCT       0x213Du
#define SETINI      0x2133u
#define SLHV        0x2137u
#define TM          0x212Cu
#define TMW         0x212Eu
#define TS          0x212Du
#define TSW         0x212Fu
#define VMADDL      0x2116u
#define VMAIN       0x2115u
#define VMDATALREAD 0x2139u
#define VTIMEL      0x4209u
#define W12SEL      0x2123u
#define W34SEL      0x2124u
#define WBGLOG      0x212Au
#define WH0         0x2126u
#define WH1         0x2127u
#define WH2         0x2128u
#define WH3         0x2129u
#define WMADDH      0x2183u
#define WMADDL      0x2181u
#define WMDATA      0x2180u
#define WOBJLOG     0x212Bu
#define WOBJSEL     0x2125u
#define WRIO        0x4201u

void snes_install_dummy_irq_vector_bind(soe_regs r);   /* $80:857F */

SOE_BIND(fatal_reset_recovery_handler, 0x8084C9, RTL)
{
    uint16_t saved_y;
    uint8_t io_value;
    uint8_t io_value_2;
    uint8_t io_value_4;
    uint8_t io_value_6;
    uint8_t io_value_8;
    uint8_t io_value_10;
    uint8_t io_value_12;

    SOE_AT(0x84C9);
    ABS16(r, APU_IPC_MUTEX_LOCK_ADDR) = 0u;
    soe_db_write8(r, INIDISP, 0x50u);
    soe_db_write8(r, NMITIMEN, 0u);
    ABS8(r, NMITIMEN_MIRROR_ADDR) = 0u;
    soe_db_write8(r, HDMAEN, 0u);
    soe_set_a8(r, 0x50u);
    r->x = 0x1FFFu;
    soe_txs(0x8084E1u, r);
    r->p |= SOE_I;
    SOE_AT(0x8034);
    r->d = 0u;
    r->db = 0x80u;
    soe_io_write8(OBSEL, 0u);
    soe_io_write8(BGMODE, 0u);
    soe_io_write8(MOSAIC, 0u);
    soe_io_write8(BG1SC, 0u);
    soe_io_write8(BG2SC, 0u);
    soe_io_write8(BG3SC, 0u);
    soe_io_write8(BG4SC, 0u);
    soe_io_write8(BG12NBA, 0u);
    soe_io_write8(BG34NBA, 0u);
    soe_io_write8(BG1HOFS, 0u);
    soe_io_write8(BG1HOFS, 0u);
    soe_io_write8(BG1VOFS, 0xFFu);
    soe_io_write8(BG1VOFS, 0xFFu);
    soe_io_write8(BG2HOFS, 0u);
    soe_io_write8(BG2HOFS, 0u);
    soe_io_write8(BG2VOFS, 0xFFu);
    soe_io_write8(BG2VOFS, 0xFFu);
    soe_io_write8(BG3HOFS, 0u);
    soe_io_write8(BG3HOFS, 0u);
    soe_io_write8(BG3VOFS, 0xFFu);
    soe_io_write8(BG3VOFS, 0xFFu);
    soe_io_write8(BG4HOFS, 0u);
    soe_io_write8(BG4HOFS, 0u);
    soe_io_write8(BG4VOFS, 0xFFu);
    soe_io_write8(BG4VOFS, 0xFFu);
    soe_io_write8(VMAIN, 0x80u);
    soe_io_write8(M7SEL, 0u);
    soe_io_write8(M7A, 0u);
    soe_io_write8(M7A, 1u);
    soe_io_write8(M7B, 0u);
    soe_io_write8(M7B, 0u);
    soe_io_write8(M7C, 0u);
    soe_io_write8(M7C, 0u);
    soe_io_write8(M7D, 0u);
    soe_io_write8(M7D, 1u);
    soe_io_write8(M7X, 0u);
    soe_io_write8(M7X, 0u);
    soe_io_write8(M7Y, 0u);
    soe_io_write8(M7Y, 0u);
    soe_io_write8(W12SEL, 0u);
    soe_io_write8(W34SEL, 0u);
    soe_io_write8(WOBJSEL, 0u);
    soe_io_write8(WH0, 0u);
    soe_io_write8(WH1, 0u);
    soe_io_write8(WH2, 0u);
    soe_io_write8(WH3, 0u);
    soe_io_write8(WBGLOG, 0u);
    soe_io_write8(WOBJLOG, 0u);
    soe_io_write8(TM, 0u);
    soe_io_write8(TS, 0u);
    soe_io_write8(TMW, 0u);
    soe_io_write8(TSW, 0u);
    soe_io_write8(CGWSEL, 0x30u);
    soe_io_write8(CGADSUB, 0u);
    soe_io_write8(COLDATA, 0xE0u);
    soe_io_write8(SETINI, 0u);
    soe_io_write8(NMITIMEN, 0u);
    soe_io_write8(WRIO, 0xFFu);
    soe_io_write8(HTIMEL, 0u);
    soe_io_write8(0x4208u, 0u);
    soe_io_write8(VTIMEL, 0u);
    soe_io_write8(0x420Au, 0u);
    soe_io_write8(MDMAEN, 0u);
    soe_io_write8(HDMAEN, 0u);
    soe_io_write8(MEMSEL, 1u);
    soe_set_a8(r, 1u);
    soe_io_write16(0x4305u, 0u);
    soe_io_write16(0x4300u, 0x1809u);
    soe_io_write16(0x4302u, 0x8000u);
    soe_io_write8(0x4304u, 0x80u);
    soe_io_write16(VMADDL, 0u);
    soe_io_write8(MDMAEN, 1u);
    soe_io_write16(0x4305u, 0u);
    soe_io_write16(0x4300u, 0x8008u);
    soe_io_write16(0x4302u, 0x8000u);
    soe_io_write8(0x4304u, 0x80u);
    soe_io_write16(WMADDL, 0u);
    soe_io_write8(WMADDH, 0x7Eu);
    soe_io_write8(MDMAEN, 1u);
    soe_io_write16(0x4305u, 0u);
    soe_io_write16(0x4300u, 0x8008u);
    soe_io_write16(0x4302u, 0x8000u);
    soe_io_write8(0x4304u, 0x80u);
    soe_io_write16(WMADDL, 0u);
    soe_io_write8(WMADDH, 0x7Fu);
    soe_io_write8(MDMAEN, 1u);
    saved_y = 1u;
    RAM16(JOYPAD1_TRIGGERED_ADDR) = 0x008Fu;
    RAM16(PPU_SHADOW_BG1VOFS_ADDR) = 0x00FFu;
    RAM16(PPU_SHADOW_BG2VOFS_ADDR) = 0x00FFu;
    RAM16(PPU_SHADOW_BG3VOFS_ADDR) = 0x00FFu;
    RAM16(SCREEN_SHAKE_PREV_Y_DISPLACEMENT_ADDR) = 0x00FFu;
    RAM16(SCREEN_SHAKE_Y_DISPLACEMENT_ADDR) = 0x00FFu;
    RAM16(PPU_SHADOW_BG4VOFS_ADDR) = 0x00FFu;
    RAM16(VRAM_SINGLE_TILE_ADDR_QUEUE_ADDR) = 0xFFFFu;
    r->a = 0xFFFFu;
    r->x = 1u;
    r->y = 1u;
    soe_nz16(r, r->a);
    snes_install_dummy_irq_vector_bind(soe_pass(r));
    r->a = 0xF00Du;
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), 1u));
    soe_set_a8(r, soe_io_read8(SLHV));
    io_value = soe_io_read8(OAMDATAREAD);
    io_value_2 = soe_io_read8(SLHV);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r) ^ io_value, io_value_2));
    if (!(r->p & SOE_C)) {
        SOE_AT(0x81AC);
        io_value_4 = soe_io_read8(OPHCT);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r) ^ io_value_4, 1u));
        r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    }
    SOE_AT(0x81B2);
    io_value_6 = soe_io_read8(OPVCT);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), io_value_6));
    if (!(r->p & SOE_C)) {
        SOE_AT(0x81B7);
        io_value_8 = soe_io_read8(WMDATA);
        io_value_10 = soe_io_read8(VMDATALREAD);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r) ^ io_value_8, io_value_10));
    }
    SOE_AT(0x81BD);
    io_value_12 = soe_io_read8(CGDATAREAD);
    soe_set_a8(r, soe_adc8(r, SOE_A8(r), io_value_12));
    r->a = r->a ^ 0xDEADu ^ 0x63C7u;
    RAM16(RNG_SEED_0_ADDR) = r->a;
    r->a = r->a ^ 0xBABEu ^ 0xE294u;
    RAM16(RNG_SEED_1_ADDR) = r->a;
    r->a = r->a ^ 0xBEEFu ^ 0x5A0Du;
    RAM16(RNG_SEED_2_ADDR) = r->a;
    RAM16(RNG_SEED_3_ADDR) = r->a ^ 0xFACEu ^ 0x18BFu;
    RAM16(CURRENT_MUSIC_TRACK_ADDR) = 0xFFFFu;
    r->a = saved_y;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x8201);
        r->a = 0x001Au;
        r->y = 0u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
        r->a = 0x001Cu;
        r->y = 0x8000u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
        r->a = 0x0048u;
        r->y = 0u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
        soe_call_rtl(0x80B5B1u, r);   /* title_screen_push_f0f0_and_fade */
        soe_call_rtl(0x80B72Bu, r);   /* title_demo_sequence_return_stub */
    } else {
        SOE_AT(0x81EF);
        soe_call_rtl(0x8C8000u, r);   /* upload_sound_driver_mirror_cc8000 */
        soe_call_rtl(0x80B5B6u, r);   /* enable_nmi_and_enter_frame_loop */
        soe_call_rtl(0x8C801Fu, r);   /* spc700_driver_boot_and_music_init */
        soe_call_rtl(0x80B72Bu, r);   /* title_demo_sequence_return_stub */
    }
    SOE_AT(0x8227);
    soe_io_write8(NMITIMEN, 0x81u);
    RAM8(NMITIMEN_MIRROR_ADDR) = 0x81u;
    soe_set_a8(r, 0x81u);
    RAM16(APU_IPC_MUTEX_LOCK_ADDR)--;
    soe_nz16(r, RAM16(APU_IPC_MUTEX_LOCK_ADDR));
    soe_call_rtl(0x808B66u, r);   /* main_loop_entry */
}
