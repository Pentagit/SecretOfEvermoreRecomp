/*
 * $80:84F0 irq_handler_body, RTS, 16-bit A, 16-bit X and Y.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts.
 */
#include "soe.h"
#include "soe_ram.h"

#define TIMEUP      0x4211u

SOE_OWN_DB(irq_handler_body)

SOE_BIND(irq_handler_body, 0x8084F0, RTS)
{
    SOE_AT(0x84F0);
    r->db = 0x80u;
    soe_set_a8(r, soe_io_read8(TIMEUP));
    soe_nz8(r, SOE_A8(r));
    r->p |= SOE_M;
    soe_call_rtl(0x8084FFu, r);   /* the jump through RAM: the ROM code goes on there */
}
