/*
 * $8C:CD33 string_resolve_and_decompress, RTL, 16-bit A, 16-bit X and Y.
 * Script VM string key resolution, buffer allocation, and decompression dispatcher.
 *
 * Resolves a 16-bit script string key into a 24-bit far text pointer via the ROM string key table at `$91:D000` (key =
 * byte offset, 3 per string). Previously believed: the table is at `$91:F24A`. If the string is uncompressed, calculates
 * the ROM far pointer directly. If compressed (bit 15 set), allocates an 80-byte chunk in the cyclic 640-byte text
 * buffer at `$7F:DC1E` via cursor `$7E:3BBF`, dispatches the DTE/MTE decompression engine at `$8C:CD84`, and returns the
 * resulting WRAM pointer in DP `$22:$24`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/dialogue-text-decoder.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(string_resolve_and_decompress, 0x8CCD33, RTL)
{
    uint16_t before;
    uint16_t saved_y;

    SOE_AT(0xCD33);
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x28u) = 0x0091u;
    DP16(r, 0x22u) = LONG16(SOE_DPPTR(r, 0x26u) + 0xD000u) & 0x7FFFu;
    r->a = LONG16(SOE_DPPTR(r, 0x26u) + 0xD001u);
    before = r->a;
    r->y = 0xD001u;
    r->a = (uint16_t)(before << 1);
    if ((before & 0x8000u) != 0) {
        SOE_AT(0xCD55);
        DP16(r, 0x24u) = (uint16_t)((r->a >> 8) + 0x00C0u);
        r->a = (uint16_t)(RAM16(DIALOGUE_RING_CURSOR_ADDR) + 0x0050u);
        if (r->a == 0x0280u) {
            SOE_AT(0xCD6C);
            r->a = r->d;
        }
        SOE_AT(0xCD6D);
        RAM16(DIALOGUE_RING_CURSOR_ADDR) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0xDC1Eu);
        saved_y = r->a;
        SOE_PUSH(0xCD76, saved_y);
        r->y = r->a;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CCD84u, r);   /* dialogue_text_dte_mte_decoder */
        DP16(r, 0x22u) = saved_y;
        DP16(r, 0x24u) = 0x007Fu;
        r->a = 0x007Fu;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xCD4A);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a >> 8, 0x00C0u);
    DP16(r, 0x24u) = r->a;
}
