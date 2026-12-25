/*
 * $91:A924 spell_projectile_oam_sprite_render, RTL, 16-bit A, 16-bit X and Y.
 * Renders animated spell projectile particles and glowing energy orbs to SNES hardware OAM.
 *
 * Low confidence — Renders animated spell projectile particles and glowing energy orbs to SNES hardware OAM.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(spell_projectile_oam_sprite_render)

SOE_BIND(spell_projectile_oam_sprite_render, 0x91A924, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;
    uint16_t saved_a_7;
    uint16_t saved_a_8;
    uint16_t kept;
    uint16_t kept_2;
    uint16_t kept_3;
    uint16_t kept_4;
    uint16_t kept_5;
    uint16_t kept_6;
    uint16_t kept_7;

    SOE_AT(0xA924);
    caller_db = r->db;
    r->db = 0x91u;
    RAM16(DYNAMIC_COLLISION_OVERRIDE_COUNT_ADDR)--;
    RAM16(ALCHEMY_PALETTE_CYCLE_TIMER_ADDR) = RAM16(ALCHEMY_PALETTE_CYCLE_SPEED_ADDR);
    saved_a = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u);
    SOE_PUSH(0xA933, saved_a);
    saved_a_2 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u);
    SOE_PUSH(0xA937, saved_a_2);
    saved_a_3 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u);
    SOE_PUSH(0xA93B, saved_a_3);
    saved_a_4 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au);
    SOE_PUSH(0xA93F, saved_a_4);
    saved_a_5 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu);
    SOE_AT(0xA943);
    SOE_PUSH(0xA943, saved_a_5);
    saved_a_6 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu);
    SOE_PUSH(0xA947, saved_a_6);
    saved_a_7 = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u);
    SOE_PUSH(0xA94B, saved_a_7);
    r->a = RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u);
    saved_a_8 = r->a;
    SOE_PUSH(0xA94F, saved_a_8);
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xA950, r);
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x24u));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xA95C, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR));
        kept = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept;
        r->a = soe_adc16(r, r->a, ROM16(0x8088A3u + r->x));
        DP16(r, 0x02u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x26u));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xA97B, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR));
        kept_2 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_2;
        r->a = (uint16_t)(r->a + ROM16(0x8088A3u + r->x) + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
        DP16(r, 0x02u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x28u));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xA99D, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR));
        kept_3 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_3;
        r->a = (uint16_t)(r->a + ROM16(0x8088A3u + r->x) + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
        DP16(r, 0x02u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x2Au));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au) = r->a;
        r->x = r->a;
        SOE_LOAD(0xA9BF, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR));
        kept_4 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_4;
        r->a = (uint16_t)((((uint16_t)((r->a + ROM16(0x8088A3u + r->x) + (r->p & SOE_C) + DP16(r, 0x02u)) ^ 0x8000u) >> 1) >> 2)
            + RAM16(SPELL_PROJECTILE_ORIGIN_X_ADDR));
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, 0x1000u);
        DP16(r, 0x02u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x2Cu));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu) = r->a;
        r->x = r->a;
        SOE_AT(0xA9EF);
        SOE_LOAD(0xA9EF, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 2u));
        kept_5 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_5;
        r->a = soe_adc16(r, r->a, ROM16(0x8088A3u + r->x));
        DP16(r, 0x04u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x2Eu));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu) = r->a;
        r->x = r->a;
        SOE_LOAD(0xAA0E, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 2u));
        kept_6 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_6;
        r->a = (uint16_t)(r->a + ROM16(0x8088A3u + r->x) + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x30u));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xAA30, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 2u));
        kept_7 = r->a & 0x01FEu;
        r->a = ROM16(0x8088A3u + r->x);
        r->x = kept_7;
        r->a = (uint16_t)(r->a + ROM16(0x8088A3u + r->x) + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
        DP16(r, 0x04u) = r->a;
        r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x32u));
        r->a &= 0x01FEu;
        RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xAA52, r->x);
        r->a = soe_adc16(r, r->a, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 2u));
        r->y = r->a & 0x01FEu;
        r->a = (uint16_t)((ROM16(0x8088A3u + r->x) + ROM16(0x8088A3u + r->y) + (r->p & SOE_C) + DP16(r, 0x04u)) ^ 0x8000u);
        soe_carry(r, true);
        r->a = soe_sbc16(r, (uint16_t)((r->a >> 3) + RAM16(SPELL_PROJECTILE_ORIGIN_Y_ADDR)), 0x1000u);
        DP16(r, 0x04u) = r->a;
        DP16(r, 0x06u) = 0x0034u;
        r->a = 0x0034u;
        r->x = r->y;
        soe_nz16(r, r->a);
        soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
        RAM16(ALCHEMY_PALETTE_CYCLE_TIMER_ADDR)--;
        soe_nz16(r, RAM16(ALCHEMY_PALETTE_CYCLE_TIMER_ADDR));
        if (RAM16(ALCHEMY_PALETTE_CYCLE_TIMER_ADDR) == 0) {
            break;
        }
        SOE_AT(0xAA84);
    }
    SOE_AT(0xAA87);
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u) = saved_a_8;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u) = saved_a_7;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu) = saved_a_6;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu) = saved_a_5;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au) = saved_a_4;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u) = saved_a_3;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u) = saved_a_2;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u) = saved_a;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x14u));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 4u) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x16u));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 6u) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x18u));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 8u) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x1Au));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Au) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x1Cu));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Cu) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x1Eu));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x0Eu) = r->a & 0x01FEu;
    r->a = (uint16_t)(RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u) + RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x20u));
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x10u) = r->a & 0x01FEu;
    soe_carry(r, false);
    r->a = soe_adc16(r, RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u), RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x22u));
    r->a &= 0x01FEu;
    RAM16(ALCHEMY_PALETTE_CYCLE_STEPS_ADDR + 0x12u) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
