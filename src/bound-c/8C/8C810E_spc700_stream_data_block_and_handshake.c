/*
 * $8C:810E spc700_stream_data_block_and_handshake, RTS, 16-bit A, 16-bit X and Y.
 * Streams sound sample data blocks and sequences to the SPC700 audio coprocessor with protocol handshakes.
 *
 * Low confidence — Streams sound sample data blocks and sequences to the SPC700 audio coprocessor with protocol
 * handshakes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define APUIO0      0x2140u
#define APUIO1      0x2141u
#define APUIO2      0x2142u

SOE_BIND(spc700_stream_data_block_and_handshake, 0x8C810E, RTS)
{
    uint8_t saved_p;
    uint16_t saved_y;
    uint16_t io_value;
    uint8_t saved_a;
    uint8_t io_value_2;
    uint8_t io_value_5;
    uint8_t io_value_8;
    uint8_t kept;

    SOE_AT(0x810E);
    saved_p = r->p;
    SOE_PUSH(0x810E, saved_p);
    r->p |= SOE_M;
    r->y = ABS16(r, APU_IPC_MUTEX_LOCK_ADDR);
    ABS8(r, APU_IPC_MUTEX_LOCK_ADDR) = 0u;
    saved_y = r->y;
    SOE_PUSH(0x8119, saved_y);
    DP8(r, 0x9Cu) = 0u;
    DP8(r, 0x9Du) = 0u;
    DP8(r, 0x9Eu) = SOE_A8(r);
    r->p &= (uint8_t)~SOE_M;
    r->a = 0xBBAAu;
    r->y = r->x;
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0x8126, r);
        io_value = soe_db_read16(r, APUIO0);
        soe_cmp16(r, r->a, io_value);
    } while (r->a != io_value);
    SOE_AT(0x812B);
    r->p |= SOE_M;
    soe_set_a8(r, 0xCCu);
    soe_nz8(r, SOE_A8(r));
at_8157:
    for (;;) {
        SOE_AT_LOOP(0x8157, r);
        saved_a = SOE_A8(r);
        SOE_PUSH(0x8157, saved_a);
        r->p &= (uint8_t)~SOE_M;
        r->x = LONG16(SOE_DPPTR(r, 0x9Cu) + r->y);
        r->y += 2u;
        r->a = LONG16(SOE_DPPTR(r, 0x9Cu) + r->y);
        soe_db_write16(r, APUIO2, r->a);
        r->p |= SOE_M;
        soe_carry(r, r->x >= 1u);
        soe_set_a8(r, soe_rol8(r, 0u));
        soe_db_write8(r, APUIO1, SOE_A8(r));
        soe_set_a8(r, soe_adc8(r, SOE_A8(r), 0x7Fu));
        soe_db_write8(r, APUIO0, saved_a);
        soe_set_a8(r, saved_a);
        r->y += 2u;
        soe_cmp16(r, r->x, 1u);
        if (r->x < 1u) {
            break;
        }
        do {
            SOE_AT_LOOP(0x817C, r);
            io_value_2 = soe_db_read8(r, APUIO0);
            soe_cmp8(r, SOE_A8(r), io_value_2);
        } while (SOE_A8(r) != io_value_2);
        SOE_AT(0x8181);
        if (!(r->p & SOE_V)) {
            break;
        }
        SOE_AT(0x8131);
        soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x9Cu) + r->y));
        r->a = (uint16_t)(r->a << 8 | r->a >> 8);
        soe_set_a8(r, 0u);
        r->y++;
        soe_nz8(r, SOE_A8(r));
        for (;;) {
            SOE_AT_LOOP(0x8144, r);
            r->p &= (uint8_t)~SOE_M;
            soe_db_write16(r, APUIO0, r->a);
            r->p |= SOE_M;
            r->x--;
            soe_nz16(r, r->x);
            if (r->x == 0) {
                break;
            }
            SOE_AT(0x8139);
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x9Cu) + r->y));
            r->y++;
            kept = (uint8_t)(r->a >> 8);
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_nz8(r, kept);
            do {
                SOE_AT_LOOP(0x813E, r);
                io_value_8 = soe_db_read8(r, APUIO0);
                soe_cmp8(r, SOE_A8(r), io_value_8);
            } while (SOE_A8(r) != io_value_8);
            SOE_AT(0x8143);
            soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
            soe_nz8(r, SOE_A8(r));
        }
        do {
            SOE_AT_LOOP(0x814E, r);
            io_value_5 = soe_db_read8(r, APUIO0);
            soe_cmp8(r, SOE_A8(r), io_value_5);
        } while (SOE_A8(r) != io_value_5);
        for (;;) {
            SOE_AT_LOOP(0x8153, r);
            soe_set_a8(r, soe_adc8(r, SOE_A8(r), 3u));
            if (!(r->p & SOE_Z)) {
                goto at_8157;
            }
        }
    }
    SOE_AT(0x8183);
    DP8(r, 0x9Fu) = 1u;
    ABS16(r, APU_IPC_MUTEX_LOCK_ADDR) = saved_y;
    r->p = saved_p;
    soe_set_a8(r, 1u);
    r->y = saved_y;
}
