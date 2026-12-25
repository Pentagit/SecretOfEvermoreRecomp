/*
 * $80:B5B6 enable_nmi_and_enter_frame_loop, RTL, 16-bit A, 16-bit X and Y.
 * Enable NMI and auto-joypad, then run the first frames.
 *
 * The reset code's last step. Because NMI is switched on just after vblank began, hardware fires the first NMI
 * immediately; an emulator that only delivers NMI at the start of vblank misses it and runs one NMI behind from then on
 * (SecretOfEvermoreRecomp docs/imperfections/late-nmi.md).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define CGADD       0x2121u
#define CGDATA      0x2122u
#define INIDISP     0x2100u
#define NMITIMEN    0x4200u

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void title_screen_ppu_layer_registers_init_bind(soe_regs r);   /* $80:B3B0 */

SOE_ENTRY_DB(enable_nmi_and_enter_frame_loop, 0x80B3B0, 0x80B406, 0x80858C)

SOE_BIND(enable_nmi_and_enter_frame_loop, 0x80B5B6, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xB5B6);
    r->p |= SOE_M;
    soe_db_write8(r, NMITIMEN, 0x81u);
    ABS8(r, NMITIMEN_MIRROR_ADDR) = 0x81u;
    soe_set_a8(r, 0x81u);
    r->p &= (uint8_t)~SOE_M;
    soe_nz8(r, SOE_A8(r));
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    soe_call_rtl(0x80B506u, r);   /* poll_title_input_and_signal_abort */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x0080u;
    saved_x = 0u;
    r->x = 0u;
    if (r->x != 0) {
        SOE_AT(0xB5D7);
        r->a = ABS16(r, JOYPAD1_HELD_ADDR);
        soe_nz16(r, r->a);
        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    }
    SOE_AT(0xB5DE);
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x0080u;
    ABS16(r, DEMO_ABORT_REQUESTED_ADDR) = 0u;
    ABS16(r, DEMO_ABORT_BUTTON_MASK_ADDR) = saved_x;
    r->a = saved_x;
    soe_nz16(r, r->a);
    title_screen_ppu_layer_registers_init_bind(soe_pass(r));
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x0080u;
    r->a = 0x0080u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B506u, r);   /* poll_title_input_and_signal_abort */
    soe_call_rtl(0x80B406u, r);   /* title_screen_background_graphics_and_palette_dma */
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = 0x0128u;
    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = 0xFFBFu;
    ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = 0x0120u;
    ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = 0xFFC7u;
    ABS16(r, PPU_SHADOW_BG3HOFS_ADDR) = 0u;
    ABS16(r, PPU_SHADOW_BG3VOFS_ADDR) = 0x000Fu;
    r->p |= SOE_M;
    soe_db_write8(r, CGADD, 2u);
    soe_db_write8(r, CGDATA, 0u);
    soe_db_write8(r, CGDATA, 0u);
    soe_db_write8(r, CGDATA, 0u);
    soe_db_write8(r, CGDATA, 0u);
    soe_set_a8(r, 2u);
    r->p &= (uint8_t)~SOE_M;
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0x000Fu;
    DP16(r, 0x12u) = 0x0018u;
    r->a = 0x0018u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B523u, r);   /* title_wait_frames_with_abort_poll */
    r->a = ABS16(r, DEMO_ABORT_REQUESTED_ADDR);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xB64A);
        ABS16(r, JOYPAD1_TRIGGERED_ADDR) = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
        DP16(r, 0x02u) = ABS16(r, PPU_SHADOW_BG1HOFS_ADDR);
        DP16(r, 0x04u) = ABS16(r, PPU_SHADOW_BG1VOFS_ADDR);
        DP16(r, 0x06u) = ABS16(r, PPU_SHADOW_BG2HOFS_ADDR);
        DP16(r, 0x08u) = ABS16(r, PPU_SHADOW_BG2VOFS_ADDR);
        DP16(r, 0x0Au) = 0u;
        DP16(r, 0x0Eu) = 0xFFF5u;
        r->a = 0xFFF5u;
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xB66B, r);
            r->x = DP16(r, 0x0Au);
            SOE_LOAD(0xB66B, r->x);
            r->a = (uint16_t)(DP16(r, 0x02u) - 1u);
            DP16(r, 0x02u) = r->a;
            ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) = (uint16_t)(r->a + ROM16(0x80B531u + r->x));
            r->a = (uint16_t)(DP16(r, 0x04u) + 2u);
            DP16(r, 0x04u) = r->a;
            ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) = r->a;
            r->a = (uint16_t)(DP16(r, 0x06u) - 1u);
            DP16(r, 0x06u) = r->a;
            ABS16(r, PPU_SHADOW_BG2HOFS_ADDR) = (uint16_t)(r->a + ROM16(0x80B551u + r->x));
            r->a = (uint16_t)(DP16(r, 0x08u) + 2u);
            DP16(r, 0x08u) = r->a;
            ABS16(r, PPU_SHADOW_BG2VOFS_ADDR) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, r->x, 4u);
            r->a &= 0x003Fu;
            DP16(r, 0x0Au) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x80B506u, r);   /* poll_title_input_and_signal_abort */
            r->a = ABS16(r, DEMO_ABORT_REQUESTED_ADDR);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                break;
            }
            SOE_AT(0xB6B9);
            r->a = DP16(r, 0x0Eu);
            if ((int16_t)(r->a - 0x0051u) >= 0) {
                SOE_AT(0xB6EC);
                DP16(r, 0x0Eu)++;
                if ((int16_t)(r->a - 0x00F1u) >= 0) {
                    goto at_B6FE;
                }
                SOE_AT(0xB6F3);
                soe_carry(r, false);
                r->a = soe_adc16(r, (uint16_t)((r->a - 1u) ^ 0xFFFFu), 0x00F0u);
                r->a = r->a >> 1;
            } else {
                SOE_AT(0xB6C0);
                r->a++;
                DP16(r, 0x0Eu) = r->a;
                if ((int16_t)r->a < 0) {
                    goto at_B6FE;
                }
            }
            SOE_AT(0xB6C5);
            r->a = (uint16_t)((r->a >> 2) << 8 | (r->a >> 2) >> 8);
            r->p |= SOE_M;
            soe_db_write8(r, INIDISP, 0x80u);
            soe_db_write8(r, CGADD, 2u);
            soe_set_a8(r, 2u);
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, CGDATA, SOE_A8(r));
            soe_db_write8(r, CGDATA, 0u);
            soe_db_write8(r, CGDATA, SOE_A8(r) >> 1);
            soe_db_write8(r, CGDATA, 0u);
            soe_db_write8(r, INIDISP, ABS8(r, JOYPAD1_TRIGGERED_ADDR));
            soe_set_a8(r, ABS8(r, JOYPAD1_TRIGGERED_ADDR));
            r->p &= (uint8_t)~SOE_M;
        at_B6FE:
            SOE_AT(0xB6FE);
            r->a = DP16(r, 0x04u);
            soe_cmp16(r, r->a, 0x01BDu);
            if ((int16_t)(r->a - 0x01BDu) >= 0) {
                goto at_B718;
            }
            SOE_AT(0xB705);
        }
        SOE_AT(0xB6B6);
        SOE_AT(0xB708);
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
        r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR) & 0x000Fu;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xB714);
            soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
        }
    } else {
        SOE_AT(0xB647);
    }
at_B718:
    SOE_AT(0xB718);
    soe_call_rtl(0x8085D8u, r);   /* wait_for_frame_and_prep_input_filter */
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    r->p |= SOE_M;
    soe_db_write8(r, NMITIMEN, 0u);
    ABS8(r, NMITIMEN_MIRROR_ADDR) = 0u;
    r->p &= (uint8_t)~SOE_M;
}
