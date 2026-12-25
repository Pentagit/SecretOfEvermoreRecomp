/*
 * $90:8AA7 alchemy_vfx_stream_particle_descriptor, RTS, 8-bit A, 16-bit X and Y.
 * Stream 8-byte particle descriptor from bytecode to particle generator.
 *
 * Streams an 8-byte particle descriptor from bytecode script `[<$5D]` into parameters `<$02..$0A>`, invokes particle
 * generator `func_90D408` (`$90:D408`), and advances script pointer `<$5D` by 8 bytes.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_vfx_stream_particle_descriptor, 0x908AA7, RTS)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0x8AA7);
    saved_y = r->y;
    saved_a = DP16(r, 0x0Au);
    SOE_PUSH(0x8AAC, saved_a);
    DP16(r, 0x02u) = LONG16(SOE_DPPTR(r, 0x5Du) + 0u);
    DP16(r, 0x04u) = 0x0090u;
    DP16(r, 0x06u) = LONG16(SOE_DPPTR(r, 0x5Du) + 2u);
    DP16(r, 0x08u) = LONG16(SOE_DPPTR(r, 0x5Du) + 4u);
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + 6u);
    DP16(r, 0x0Au) = r->a;
    r->y = 8u;
    soe_nz16(r, r->y);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x90D408u, r);   /* fog_particle_emitter_config */
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 8u);
    SOE_AT(0x8AD7);
    DP16(r, 0x5Du) = r->a;
    DP16(r, 0x0Au) = saved_a;
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
