/*
 * $90:9E93 camera_viewport_overworld_scroll_and_clamp (knowledge/routines/camera_viewport_overworld_scroll_and_clamp.md),
 * RTL, 16-bit A, X, Y. Runs on through $90:9F21 camera_smooth_tracking_filter_and_screen_bounds to its PLB; RTL.
 *
 * The field camera's frame, with DB = $7E (the caller's restored at the end). DP $BF / $C1 = where the camera wants to be
 * (top-left, pixels), DP $12 / $14 = where it was:
 *   1. the target: a scripted position ($242B / $242D, when $242B is not negative) goes straight to the filter;
 *      otherwise the camera actor ($0F42) and a second one ($143A), when set, each pull the target into their dead zone
 *      ($90:9FC9, A = the actor's x, Y = its y); a room with header flag bit 14 ($0F84) keeps the target's top at most
 *      $0617 - $60; then the target is held inside the room's camera box: left $23E9 .. right $23ED - $100, top $23EB ..
 *      bottom $23EF - $E0 (a 256 x 224 screen);
 *   2. ($9F21) the speed: $242F in 1/16 pixel, its fraction carried in $0F38; DP $16 = the whole pixels this frame;
 *      each axis moves from the old position towards the target by at most DP $16 a frame (a move of exactly DP $16 + 1
 *      or more is cut; the asm's DEC before the CMP);
 *   3. the scroll: DP $59 / $5B = the position + the shake (DP $C5 / $C7), at least D (TDC, 0 in the field) and at most
 *      the room's last scroll ($08F6 / $08F8); the screen rectangle $2401..$2407 = x, x + $100, y, y + $E0.
 * Comparisons are the asm's N tests of CMP, kept as they are.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   camera_viewport_overworld_scroll_and_clamp ($909E93) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  146 instructions (310 bytes)
 * - Compiled C ASM:   1320 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.0x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      efe02c74735cd196
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void camera_deadzone_window_filter_bind(soe_regs r);   /* $90:9FC9: pull the target into an actor's dead zone */

#define SCREEN_WIDTH            0x0100u
#define SCREEN_HEIGHT           0x00E0u
#define FLIGHT_HORIZON_FLAG     0x4000u   /* $0F84 */
#define FLIGHT_HORIZON_MARGIN   0x0060u
#define SPEED_FRACTION_MASK     0x000Fu
#define SPEED_WHOLE_MASK        0xFFF0u

#define DP_OLD_X        0x12
#define DP_OLD_Y        0x14
#define DP_STEP         0x16
#define DP_SCROLL_X     0x59
#define DP_SCROLL_Y     0x5B
#define DP_TARGET_X     0xBF
#define DP_TARGET_Y     0xC1
#define DP_SHAKE_X      0xC5
#define DP_SHAKE_Y      0xC7

#define ENTITY_X_OFF    0x1Au
#define ENTITY_Y_OFF    0x1Cu

static uint16_t load(soe_regs r, uint16_t v)
{
    r->a = v;
    soe_nz16(r, v);
    return v;
}

/** CMP: true when N is set (the asm's BMI). */
static bool below(soe_regs r, uint16_t a, uint16_t m)
{
    soe_cmp16(r, a, m);
    return (r->p & SOE_N) != 0;
}

/** LDX actor; BEQ skip; LDA +$1A,x; LDY +$1C,x; JSR $9FC9. Returns whether the actor was set. */
static bool load_actor(soe_regs r, uint16_t pointer_addr)
{
    uint16_t actor = ABS16(r, pointer_addr);

    r->x = actor;
    soe_nz16(r, actor);
    if (actor == 0) return false;
    r->a = ABSI16(r, ENTITY_X_OFF, actor);
    r->y = ABSI16(r, ENTITY_Y_OFF, actor);
    soe_nz16(r, r->y);
    return true;
}

SOE_BIND(camera_viewport_overworld_scroll_and_clamp, 0x909E93, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t a, step;

    SOE_AT(0x9E93);
    r->db = 0x7E;                                            /* PHB; PEA $7E7E; PLB; PLB */
    DP16(r, DP_OLD_X) = load(r, DP16(r, DP_TARGET_X));
    DP16(r, DP_OLD_Y) = load(r, DP16(r, DP_TARGET_Y));

    /* 1. the target */
    a = load(r, ABS16(r, CAMERA_SCRIPTED_TARGET_X_ADDR));
    if (!(a & 0x8000)) {
        SOE_AT(0x9EA6);
        DP16(r, DP_TARGET_X) = a;
        DP16(r, DP_TARGET_Y) = load(r, ABS16(r, CAMERA_SCRIPTED_TARGET_Y_ADDR));
        goto filter;                                         /* JMP $9F21 */
    }
    SOE_AT(0x9EB0);
    if (load_actor(r, CAMERA_TARGET_ACTOR_PTR_ADDR)) {
        SOE_AT(0x9EB5);
        camera_deadzone_window_filter_bind(r);
    } else {
        SOE_AT(0x9EBE);
    }
    if (load_actor(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR)) {
        SOE_AT(0x9EC3);
        camera_deadzone_window_filter_bind(r);
    } else {
        SOE_AT(0x9ECC);
    }
    a = load(r, ABS16(r, MAP_HEADER_FLAGS_ADDR));
    soe_bit_imm(r, a, FLIGHT_HORIZON_FLAG);
    if (!(a & FLIGHT_HORIZON_FLAG)) {
        SOE_AT(0x9EE1);
    } else {
        SOE_AT(0x9ED4);
        soe_carry(r, true);
        a = soe_sbc16(r, ABS16(r, RING_MENU_ORIGIN_Y_ADDR), FLIGHT_HORIZON_MARGIN);
        r->a = a;
        if (!below(r, a, DP16(r, DP_TARGET_Y))) {
            SOE_AT(0x9EE1);
        } else {
            SOE_AT(0x9EDF);
            DP16(r, DP_TARGET_Y) = a;
        }
    }

    /* the room's camera box: x */
    a = load(r, DP16(r, DP_TARGET_X));
    if (below(r, a, ABS16(r, CAMERA_ROOM_BOUND_LEFT_ADDR))) {
        SOE_AT(0x9EE8);
        DP16(r, DP_TARGET_X) = load(r, ABS16(r, CAMERA_ROOM_BOUND_LEFT_ADDR));
        /* BRA $9F01 */
    } else {
        SOE_AT(0x9EEF);
        soe_carry(r, false);
        a = soe_adc16(r, a, SCREEN_WIDTH);
        r->a = a;
        if (below(r, a, ABS16(r, CAMERA_ROOM_BOUND_RIGHT_ADDR))) {
            SOE_AT(0x9F01);
        } else {
            SOE_AT(0x9EF8);
            soe_carry(r, true);
            a = soe_sbc16(r, ABS16(r, CAMERA_ROOM_BOUND_RIGHT_ADDR), SCREEN_WIDTH);
            r->a = a;
            DP16(r, DP_TARGET_X) = a;
        }
    }
    /* y */
    a = load(r, DP16(r, DP_TARGET_Y));
    if (below(r, a, ABS16(r, CAMERA_ROOM_BOUND_TOP_ADDR))) {
        SOE_AT(0x9F08);
        DP16(r, DP_TARGET_Y) = load(r, ABS16(r, CAMERA_ROOM_BOUND_TOP_ADDR));
        /* BRA $9F21 */
    } else {
        SOE_AT(0x9F0F);
        soe_carry(r, false);
        a = soe_adc16(r, a, SCREEN_HEIGHT);
        r->a = a;
        if (below(r, a, ABS16(r, CAMERA_ROOM_BOUND_BOTTOM_ADDR))) {
            SOE_AT(0x9F21);
        } else {
            SOE_AT(0x9F18);
            soe_carry(r, true);
            a = soe_sbc16(r, ABS16(r, CAMERA_ROOM_BOUND_BOTTOM_ADDR), SCREEN_HEIGHT);
            r->a = a;
            DP16(r, DP_TARGET_Y) = a;
        }
    }

filter:
    /* 2. ($9F21) the speed this frame */
    a = (uint16_t)(ABS16(r, CAMERA_PAN_VELOCITY_ADDR) >> 4);
    DP16(r, DP_STEP) = a;
    a = (uint16_t)(ABS16(r, CAMERA_PAN_VELOCITY_ADDR) & SPEED_FRACTION_MASK);
    soe_carry(r, false);
    a = soe_adc16(r, a, ABS16(r, CAMERA_SUBPIXEL_ACC_ADDR));
    r->a = a;
    soe_bit_imm(r, a, SPEED_WHOLE_MASK);
    if (!(a & SPEED_WHOLE_MASK)) {
        SOE_AT(0x9F3E);
    } else {
        SOE_AT(0x9F39);
        DP16(r, DP_STEP) = (uint16_t)(DP16(r, DP_STEP) + 1u);
        a = (uint16_t)(a & SPEED_FRACTION_MASK);
        r->a = a;
        soe_nz16(r, a);
    }
    ABS16(r, CAMERA_SUBPIXEL_ACC_ADDR) = a;
    step = DP16(r, DP_STEP);

    /* x: at most `step` from the old position */
    soe_carry(r, true);
    a = soe_sbc16(r, DP16(r, DP_TARGET_X), DP16(r, DP_OLD_X));
    r->a = a;
    if (a == 0) {
        SOE_AT(0x9F66);
    } else if (!(a & 0x8000)) {
        SOE_AT(0x9F4A);
        a = (uint16_t)(a - 1u);                              /* DEC A */
        r->a = a;
        if (below(r, a, step)) {
            SOE_AT(0x9F66);
        } else {
            SOE_AT(0x9F4F);
            soe_carry(r, false);
            a = soe_adc16(r, DP16(r, DP_OLD_X), step);
            r->a = a;
            DP16(r, DP_TARGET_X) = a;
        }
    } else {
        SOE_AT(0x9F58);
        a = (uint16_t)(a ^ 0xFFFF);
        r->a = a;
        if (below(r, a, step)) {
            SOE_AT(0x9F66);
        } else {
            SOE_AT(0x9F5F);
            soe_carry(r, true);
            a = soe_sbc16(r, DP16(r, DP_OLD_X), step);
            r->a = a;
            DP16(r, DP_TARGET_X) = a;
        }
    }
    /* y */
    soe_carry(r, true);
    a = soe_sbc16(r, DP16(r, DP_TARGET_Y), DP16(r, DP_OLD_Y));
    r->a = a;
    if (a == 0) {
        SOE_AT(0x9F8B);
    } else if (!(a & 0x8000)) {
        SOE_AT(0x9F6F);
        a = (uint16_t)(a - 1u);
        r->a = a;
        if (below(r, a, step)) {
            SOE_AT(0x9F8B);
        } else {
            SOE_AT(0x9F74);
            soe_carry(r, false);
            a = soe_adc16(r, DP16(r, DP_OLD_Y), step);
            r->a = a;
            DP16(r, DP_TARGET_Y) = a;
        }
    } else {
        SOE_AT(0x9F7D);
        a = (uint16_t)(a ^ 0xFFFF);
        r->a = a;
        if (below(r, a, step)) {
            SOE_AT(0x9F8B);
        } else {
            SOE_AT(0x9F84);
            soe_carry(r, true);
            a = soe_sbc16(r, DP16(r, DP_OLD_Y), step);
            r->a = a;
            DP16(r, DP_TARGET_Y) = a;
        }
    }

    /* 3. the scroll, with the shake, inside 0 .. the room's last scroll */
    soe_carry(r, false);
    a = soe_adc16(r, DP16(r, DP_TARGET_X), DP16(r, DP_SHAKE_X));
    r->a = a;
    if (!(a & 0x8000)) {
        SOE_AT(0x9F93);
    } else {
        SOE_AT(0x9F92);
        a = load(r, r->d);                                   /* TDC */
    }
    if (below(r, a, ABS16(r, CAMERA_MAX_ROOM_X_ADDR))) {
        SOE_AT(0x9F9B);
    } else {
        SOE_AT(0x9F98);
        a = load(r, ABS16(r, CAMERA_MAX_ROOM_X_ADDR));
    }
    DP16(r, DP_SCROLL_X) = a;
    soe_carry(r, false);
    a = soe_adc16(r, DP16(r, DP_TARGET_Y), DP16(r, DP_SHAKE_Y));
    r->a = a;
    if (!(a & 0x8000)) {
        SOE_AT(0x9FA5);
    } else {
        SOE_AT(0x9FA4);
        a = load(r, r->d);
    }
    if (below(r, a, ABS16(r, CAMERA_MAX_ROOM_Y_ADDR))) {
        SOE_AT(0x9FAD);
    } else {
        SOE_AT(0x9FAA);
        a = load(r, ABS16(r, CAMERA_MAX_ROOM_Y_ADDR));
    }
    DP16(r, DP_SCROLL_Y) = a;

    /* the screen rectangle */
    a = load(r, DP16(r, DP_TARGET_X));
    ABS16(r, VIEWPORT_LEFT_X_ADDR) = a;
    soe_carry(r, false);
    ABS16(r, VIEWPORT_RIGHT_X_ADDR) = soe_adc16(r, a, SCREEN_WIDTH);
    a = load(r, DP16(r, DP_TARGET_Y));
    ABS16(r, VIEWPORT_TOP_Y_ADDR) = a;
    soe_carry(r, false);
    a = soe_adc16(r, a, SCREEN_HEIGHT);
    r->a = a;
    ABS16(r, VIEWPORT_BOTTOM_Y_ADDR) = a;

    r->db = caller_db;                                       /* PLB */
    soe_nz8(r, caller_db);
}
