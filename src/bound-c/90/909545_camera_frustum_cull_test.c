/*
 * $90:9545 camera_frustum_cull_test (knowledge/routines/camera_frustum_cull_test.md),
 * RTL, 16-bit A, X, Y.
 *
 * Signed 16-bit frustum cull check: tests DP $48 (actor_world_y) in [VIEWPORT_CULL_MIN_Y, VIEWPORT_CULL_MAX_Y)
 * and DP $46 (actor_world_x) in [VIEWPORT_CULL_MIN_X, VIEWPORT_CULL_MAX_X).
 * Returns C=1 if inside, C=0 if culled.
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_ACTOR_X 0x46
#define DP_ACTOR_Y 0x48

static bool signed_lt_cmp(soe_regs r, uint16_t a, uint16_t b)
{
    int16_t diff = (int16_t)(a - b);
    r->a = a;
    soe_cmp16(r, a, b);
    return diff < 0;
}

SOE_BIND(camera_frustum_cull_test, 0x909545, RTL)
{
    SOE_AT(0x9545);
    uint16_t y = DP16(r, DP_ACTOR_Y);
    if (signed_lt_cmp(r, y, ABS16(r, VIEWPORT_CULL_MIN_Y_ADDR))) {
        SOE_AT(0x955F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x954C);
    if (!signed_lt_cmp(r, y, ABS16(r, VIEWPORT_CULL_MAX_Y_ADDR))) {
        SOE_AT(0x955F);
        soe_carry(r, false);
        return;
    }

    SOE_AT(0x9551);
    uint16_t x = DP16(r, DP_ACTOR_X);
    if (signed_lt_cmp(r, x, ABS16(r, VIEWPORT_CULL_MIN_X_ADDR))) {
        SOE_AT(0x955F);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x9558);
    if (!signed_lt_cmp(r, x, ABS16(r, VIEWPORT_CULL_MAX_X_ADDR))) {
        SOE_AT(0x955F);
        soe_carry(r, false);
        return;
    }

    soe_carry(r, true);
}
