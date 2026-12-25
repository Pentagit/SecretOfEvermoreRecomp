/*
 * $91:C31F hdma_gradient_channel_5_table_upload, RTS, 16-bit A, 16-bit X and Y.
 * Builds vertical HDMA screen gradient tables and arms SNES DMA Channel 5 for lighting effects.
 *
 * Low confidence — Builds vertical HDMA screen gradient tables and arms SNES DMA Channel 5 for lighting effects.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(hdma_gradient_channel_5_table_upload, 0x91C31F, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xC31F);
    caller_db = r->db;
    r->db = 0x7Fu;
    RAM8(0x1D707u) = 0xF0u;
    RAM16(0x1D708u) = 0xD1C0u;
    RAM8(0x1D70Au) = 0xF0u;
    RAM16(0x1D70Bu) = 0xD2A0u;
    RAM8(0x1D70Du) = 0u;
    r->db = caller_db;
    soe_db_write8(r, 0x4350u, 0x42u);
    soe_db_write16(r, 0x4352u, 0xD707u);
    soe_db_write8(r, 0x4354u, 0x7Fu);
    soe_db_write8(r, 0x4351u, 0x0Eu);
    soe_db_write8(r, 0x4357u, 0x7Fu);
    soe_db_write8(r, 0x4360u, 0x42u);
    soe_db_write16(r, 0x4362u, 0xD707u);
    soe_db_write8(r, 0x4364u, 0x7Fu);
    soe_db_write8(r, 0x4361u, 0x10u);
    soe_db_write8(r, 0x4367u, 0x7Fu);
    soe_set_a8(r, ABS8(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR));
    r->x = 0xD707u;
    if ((SOE_A8(r) & 4u) == 0) {
        SOE_AT(0xC37E);
        soe_set_a8(r, DP8(r, 0x72u));
        soe_nz8(r, SOE_A8(r));
        if (SOE_A8(r) == 0) {
            SOE_AT(0xC3A1);
            return;
        }
    }
    SOE_AT(0xC382);
    ABS8(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) = SOE_A8(r) & 0xFBu;
    DP8(r, 0x72u) &= (uint8_t)~0x60u;
    soe_set_a8(r, ABS8(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR));
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int8_t)SOE_A8(r) < 0 ? SOE_N : 0));
    if ((SOE_A8(r) & 1u) == 0) {
        SOE_AT(0xC392);
        DP8(r, 0x72u) |= 0x20u;
        soe_set_a8(r, ABS8(r, WEATHER_SYSTEM_ACTIVE_FLAG_ADDR));
        soe_nz8(r, SOE_A8(r));
    }
    SOE_AT(0xC399);
    soe_bit_imm(r, SOE_A8(r), 2u);
    if ((SOE_A8(r) & 2u) != 0) {
        SOE_AT(0xC3A1);
        return;
    }
    SOE_AT(0xC39D);
    soe_bit_imm(r, DP8(r, 0x72u), 0x40u);
    DP8(r, 0x72u) |= 0x40u;
    soe_set_a8(r, 0x40u);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int8_t)SOE_A8(r) < 0 ? SOE_N : 0));
    SOE_AT(0xC3A1);
}
