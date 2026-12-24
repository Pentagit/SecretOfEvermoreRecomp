/*
 * $8F:87FE field_hud_meters_refresh_and_reactivate, RTL, 16-bit A, 16-bit X and Y.
 * Field HUD player status bars and stamina meter reactivator.
 *
 * Reactivates and redraws the bottom-screen field HUD meters (player HP gauges and weapon attack power stamina gauge)
 * upon closing any full-screen ring menu or pause menu.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(field_hud_meters_refresh_and_reactivate, 0x80858C)

SOE_BIND(field_hud_meters_refresh_and_reactivate, 0x8F87FE, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x87FE);
    caller_db = r->db;
    r->db = 0x8Fu;
    DP16(r, 0x02u) = 3u;
    DP16(r, 0x04u) = 0x0018u;
    DP16(r, 0x06u) = 0x001Cu;
    DP16(r, 0x08u) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAFE6u, r);   /* mode7_stream_dialogue_window_rows */
    soe_call_rtl(0x8CAFD0u, r);   /* dialogue_window_vram_blit_fullscreen */
    r->db = caller_db;
    if (ABS16(r, ENTITY_PTR_BOY_ADDR) != 0) {
        SOE_AT(0x8826);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        if ((r->a & 2u) == 0) {
            SOE_AT(0x8832);
            r->a = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);
            if ((r->a & 4u) == 0) {
                SOE_AT(0x883D);
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR), 0x0B20u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8000u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR), 0x0B40u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8014u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR), 0x0B60u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8028u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 2u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 4u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 6u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 8u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 0x0Au) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 0x0Cu) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_BOY_NODE_ADDR + 0x0Eu) = 0x2BFFu;
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_BOY_STATUS_WIDGET_ADDR), 0x0B41u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x3A3Eu;
                DP16(r, 0x28u) = 0x007Eu;
                r->a = 0x007Eu;
                r->x = 0x0010u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            } else {
                SOE_AT(0x883A);
            }
        } else {
            SOE_AT(0x882F);
        }
    } else {
        SOE_AT(0x8823);
    }
    SOE_AT(0x88CC);
    r->x = ABS16(r, ENTITY_PTR_DOG_ADDR);
    if (r->x != 0) {
        SOE_AT(0x88D4);
        r->a = RAM16(CHARM_FLAGS_ADDR);
        if ((r->a & 1u) == 0) {
            SOE_AT(0x88E0);
            r->a = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);
            if ((r->a & 8u) == 0) {
                SOE_AT(0x88EB);
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR), 0x0B20u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8000u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR), 0x0B40u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8014u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR), 0x0B60u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x8028u;
                DP16(r, 0x28u) = 0x008Fu;
                r->a = 0x008Fu;
                r->x = 0x0014u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 2u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 4u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 6u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 8u) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 0x0Au) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 0x0Cu) = 0x2BFFu;
                RAM16(DAMAGE_POPUP_DOG_NODE_ADDR + 0x0Eu) = 0x2BFFu;
                soe_carry(r, false);
                r->a = soe_adc16(r, ABS16(r, HUD_DOG_STATUS_WIDGET_ADDR), 0x0B41u);
                DP16(r, 0x2Eu) = r->a;
                DP16(r, 0x26u) = 0x3A7Eu;
                DP16(r, 0x28u) = 0x007Eu;
                r->a = 0x007Eu;
                r->x = 0x0010u;
                soe_nz16(r, r->x);
                vram_dma_upload_tile_block_bind(soe_pass(r));
                soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
            } else {
                SOE_AT(0x88E8);
            }
        } else {
            SOE_AT(0x88DD);
        }
    } else {
        SOE_AT(0x88D1);
    }
    SOE_AT(0x897A);
    r->a = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);
    if ((r->a & 4u) == 0) {
        SOE_AT(0x8982);
        r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
        soe_nz16(r, r->x);
        if (r->x != 0) {
            SOE_AT(0x8987);
            soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
        }
    }
    SOE_AT(0x898B);
    r->a = ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR);
    if ((r->a & 8u) != 0) {
        SOE_AT(0x899C);
        soe_bit_imm(r, ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR), 2u);
        ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) |= 2u;
        r->a = 2u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        return;
    }
    SOE_AT(0x8993);
    r->x = ABS16(r, ENTITY_PTR_DOG_ADDR);
    soe_nz16(r, r->x);
    if (r->x == 0) {
        SOE_AT(0x899C);
        soe_bit_imm(r, ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR), 2u);
        ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) |= 2u;
        r->a = 2u;
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        return;
    }
    SOE_AT(0x8998);
    soe_call_rtl(0x8F9144u, r);   /* hud_render_entity_hp_string */
    SOE_AT(0x899C);
    soe_bit_imm(r, ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR), 2u);
    ABS16(r, HUD_DIRTY_UPDATE_FLAGS_ADDR) |= 2u;
    r->a = 2u;
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
}
