/*
 * $80:DBB3 mode7_flight_speed_and_altitude_throttle_update (knowledge entry of that name), RTS, 16-bit A, X, Y.
 *
 * Places the Mode 7 map under the vehicle. No throttle here: the routine sets the background's scroll ($010E, $0110) and
 * the centre of the rotation ($14A0, $14A2) from the vehicle's position $14AC, $14AE. The map is shown at half size, so an
 * odd position is half a map pixel off. That half pixel would make the ground jitter while the map is turned, so it is
 * put back in screen space: a vector whose length is one half (one odd axis) or the diagonal of a half (both), turned by
 * the heading DP $BB and divided by the scale of the vehicle's height (table $80:F893, by $14BA).
 *   - DP $0A = the length, 256 for one axis, 362 (256 * sqrt 2) for both, 0 for none. The sine is not multiplied by it:
 *     for 362 the code takes 11/8 of the sine (4 + 1, doubled, + 1, over 8) and mends the sign that LSR loses.
 *   - The division is the hardware's, unsigned: the amount is divided and the sign (the carry, kept through it) put back.
 *   - DP $06 = the x part (the sine a quarter turn back), DP $02 = the y part.
 *
 * SOE_FUZZ_WRAM(0x14AC, 4)
 * SOE_FUZZ_WRAM(0x14BA, 1)
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   mode7_flight_speed_and_altitude_throttle_update ($80DBB3) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  148 instructions (302 bytes)
 * - Compiled C ASM:   349 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   2.4x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      191da899fdec0c8e
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_Y_PART      0x02         /* first the table's byte offset of the angle */
#define DP_X_PART      0x06
#define DP_LENGTH      0x0A
#define DP_HEADING     0xBB

#define ONE_AXIS       0x0100u
#define BOTH_AXES      0x016Au
#define EIGHTH_TURN    0x0020u
#define QUARTER_TURN   0x0040u
#define SINE_TABLE     0x8088A3u    /* signed words, 256 a turn, 256 = 1.0 */
#define HEIGHT_SCALE   0xF893u      /* DB:$F893, a byte per height $14BA */
#define SIGN_AFTER_LSR 0x1000u      /* bit 15 of 11 x sine after three LSR */

#define REG_WRDIVL 0x004204u
#define REG_WRDIVB 0x004206u
#define REG_RDDIVL 0x004214u

/** LSR; CLC; ADC #offset: a position on the half-size map plus an offset. */
static uint16_t half_plus(soe_regs r, uint16_t position_addr, uint16_t offset)
{
    uint16_t half = (uint16_t)(ABS16(r, position_addr) >> 1);

    soe_carry(r, false);
    return soe_adc16(r, half, offset);
}

/**
 * @brief One part of the lost half pixel: sine x length / scale, signed.
 * @param offset the angle's byte offset in the sine table (0..$1FE).
 * @param y_part the second copy of this code ($DC57, the y part), not the first ($DC04).
 * @return the part; Y = the length and X = the height when there is something to turn.
 */
static uint16_t turned_half_pixel(soe_regs r, uint16_t offset, bool y_part)
{
    uint16_t length = DP16(r, DP_LENGTH), sine, part;
    bool negative;

    r->x = offset;
    if (length == 0) {
        if (y_part) SOE_AT(0xDCA6); else SOE_AT(0xDC53);
        return 0;
    }
    if (y_part) SOE_AT(0xDC5B); else SOE_AT(0xDC08);
    r->y = length;
    sine = ROM16(SINE_TABLE + offset);
    part = sine;
    if (length == ONE_AXIS) {
        if (y_part) SOE_AT(0xDC7D); else SOE_AT(0xDC2A);
    } else {
        if (y_part) SOE_AT(0xDC65); else SOE_AT(0xDC12);
        part = (uint16_t)((uint16_t)((uint16_t)(sine << 2) + sine) << 1);
        part = (uint16_t)((uint16_t)(part + sine) >> 3);
        if (part & SIGN_AFTER_LSR) {
            if (y_part) SOE_AT(0xDC7A); else SOE_AT(0xDC27);
            part |= 0xE000;
        } else {
            if (y_part) SOE_AT(0xDC7D); else SOE_AT(0xDC2A);
        }
    }
    negative = (part & 0x8000) != 0;
    if (negative) {
        if (y_part) SOE_AT(0xDC83); else SOE_AT(0xDC30);
        part = (uint16_t)((part - 1u) ^ 0xFFFFu);
    } else {
        if (y_part) SOE_AT(0xDC88); else SOE_AT(0xDC35);
    }
    soe_io_write16(REG_WRDIVL, part);
    r->x = ABS16(r, MODE7_SCENE_TRANSITION_STEP_ADDR);
    soe_io_write8(REG_WRDIVB, ABSI8(r, HEIGHT_SCALE, r->x));
    part = soe_io_read16(REG_RDDIVL);
    if (negative) {
        if (y_part) SOE_AT(0xDCA2); else SOE_AT(0xDC4F);
        part = (uint16_t)((part - 1u) ^ 0xFFFFu);
    } else {
        if (y_part) SOE_AT(0xDCA6); else SOE_AT(0xDC53);
    }
    return part;
}

SOE_BIND(mode7_flight_speed_and_altitude_throttle_update, 0x80DBB3, RTS)
{
    uint16_t angle;
    bool odd_x, odd_y;

    SOE_AT(0xDBB3);
    odd_y = (ABS16(r, MODE7_CAMERA_WORLD_Y_ADDR) & 1) != 0;
    if (odd_y) SOE_AT(0xDBB9); else SOE_AT(0xDBD8);
    odd_x = (ABS16(r, MODE7_CAMERA_WORLD_X_ADDR) & 1) != 0;
    angle = DP16(r, DP_HEADING);
    if (odd_y && odd_x) {
        SOE_AT(0xDBBF);
        DP16(r, DP_LENGTH) = BOTH_AXES;
        angle = (uint16_t)(angle - EIGHTH_TURN) & 0x00FF;
    } else if (odd_y) {
        SOE_AT(0xDBCF);
        DP16(r, DP_LENGTH) = ONE_AXIS;
    } else if (odd_x) {
        SOE_AT(0xDBDE);
        DP16(r, DP_LENGTH) = ONE_AXIS;
        angle = (uint16_t)(angle - QUARTER_TURN) & 0x00FF;
    } else {
        SOE_AT(0xDBEE);
        DP16(r, DP_LENGTH) = 0;
    }
    SOE_AT(0xDBF7);
    angle = (uint16_t)(angle << 1);
    DP16(r, DP_Y_PART) = angle;
    angle = (uint16_t)(angle - 2u * QUARTER_TURN) & 0x01FF;
    DP16(r, DP_X_PART) = angle;
    DP16(r, DP_X_PART) = turned_half_pixel(r, angle, false);
    DP16(r, DP_Y_PART) = turned_half_pixel(r, DP16(r, DP_Y_PART), true);

    ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) =
        (uint16_t)(half_plus(r, MODE7_CAMERA_WORLD_Y_ADDR, 0x0080) + DP16(r, DP_Y_PART)) & 0x03FF;
    ABS16(r, MODE7_CENTER_Y_ADDR) = half_plus(r, MODE7_CAMERA_WORLD_Y_ADDR, 0x00E0);
    ABS16(r, PPU_SHADOW_BG1HOFS_ADDR) =
        (uint16_t)(half_plus(r, MODE7_CAMERA_WORLD_X_ADDR, 0x0000) - DP16(r, DP_X_PART)) & 0x03FF;
    r->a = half_plus(r, MODE7_CAMERA_WORLD_X_ADDR, 0x0080);
    ABS16(r, MODE7_CENTER_X_ADDR) = r->a;
}
