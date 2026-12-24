/*
 * $8F:C8DE spell_script_payload_unpack, RTL, 16-bit A, 16-bit X and Y.
 * Unpack dynamic bytecode spell payload into hit segment descriptor slot.
 *
 * Unpacks dynamic spell bytecode instructions from DP `[$5D]` into projectile hit segment descriptors, configuring depth
 * parameters, target entity bitmasks, and OAM sprite slices. Full disassembly and clean C reconstruction:
 * `docs/disassembly/combat/spell-collision.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(spell_script_payload_unpack, 0x8FC8DE, RTL)
{
    SOE_AT(0xC8DE);
    DP16(r, 0x12u) = r->x;
    soe_carry(r, false);
    r->a = soe_adc16(r, LONG16(SOE_DPPTR(r, 0x5Du)) & 0x00FFu, DP16(r, 0x12u));
    SOE_AT(0xC8EC);
    r->y = (uint16_t)(DP16(r, 0x5Du) + 1u);
    DP16(r, 0x5Du) = 0u;
    ABSI16(r, 0x0003u, r->a) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    r->y++;
    ABSI16(r, 0x0004u, r->a) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    r->y += 2u;
    r->x = r->a;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
    ABSI16(r, 0x000Cu, r->x) = r->a;
    r->y += 2u;
    SOE_AT(0xC902);
    DP16(r, 0x5Du) = r->y;
    soe_nz16(r, r->y);
}
