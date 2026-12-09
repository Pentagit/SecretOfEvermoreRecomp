/*
 * $8F:DDBB dog_foraging_ingredient_node_spawn_dice_roll (knowledge/routines/dog_foraging_ingredient_node_spawn_dice_roll.md),
 * RTL, 16-bit A, X, Y, DB $7E (its caller, entity_physics_and_gravity_tick, sets it).
 *
 * Scans the room's spawn points, 10 a frame, and spawns at most one entity from them. The points are 16-byte records
 * from $5DC3 up to $6183; the cursor $0EBE goes round them. $6185 counts the frames of a lap; when the cursor wraps,
 * the lap's frames move to $6183 and every point's timer is charged with them as it is reached. A point (X):
 *   +$00 what the spawn call gets in DP $02, +$02 / +$04 x and y, +$06 the spawn flags (bit 8 dropped, to DP $08),
 *   +$08 the timer, +$0A the base delay (word, its two bytes go to the mode-7 multiplier), +$0C spawns left,
 *   +$0E a word the new entity keeps at +$40.
 * A point spawns when it has spawns left, its timer has run out, the room has room ($1070 < $1076 and the
 * spawn count $1074 below $2435), and it is near the screen but not on it: within -$30..$12F of the camera
 * (DP $59, $5B) on both axes, outside -$10..$10F on one. Then: spawns left - 1, the timer = ((random & $7F) x base >> 8)
 * x 4 + base + C, halved, and $8F:B094 creates the entity (DP $02, $08, $46, $48), which gets +$8C = the point and
 * +$40 = the point's +$0E. "Ranges" are the asm's N tests of CMP, not signed compares: kept as they are.
 *
 * Leaves 16-bit A, X, Y. Without a spawn: A = 0 (the pass counter), Z set. With one: A = the point's +$0E, X = the new
 * entity, Y = the point. DP $48 = the last dy tested (or the spawn's y).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   dog_foraging_ingredient_node_spawn_dice_roll ($8FDDBB) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  92 instructions (221 bytes)
 * - Compiled C ASM:   1126 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   12.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      7fe9f4d7f4f8e73a
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void random_number_generator_bind(soe_regs r);

#define SPAWN_POINTS_FIRST     0x5DC3u
#define SPAWN_POINTS_END       0x6183u   /* CMP #$6183: one past the last point (where $6183 itself lives) */
#define SPAWN_POINT_SIZE       0x0010u
#define SPAWN_POINTS_PER_FRAME 0x000Au
#define ROOM_SPAWN_CAP_ADDR    0x2435u   /* compared with the spawn count $1074 (its knowledge name says light level) */

#define POINT_PARAM_OFF   0x00u
#define POINT_X_OFF       0x02u
#define POINT_Y_OFF       0x04u
#define POINT_FLAGS_OFF   0x06u
#define POINT_TIMER_OFF   0x08u
#define POINT_DELAY_OFF   0x0Au
#define POINT_LEFT_OFF    0x0Cu
#define POINT_TAG_OFF     0x0Eu

#define ENTITY_RECORD_SPAWN_TAG_OFF   0x40u
#define ENTITY_RECORD_SPAWN_POINT_OFF 0x8Cu

#define DP_CAMERA_X 0x59
#define DP_CAMERA_Y 0x5B

#define M7_MULTIPLICAND 0x00211Bu   /* written twice: low, high byte */
#define M7_MULTIPLIER   0x00211Cu
#define M7_PRODUCT_MID  0x002135u   /* product bits 8-23 */

SOE_BIND(dog_foraging_ingredient_node_spawn_dice_roll, 0x8FDDBB, RTL)
{
    uint16_t passes = SPAWN_POINTS_PER_FRAME, x, a, dx, dy, product;
    uint8_t rnd;

    SOE_AT(0xDDBB);
    ABS16(r, SPAWN_SCAN_COUNTER_ADDR) = (uint16_t)(ABS16(r, SPAWN_SCAN_COUNTER_ADDR) + 1u);
    for (;;) {
        SOE_AT(0xDDC1);
        SOE_PUSH(0xDDC1, passes);
        soe_carry(r, false);
        a = soe_adc16(r, ABS16(r, SPAWN_RING_HEAD_PTR_ADDR), SPAWN_POINT_SIZE);
        soe_cmp16(r, a, SPAWN_POINTS_END);
        if (!(r->p & SOE_C)) {
            SOE_AT(0xDDDA);
        } else {
            ABS16(r, SPAWN_CYCLE_FRAMES_ADDR) = ABS16(r, SPAWN_SCAN_COUNTER_ADDR);
            ABS16(r, SPAWN_SCAN_COUNTER_ADDR) = 0;
            a = SPAWN_POINTS_FIRST;
        }
        ABS16(r, SPAWN_RING_HEAD_PTR_ADDR) = a;
        x = a;
        r->x = x;

        /* the point's tests. Every failed test goes to $DE3B (next point), the off-screen ones to $DE43 (spawn); a
         * test that passes is marked on its fall-through, since a later branch shares the target. */
        a = ABSI16(r, POINT_LEFT_OFF, x);
        soe_nz16(r, a);
        if (a == 0) { SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDDE3);
        a = ABSI16(r, POINT_TIMER_OFF, x);
        soe_nz16(r, a);
        if (a == 0) {
            SOE_AT(0xDDF4);
        } else {
            soe_carry(r, true);
            a = soe_sbc16(r, a, ABS16(r, SPAWN_CYCLE_FRAMES_ADDR));
            ABSI16(r, POINT_TIMER_OFF, x) = a;
            if (!(a & 0x8000)) { SOE_AT(0xDE3B); goto next_point; }
            SOE_AT(0xDDF1);
            ABSI16(r, POINT_TIMER_OFF, x) = 0;
        }
        a = ABS16(r, ENTITY_BATCH_TARGET_CAPACITY_ADDR);
        soe_cmp16(r, a, ABS16(r, ENTITY_BATCH_PROCESS_LIMIT_ADDR));
        if (r->p & SOE_C) { r->a = a; SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDDFC);
        a = ABS16(r, ROOM_CUMULATIVE_SPAWN_COUNT_ADDR);
        soe_cmp16(r, a, ABS16(r, ROOM_SPAWN_CAP_ADDR));
        if (!(r->p & SOE_N)) { r->a = a; SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDE04);
        soe_carry(r, true);
        dx = soe_sbc16(r, ABSI16(r, POINT_X_OFF, x), DP16(r, DP_CAMERA_X));
        r->a = dx;
        soe_cmp16(r, dx, 0xFFD0);
        if (r->p & SOE_N) { SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDE0F);
        soe_cmp16(r, dx, 0x0130);
        if (!(r->p & SOE_N)) { SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDE14);
        r->y = dx;                                           /* TAY */
        soe_carry(r, true);
        dy = soe_sbc16(r, ABSI16(r, POINT_Y_OFF, x), DP16(r, DP_CAMERA_Y));
        r->a = dy;
        soe_cmp16(r, dy, 0xFFD0);
        if (r->p & SOE_N) { SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDE20);
        soe_cmp16(r, dy, 0x0130);
        if (!(r->p & SOE_N)) { SOE_AT(0xDE3B); goto next_point; }
        SOE_AT(0xDE25);
        DP16(r, 0x48) = dy;
        soe_cmp16(r, dy, 0xFFF0);
        if (r->p & SOE_N) { SOE_AT(0xDE43); break; }
        SOE_AT(0xDE2C);
        soe_cmp16(r, dy, 0x0110);
        if (!(r->p & SOE_N)) { SOE_AT(0xDE43); break; }
        SOE_AT(0xDE31);
        soe_cmp16(r, dx, 0xFFF0);                            /* CPY */
        if (r->p & SOE_N) { SOE_AT(0xDE43); break; }
        SOE_AT(0xDE36);
        soe_cmp16(r, dx, 0x0110);
        if (!(r->p & SOE_N)) { SOE_AT(0xDE43); break; }
        /* on screen: falls into $DE3B */
    next_point:
        passes = (uint16_t)(passes - 1u);                    /* PLA; DEC A */
        r->a = passes;
        soe_nz16(r, passes);
        if (passes == 0) {
            SOE_AT(0xDE42);
            return;
        }
    }

    /* $DE43: the spawn (the pass counter is dropped) */
    a = (uint16_t)(ABSI16(r, POINT_LEFT_OFF, x) - 1u);
    ABSI16(r, POINT_LEFT_OFF, x) = a;
    soe_nz16(r, a);
    r->a = passes;
    random_number_generator_bind(r);
    r->p |= SOE_M;
    rnd = (uint8_t)(SOE_A8(r) & 0x7F);
    soe_set_a8(r, rnd);
    soe_nz8(r, rnd);
    soe_io_write8(M7_MULTIPLIER, rnd);
    soe_io_write8(M7_MULTIPLICAND, ABSI8(r, POINT_DELAY_OFF, x));
    a = ABSI8(r, POINT_DELAY_OFF + 1u, x);
    soe_set_a8(r, (uint8_t)a);
    soe_io_write8(M7_MULTIPLICAND, (uint8_t)a);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    product = soe_io_read16(M7_PRODUCT_MID);
    soe_carry(r, (product & 0x4000) != 0);                   /* the second ASL's carry */
    a = (uint16_t)(product << 2);
    a = soe_adc16(r, a, ABSI16(r, POINT_DELAY_OFF, x));
    soe_carry(r, (a & 1) != 0);                              /* LSR */
    a = (uint16_t)(a >> 1);
    soe_nz16(r, a);
    ABSI16(r, POINT_TIMER_OFF, x) = a;

    DP16(r, 0x02) = ABSI16(r, POINT_PARAM_OFF, x);
    DP16(r, 0x08) = (uint16_t)(ABSI16(r, POINT_FLAGS_OFF, x) & 0xFEFF);
    DP16(r, 0x46) = ABSI16(r, POINT_X_OFF, x);
    a = ABSI16(r, POINT_Y_OFF, x);
    DP16(r, 0x48) = a;
    r->a = a;
    soe_nz16(r, a);
    SOE_PUSH(0xDE87, x);                                     /* PHX of the point */
    soe_call_rtl(0x8FB094u, r);                              /* creates the entity: X = it */
    {
        uint16_t point = x, entity = r->x;
        ABSI16(r, ENTITY_RECORD_SPAWN_POINT_OFF, entity) = point;   /* PLA; STA $008C,x */
        r->y = point;                                        /* TAY */
        a = ABSI16(r, POINT_TAG_OFF, point);
        ABSI16(r, ENTITY_RECORD_SPAWN_TAG_OFF, entity) = a;
        r->a = a;
        soe_nz16(r, a);
    }
}
