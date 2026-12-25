/*
 * $80:823A nmi_handler, RTS, 8-bit A, 8-bit X and Y.
 * NMI handler, entered through a JML stub in bank $00.
 *
 * Vectors always point into bank `$00`, so the NMI enters at `$00:823A`. That address holds only a 4-byte `JML $80:823E`
 * into the FastROM copy, where the handler body runs: VRAM/CGRAM queue uploads, PPU register copies and `INC $0100`, all
 * described in the WRAM entries that link here.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(nmi_handler, 0x80823A, RTS)
{
    SOE_AT(0x823A);
    SOE_AT(0x823E);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_call_rts(0x808240u, r);   /* nmi_handler_body */
}
