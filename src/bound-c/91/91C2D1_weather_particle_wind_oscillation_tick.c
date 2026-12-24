/*
 * $91:C2D1 weather_particle_wind_oscillation_tick, RTS, 16-bit A, 16-bit X and Y.
 * Calculate wind velocity delta and oscillation reversal for weather particles.
 *
 * Wind particle horizontal oscillation logic. Checks oscillation flags in `$14E0`: when bit 1 is set, increments wind
 * delta `$14DE` by 32 (`#$20`) up to limit `$0A00`; otherwise decrements wind delta by 32 down to 0, reversing direction
 * bit 1.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(weather_particle_wind_oscillation_tick, 0x91C2D1, RTS)
{
    SOE_AT(0xC2D1);
    r->a = ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xC31E);
        return;
    }
    SOE_AT(0xC2D9);
    if ((r->a & 2u) == 0) {
        SOE_AT(0xC2FD);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR), 0x0020u);
        if (!(r->p & SOE_N)) {
            SOE_AT(0xC306);
            ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR) = r->a;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            if (true) {
                SOE_AT(0xC31D);
                return;
            }
        }
        SOE_AT(0xC30E);
        ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR) = 0u;
        r->a = ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) | 2u;
        ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) = r->a;
        soe_nz16(r, r->a);
        SOE_AT(0xC31D);
        return;
    }
    SOE_AT(0xC2DE);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR), 0x0020u);
    ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR) = r->a;
    soe_cmp16(r, r->a, 0x0A01u);
    if (r->a < 0x0A01u) {
        SOE_AT(0xC2FC);
        return;
    }
    SOE_AT(0xC2ED);
    ABS16(r, WEATHER_PARTICLE_WIND_BASE_RATE_ADDR) = 0x0A00u;
    r->a = ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) & 0xFFFDu;
    ABS16(r, WEATHER_PARTICLE_ANIM_FRAME_ADDR) = r->a;
    soe_nz16(r, r->a);
    SOE_AT(0xC2FC);
}
