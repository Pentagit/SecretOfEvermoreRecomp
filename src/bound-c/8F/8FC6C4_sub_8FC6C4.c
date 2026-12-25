/*
 * $8F:C6C4 sub_8FC6C4, RTS, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:C6C4.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(sub_8FC6C4, 0x8FC6C4, RTS)
{
    SOE_AT(0xC6C4);
}
