/*
 * $8C:819E spc700_stream_block_bytes, RTS, 8-bit A, 16-bit X and Y.
 * Byte-level synchronous transfer loop and port echo handshake for SPC700 data blocks.
 *
 * Low-level synchronous byte transfer loop for SPC700 block uploads. Transmits each byte by packing an 8-bit counter
 * into port `$2140` and the payload byte into port `$2141` using a single 16-bit write (`STA $2140`), waits for the
 * SPC700 to echo the counter back on port `$2140`, handles 32KB bank boundary rollover (`$8000`), and spaces successive
 * blocks by adding 4 to the counter. Full disassembly and clean C reconstruction:
 * `docs/disassembly/audio/spc-block-uploader.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define APUIO0      0x2140u

SOE_BIND(spc700_stream_block_bytes, 0x8C819E, RTS)
{
    uint8_t io_value;
    uint8_t io_value_4;
    uint8_t kept;

    SOE_AT(0x819E);
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x9Cu) + r->y));
    r->y++;
    if (r->y == 0) {
        SOE_AT(0x81A3);
        DP8(r, 0x9Eu)++;
        r->y = 0x8000u;
    }
    SOE_AT(0x81A8);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
    soe_set_a8(r, 0u);
    soe_nz8(r, SOE_A8(r));
    for (;;) {
        SOE_AT_LOOP(0x81BF, r);
        r->p &= (uint8_t)~SOE_M;
        soe_db_write16(r, APUIO0, r->a);
        r->p |= SOE_M;
        do {
            SOE_AT_LOOP(0x81C6, r);
            io_value = soe_db_read8(r, APUIO0);
            soe_cmp8(r, SOE_A8(r), io_value);
        } while (SOE_A8(r) != io_value);
        SOE_AT(0x81CB);
        r->x--;
        soe_nz16(r, r->x);
        if (r->x == 0) {
            break;
        }
        SOE_AT(0x81AD);
        r->a = (uint16_t)(r->a << 8 | r->a >> 8);
        soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x9Cu) + r->y));
        r->y++;
        if (r->y == 0) {
            SOE_AT(0x81B3);
            DP8(r, 0x9Eu)++;
            r->y = 0x8000u;
        }
        SOE_AT(0x81B8);
        kept = (uint8_t)(r->a >> 8);
        r->a = (uint16_t)(r->a << 8 | r->a >> 8);
        soe_nz8(r, kept);
        do {
            SOE_AT_LOOP(0x81B9, r);
            io_value_4 = soe_db_read8(r, APUIO0);
            soe_cmp8(r, SOE_A8(r), io_value_4);
        } while (SOE_A8(r) != io_value_4);
        SOE_AT(0x81BE);
        soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
        soe_nz8(r, SOE_A8(r));
    }
    do {
        SOE_AT_LOOP(0x81CE, r);
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, SOE_A8(r), 4u));
    } while (r->p & SOE_Z);
    SOE_AT(0x81D3);
}
