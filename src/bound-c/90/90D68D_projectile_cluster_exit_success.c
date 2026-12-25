/*
 * $90:D68D projectile_cluster_exit_success, RTS, 16-bit A, 16-bit X and Y.
 * Projectile cluster operation success exit stub.
 *
 * Bare success exit for projectile cluster operations (`CLC; RTS`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(projectile_cluster_exit_success, 0x90D68D, RTS)
{
    SOE_AT(0xD68D);
    soe_carry(r, false);
}
