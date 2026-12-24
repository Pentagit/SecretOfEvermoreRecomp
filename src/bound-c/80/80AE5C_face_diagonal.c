/*
 * $80:AE5C face_diagonal, RTL, 16-bit A, 16-bit X and Y.
 * Diagonal direction code from two signed components.
 *
 * Returns a diagonal direction code from the signs of DP $02 and DP $04. For arguments mapped directly to those
 * registers, the outputs are (+,+) -> $06, (+,-) -> $0A, (-,+) -> $0E, and (-,-) -> $02. Compass labels are not asserted
 * here. The host C reconstruction is in `reconstructed-c/80/8080AE5C_face_diagonal.c`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(face_diagonal, 0x80AE5C, RTL)
{
    SOE_AT(0xAE5C);
    if ((int16_t)DP16(r, 0x02u) >= 0) {
        SOE_AT(0xAE6C);
        if ((int16_t)DP16(r, 0x04u) >= 0) {
            SOE_AT(0xAE74);
            r->a = 6u;
            soe_nz16(r, r->a);
            return;
        }
        SOE_AT(0xAE70);
        r->a = 2u;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xAE60);
    if ((int16_t)DP16(r, 0x04u) >= 0) {
        SOE_AT(0xAE68);
        r->a = 0x000Au;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xAE64);
    r->a = 0x000Eu;
    soe_nz16(r, r->a);
}
