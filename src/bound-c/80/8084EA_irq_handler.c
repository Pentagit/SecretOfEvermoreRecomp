/*
 * $80:84EA irq_handler, RTS, 8-bit A, 8-bit X and Y.
 * IRQ handler.
 *
 * IRQ vector trampoline and dispatcher. The current hook is `$80:858B` (a bare `RTL`), installed with bank `$80` by
 * `$80:8507`. The dispatcher acknowledges `$4211`, preserves DB/A/X/Y around the indirect hook, and returns with `RTI`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(irq_handler, 0x8084EA, RTS)
{
    SOE_AT(0x84EA);
    SOE_AT(0x84EE);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
    soe_call_rts(0x8084F0u, r);   /* irq_handler_body */
}
