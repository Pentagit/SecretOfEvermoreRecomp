/*
 * $91:BF56 projectile_homing_trajectory_and_jitter_tick, RTS, 16-bit A, 16-bit X and Y.
 * Adjusts projectile homing vectors towards active targets, injecting pseudo-random trajectory deviations.
 *
 * Low confidence — Adjusts projectile homing vectors towards active targets, injecting pseudo-random trajectory
 * deviations.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);   /* $80:859B */

SOE_BIND(projectile_homing_trajectory_and_jitter_tick, 0x91BF56, RTS)
{
    bool kept;

    SOE_AT(0xBF56);
    r->a = (uint16_t)((ABS16(r, WEATHER_CAMERA_CURR_X_ADDR) - ABS16(r, WEATHER_CAMERA_PREV_X_ADDR)) | 0xFF00u);
    if ((r->a & 0x0080u) == 0) {
        SOE_AT(0xBF65);
        r->a &= 0x00FFu;
    }
    SOE_AT(0xBF68);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABS16(r, WEATHER_PARTICLE_CURRENT_WIND_ADDR));
    DP16(r, 0x02u) = r->a;
    ABS16(r, WEATHER_PARTICLE_WIND_STEP_TIMER_ADDR)--;
    if ((int16_t)ABS16(r, WEATHER_PARTICLE_WIND_STEP_TIMER_ADDR) < 0) {
        SOE_AT(0xBF73);
        ABS16(r, WEATHER_PARTICLE_WIND_STEP_TIMER_ADDR) = 0x0014u;
        r->a = ABS16(r, WEATHER_PARTICLE_CURRENT_WIND_ADDR);
        soe_cmp16(r, r->a, ABS16(r, WEATHER_PARTICLE_TARGET_WIND_ADDR));
        if (r->a == ABS16(r, WEATHER_PARTICLE_TARGET_WIND_ADDR)) {
            SOE_AT(0xBF8D);
            ABS16(r, WEATHER_PARTICLE_WIND_CHANGE_TIMER_ADDR)--;
            soe_nz16(r, ABS16(r, WEATHER_PARTICLE_WIND_CHANGE_TIMER_ADDR));
            if ((int16_t)ABS16(r, WEATHER_PARTICLE_WIND_CHANGE_TIMER_ADDR) < 0) {
                SOE_AT(0xBF92);
                random_number_generator_bind(soe_pass(r));
                soe_carry(r, false);
                r->a = soe_adc16(r, r->a & 7u, 4u);
                ABS16(r, WEATHER_PARTICLE_WIND_CHANGE_TIMER_ADDR) = r->a;
                random_number_generator_bind(soe_pass(r));
                r->x = 3u;
                kept = (r->a & 1u) != 0;
                r->a = r->a >> 1;
                if (kept) {
                    SOE_AT(0xBFAA);
                    r->x = 7u;
                }
                SOE_AT(0xBFAD);
                ABS16(r, WEATHER_PARTICLE_TARGET_WIND_ADDR) = r->x;
            }
        } else {
            SOE_AT(0xBF81);
            if (r->p & SOE_C) {
                SOE_AT(0xBF88);
                ABS16(r, WEATHER_PARTICLE_CURRENT_WIND_ADDR)--;
            } else {
                SOE_AT(0xBF83);
                ABS16(r, WEATHER_PARTICLE_CURRENT_WIND_ADDR)++;
            }
        }
    }
    SOE_AT(0xBFB0);
    r->y = DP16(r, 0x02u);
    r->x = ABS16(r, WEATHER_PARTICLE_SLOT_INDEX_ADDR);
    ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->x));
    ABSI8(r, 0x0004u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0004u, r->x));
    ABSI8(r, 0x0008u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0008u, r->x));
    ABSI8(r, 0x000Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x000Cu, r->x));
    ABSI8(r, 0x0010u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0010u, r->x));
    ABSI8(r, 0x0014u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0014u, r->x));
    ABSI8(r, 0x0018u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0018u, r->x));
    ABSI8(r, 0x001Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x001Cu, r->x));
    ABSI8(r, 0x0020u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0020u, r->x));
    ABSI8(r, 0x0024u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0024u, r->x));
    ABSI8(r, 0x0028u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0028u, r->x));
    ABSI8(r, 0x002Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x002Cu, r->x));
    ABSI8(r, 0x0030u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0030u, r->x));
    ABSI8(r, 0x0034u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0034u, r->x));
    ABSI8(r, 0x0038u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0038u, r->x));
    ABSI8(r, 0x003Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x003Cu, r->x));
    ABSI8(r, 0x0040u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0040u, r->x));
    ABSI8(r, 0x0044u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0044u, r->x));
    ABSI8(r, 0x0048u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0048u, r->x));
    ABSI8(r, 0x004Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x004Cu, r->x));
    ABSI8(r, 0x0050u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0050u, r->x));
    ABSI8(r, 0x0054u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0054u, r->x));
    ABSI8(r, 0x0058u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0058u, r->x));
    ABSI8(r, 0x005Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x005Cu, r->x));
    ABSI8(r, 0x0060u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0060u, r->x));
    ABSI8(r, 0x0064u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0064u, r->x));
    ABSI8(r, 0x0068u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0068u, r->x));
    ABSI8(r, 0x006Cu, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x006Cu, r->x));
    ABSI8(r, 0x0070u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0070u, r->x));
    ABSI8(r, 0x0074u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0074u, r->x));
    ABSI8(r, 0x0078u, r->x) = (uint8_t)(((uint8_t)r->y) + ABSI8(r, 0x0078u, r->x));
    soe_carry(r, false);
    soe_set_a8(r, soe_adc8(r, (uint8_t)r->y, ABSI8(r, 0x007Cu, r->x)));
    ABSI8(r, 0x007Cu, r->x) = SOE_A8(r);
}
