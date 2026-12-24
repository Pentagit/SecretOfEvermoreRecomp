/*
 * $8C:B05F dialogue_window_pointer_tail_vram_upload, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue balloon pointer tail VRAM tile upload.
 *
 * Streams speech bubble directional arrow / pointer tail tile graphics into VRAM to visually connect dialogue text
 * windows to the speaking character.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(dialogue_window_pointer_tail_vram_upload, 0x8CB068)

SOE_BIND(dialogue_window_pointer_tail_vram_upload, 0x8CB05F, RTL)
{
    SOE_AT(0xB05F);
    r->a = ABSI16(r, 0x002Au, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 1u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB068);
        soe_call_rtl(0x8CB068u, r);   /* dialogue_window_text_pattern_vram_stream */
        return;
    }
    SOE_AT(0xB067);
}
