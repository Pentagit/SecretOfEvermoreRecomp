/*
 * $80:C0B5 scene_transition_decompress_pattern_data, RTS, 16-bit A, 16-bit X and Y.
 * Decompress room pattern graphics to WRAM during transition.
 *
 * Decompresses room pattern/tile graphics during scene transitions. Configures source address `$C5:1800` into
 * `<$36..$38>` and target WRAM buffer `$7F:0000` into `<$3A..$3C>`, then invokes
 * `decompression_dispatcher_reads_sub_flag` (`$8C:988D`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(scene_transition_decompress_pattern_data, 0x8C988D)

SOE_BIND(scene_transition_decompress_pattern_data, 0x80C0B5, RTS)
{
    SOE_AT(0xC0B5);
    DP16(r, 0x36u) = 0x1800u;
    DP16(r, 0x38u) = 0x00C5u;
    DP16(r, 0x3Au) = 0u;
    DP16(r, 0x3Cu) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
}
