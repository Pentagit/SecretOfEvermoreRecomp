/*
 * $8C:98B1 method_0x00_raw_copy, RTL, 16-bit A, 16-bit X and Y.
 * Decompression Method 0x00: uncompressed raw block memory copy.
 *
 * Decompression Method `0x00`: handles uncompressed assets by reading the 16-bit length word and performing a raw block
 * memory transfer from source ROM to destination RAM. Full disassembly and clean C reconstruction:
 * `docs/disassembly/engine-core/lzss-decompression.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(method_0x00_raw_copy, 0x8C98B1, RTL)
{
    SOE_AT(0x98B1);
    soe_carry(r, false);
    r->x = (uint16_t)(r->a + 1u) >> 1;
    r->a = soe_adc16(r, r->y, DP16(r, 0x36u));
    DP16(r, 0x36u) = r->a;
    r->y = 0u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0x98BD, r);
        r->a = LONG16(SOE_DPPTR(r, 0x36u) + r->y);
        LONG16(SOE_DPPTR(r, 0x3Au) + r->y) = r->a;
        r->x--;
        r->y += 2u;
        soe_nz16(r, r->x);
    } while (r->x != 0);
    SOE_AT(0x98C6);
}
