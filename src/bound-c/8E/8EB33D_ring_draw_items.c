/*
 * $8E:B33D ring_draw_items, RTL, 16-bit A, 16-bit X and Y.
 * Draw the open ring menu's items, with the face on what is held or worn.
 *
 * This routine is called by `$8E:B02C` during the flight frame. It initializes a count in DP `$0A`, a loop counter in DP
 * `$32`, and an entry offset in DP `$0E`. Each iteration uses the quotient at `$4214` with `$061B` to form a masked byte
 * offset into the signed-word table at `$80:88A3`; the second sample is `$0080` bytes later. Sign-dependent
 * hardware-multiply paths calculate scratch values in DP `$02` and `$04` using `$0615` and `$0617` as bases. These two
 * WRAM values are read but are not written by this routine.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(ring_draw_items, 0x9080D2, 0x809033, 0x9081BD)

SOE_BIND(ring_draw_items, 0x8EB33D, RTL)
{
    uint16_t io_value;
    uint16_t saved_x;
    uint16_t saved_a;
    uint16_t saved_a_2;

    SOE_AT(0xB33D);
    r->y = DP16(r, 0x95u);
    DP16(r, 0x0Au) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x32u) = 0u;
    DP16(r, 0x0Eu) = 0x06A3u;
    r->a = 0x06A3u;
    r->y = 4u;
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB34E, r);
        soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x32u) << 8 | DP16(r, 0x32u) >> 8) | 0x0080u));
        SOE_AT(0xB359);
        r->a = soe_db_read16(r, RDMPYL);
        soe_db_write16(r, WRDIVL, (uint16_t)(r->a << 1));
        r->p |= SOE_M;
        soe_db_write8(r, WRDIVB, DP8(r, 0x0Au));
        soe_set_a8(r, DP8(r, 0x0Au));
        r->p &= (uint8_t)~SOE_M;
        SOE_AT(0xB36C);
        io_value = soe_db_read16(r, RDDIVL);
        r->x = ((ABS16(r, FLIGHT_HEADING_ANGLE_ADDR) - io_value) << 1) & 0x01FFu;
        SOE_LOAD(0xB378, r->x);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xB3A4);
            r->a = (uint16_t)(((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) & 0x00FFu) << 8 | (((uint16_t)((r->a ^ 0xFFFFu) + 1u)
                >> 1) & 0x00FFu) >> 8) | ABS16(r, FLIGHT_CRUISE_SPEED_ADDR));
            soe_db_write16(r, WRMPYA, r->a);
            DP16(r, 0x12u) = r->x;
            r->x = (r->x + 0x0080u) & 0x01FFu;
            SOE_LOAD(0xB3BD, r->x);
            r->a = soe_db_read16(r, RDMPYL);
            r->a = (uint16_t)((((r->a << 1) << 8 | (uint16_t)(r->a << 1) >> 8) & 0x01FFu) + ABS16(r, RING_MENU_ORIGIN_X_ADDR));
            DP16(r, 0x02u) = r->a;
        } else {
            SOE_AT(0xB37F);
            soe_db_write16(r, WRMPYA, (uint16_t)(((r->a >> 1) << 8 | (r->a >> 1) >> 8) | ABS16(r, FLIGHT_CRUISE_SPEED_ADDR)));
            r->x = (r->x + 0x0080u) & 0x01FFu;
            SOE_LOAD(0xB38F, r->x);
            r->a = soe_db_read16(r, RDMPYL);
            DP16(r, 0x02u) = ((r->a << 1) << 8 | (uint16_t)(r->a << 1) >> 8) & 0x01FFu;
            DP16(r, 0x02u) = (uint16_t)(ABS16(r, RING_MENU_ORIGIN_X_ADDR) - DP16(r, 0x02u));
        }
        SOE_AT(0xB3CE);
        r->a = ROM16(0x8088A3u + r->x);
        if ((int16_t)r->a < 0) {
            SOE_AT(0xB401);
            r->a = (uint16_t)((((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) << 8 | ((uint16_t)((r->a ^ 0xFFFFu) + 1u) >> 1) >> 8) |
                ABS16(r, FLIGHT_CRUISE_SPEED_ADDR));
            soe_db_write16(r, WRMPYA, r->a);
            SOE_AT(0xB40F);
            r->a = soe_db_read16(r, RDMPYL);
            soe_db_write16(r, WRMPYA, (r->a & 0xFF00u) | 3u);
            SOE_AT(0xB41E);
            r->a = soe_db_read16(r, RDMPYL);
            soe_carry(r, false);
            r->a = soe_adc16(r, (r->a >> 1) & 0x01FFu, ABS16(r, RING_MENU_ORIGIN_Y_ADDR));
            DP16(r, 0x04u) = r->a;
        } else {
            SOE_AT(0xB3D4);
            soe_db_write16(r, WRMPYA, (uint16_t)(((r->a >> 1) << 8 | (r->a >> 1) >> 8) | ABS16(r, FLIGHT_CRUISE_SPEED_ADDR)));
            SOE_AT(0xB3DE);
            r->a = soe_db_read16(r, RDMPYL);
            soe_db_write16(r, WRMPYA, (r->a & 0xFF00u) | 3u);
            SOE_AT(0xB3ED);
            r->a = soe_db_read16(r, RDMPYL);
            DP16(r, 0x04u) = (r->a >> 1) & 0x01FFu;
            soe_carry(r, true);
            r->a = soe_sbc16(r, ABS16(r, RING_MENU_ORIGIN_Y_ADDR), DP16(r, 0x04u));
            DP16(r, 0x04u) = r->a;
        }
        SOE_AT(0xB42E);
        saved_x = r->x;
        SOE_PUSH(0xB42E, saved_x);
        r->y = DP16(r, 0x0Eu);
        soe_nz16(r, r->y);
        soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
        r->a = DP16(r, 0x02u);
        saved_a = r->a;
        SOE_PUSH(0xB437, saved_a);
        DP16(r, 0x02u) = (uint16_t)(r->a - DP16(r, 0x59u) + ABS16(r, MODE7_CAMERA_TARGET_OFFSET_X_ADDR));
        r->a = DP16(r, 0x04u);
        saved_a_2 = r->a;
        SOE_PUSH(0xB443, saved_a_2);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)(r->a - DP16(r, 0x5Bu)), ABS16(r, MODE7_CAMERA_TARGET_OFFSET_Y_ADDR));
        DP16(r, 0x04u) = r->a;
        r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
        if ((r->a & 0x007Cu) != 0) {
            SOE_AT(0xB458);
            soe_carry(r, false);
            r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x32u) << 1), 4u);
            r->x = ABSI16(r, DP16(r, 0x95u), r->a);
            SOE_LOAD(0xB462, r->x);
            r->x = ROM16(0x8E8000u + r->x);
            SOE_LOAD(0xB467, r->x);
            DP16(r, 0x12u) = LONG16(0x8E0006u + r->x);
            r->y = r->a;
            r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
            if ((r->a & 0x0040u) == 0) {
                SOE_AT(0xB486);
                if ((r->a & 8u) == 0) {
                    goto at_B4CD;
                }
                SOE_AT(0xB48B);
                r->x = DP16(r, 0x12u);
                SOE_LOAD(0xB48B, r->x);
                r->a = ROM16(0xC43894u + r->x);
                soe_cmp16(r, r->a, ABS16(r, EQUIPPED_ACCESSORY_ADDR));
                if (r->a != ABS16(r, EQUIPPED_ACCESSORY_ADDR)) {
                    SOE_AT(0xB496);
                    soe_cmp16(r, r->a, ABS16(r, EQUIPPED_BODY_ARMOR_ADDR));
                    if (r->a != ABS16(r, EQUIPPED_BODY_ARMOR_ADDR)) {
                        SOE_AT(0xB49B);
                        soe_cmp16(r, r->a, ABS16(r, EQUIPPED_BRACERS_ADDR));
                        if (r->a != ABS16(r, EQUIPPED_BRACERS_ADDR)) {
                            SOE_AT(0xB4A0);
                            soe_cmp16(r, r->a, ABS16(r, EQUIPPED_HELMET_ADDR));
                            if (r->a != ABS16(r, EQUIPPED_HELMET_ADDR)) {
                                goto at_B4CD;
                            }
                            SOE_AT(0xB4A5);
                            r->x = RAM16(DOG_FORM_INDEX_ADDR);
                            SOE_LOAD(0xB4A9, r->x);
                            r->x = ROM16(0x8EB512u + r->x);
                            SOE_LOAD(0xB4AE, r->x);
                            goto at_B4B4;
                        }
                    }
                }
                SOE_AT(0xB4B1);
                r->x = 0u;
            } else {
                SOE_AT(0xB476);
                soe_cmp16(r, ABS16(r, EQUIPPED_WEAPON_ADDR), DP16(r, 0x12u));
                if (ABS16(r, EQUIPPED_WEAPON_ADDR) != DP16(r, 0x12u)) {
                    SOE_AT(0xB47D);
                    goto at_B4CD;
                }
                SOE_AT(0xB480);
                r->x = 0u;
            }
        at_B4B4:
            SOE_AT(0xB4B4);
            DP16(r, 0x26u) = ROM16(0xC45A75u + r->x);
            DP16(r, 0x27u) = ROM16(0xC45A76u + r->x);
            r->a = ROM16(0x8EB506u + r->x) | 0x0030u;
            DP16(r, 0x06u) = r->a;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        } else {
            SOE_AT(0xB455);
        }
    at_B4CD:
        SOE_AT(0xB4CD);
        r->a = DP16(r, 0x32u);
        soe_cmp16(r, r->a, ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR));
        if (r->a == ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR)) {
            SOE_AT(0xB4D4);
            r->a = ABS16(r, PPU_FRAME_COUNTER_LOW_ADDR);
            if ((r->a & 8u) == 0) {
                goto at_B4E7;
            }
        }
        SOE_AT(0xB4DC);
        DP16(r, 0x06u) = 0x0030u;
        r->a = 0x0030u;
        r->x = DP16(r, 0x0Eu);
        soe_nz16(r, r->x);
        soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
    at_B4E7:
        SOE_AT(0xB4E7);
        DP16(r, 0x04u) = saved_a_2;
        DP16(r, 0x02u) = saved_a;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Eu), 0x0010u);
        DP16(r, 0x0Eu) = r->a;
        r->a = (uint16_t)(DP16(r, 0x32u) + 1u);
        r->x = saved_x;
        soe_cmp16(r, r->a, DP16(r, 0x0Au));
        if (r->a == DP16(r, 0x0Au)) {
            SOE_AT(0xB505);
            return;
        }
        SOE_AT(0xB500);
        DP16(r, 0x32u) = r->a;
    }
}
