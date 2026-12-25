/*
 * $8F:A458 companion_dog_pathfinding_elevation_step_solver, RTL, 8-bit A, 16-bit X and Y.
 * Companion dog pathfinding and terrain elevation traversal solver.
 *
 * Companion dog AI pathfinding solver for terrain elevation and cliff boundaries. Tests adjacent collision cells,
 * projects slope shearing vectors, and computes distances along player breadcrumbs.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8FA468_bind(soe_regs r);   /* $8F:A468 */
void sub_8FA47F_bind(soe_regs r);   /* $8F:A47F */
void sub_8FA471_bind(soe_regs r);   /* $8F:A471 */
void sub_8FA476_bind(soe_regs r);   /* $8F:A476 */
void sub_8FA463_bind(soe_regs r);   /* $8F:A463 */

SOE_BIND(companion_dog_pathfinding_elevation_step_solver, 0x8FA458, RTL)
{
    uint8_t kept;

    SOE_AT(0xA458);
    kept = (uint8_t)r->a;
    r->a = r->d;
    soe_set_a8(r, kept);
    r->x = r->a;
    SOE_LOAD(0xA45B, r->x);
    soe_set_a8(r, DP8(r, 0x67u));
    soe_nz8(r, SOE_A8(r));
    switch (r->x) {
    case 0u: goto at_A463;
    case 2u: goto at_A461;
    case 4u: goto at_A476;
    case 6u: goto at_A46F;
    case 8u: goto at_A471;
    case 0x000Au: goto at_A47A;
    case 0x000Cu: goto at_A47D;
    case 0x000Eu: goto at_A468;
    default: break;
    }
    soe_call_rtl(0x8F0000u | LONG16(0x8F0000u | (0xA4B9u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A468:
    sub_8FA468_bind(soe_pass(r));
    return;
at_A47A:
    SOE_AT(0xA47A);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
    DP8(r, 0x67u) = SOE_A8(r);
at_A47D:
    SOE_AT(0xA47D);
    DP8(r, 0x66u)--;
    soe_nz8(r, DP8(r, 0x66u));
    sub_8FA47F_bind(soe_pass(r));
    return;
at_A471:
    sub_8FA471_bind(soe_pass(r));
    return;
at_A46F:
    SOE_AT(0xA46F);
    DP8(r, 0x66u)++;
    soe_nz8(r, DP8(r, 0x66u));
    sub_8FA471_bind(soe_pass(r));
    return;
at_A476:
    sub_8FA476_bind(soe_pass(r));
    return;
at_A461:
    SOE_AT(0xA461);
    DP8(r, 0x66u)++;
    soe_nz8(r, DP8(r, 0x66u));
    sub_8FA463_bind(soe_pass(r));
    return;
at_A463:
    sub_8FA463_bind(soe_pass(r));
}
