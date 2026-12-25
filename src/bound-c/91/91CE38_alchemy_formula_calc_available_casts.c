/*
 * $91:CE38 alchemy_formula_calc_available_casts, RTL, 16-bit A, 16-bit X and Y.
 * Compute available formula cast count from ingredient inventory.
 *
 * Calculates the maximum usable cast count for an alchemy formula given the player's current ingredient inventory stock.
 * Performs two 16-bit hardware divisions via `$4204` / `$4206` on the SNES PPU math registers for each required
 * ingredient, and returns the minimum quotient $\min(Q_1, Q_2)$ in accumulator `A`. Used by ring menu rendering to
 * determine cast readiness. Full disassembly and clean C reconstruction: `docs/disassembly/combat/alchemy-xp-growth.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_BIND(alchemy_formula_calc_available_casts, 0x91CE38, RTL)
{
    SOE_AT(0xCE38);
    r->x = (uint16_t)(r->a << 1);
    SOE_LOAD(0xCE39, r->x);
    DP16(r, 0x04u) = ROM16(0xC46021u + r->x);
    r->a = ROM16(0xC4601Fu + r->x);
    DP16(r, 0x02u) = r->a;
    r->x = r->a & 0x00FFu;
    SOE_LOAD(0xCE49, r->x);
    soe_db_write8(r, WRDIVL, RAM8(ING_QTY_WAX_ADDR + r->x));
    soe_db_write8(r, 0x4205u, 0u);
    soe_db_write8(r, WRDIVB, DP8(r, 0x04u));
    soe_set_a8(r, DP8(r, 0x04u));
    SOE_AT(0xCE5F);
    SOE_AT(0xCE62);
    r->a = soe_db_read16(r, RDDIVL);
    DP16(r, 0x12u) = r->a;
    r->x = DP16(r, 0x03u) & 0x00FFu;
    SOE_LOAD(0xCE6D, r->x);
    soe_db_write8(r, WRDIVL, RAM8(ING_QTY_WAX_ADDR + r->x));
    soe_db_write8(r, 0x4205u, 0u);
    soe_db_write8(r, WRDIVB, DP8(r, 0x05u));
    soe_set_a8(r, DP8(r, 0x05u));
    SOE_AT(0xCE83);
    SOE_AT(0xCE86);
    r->a = soe_db_read16(r, RDDIVL);
    soe_cmp16(r, r->a, DP16(r, 0x12u));
    if ((int16_t)(r->a - DP16(r, 0x12u)) < 0) {
        SOE_AT(0xCE90);
        return;
    }
    SOE_AT(0xCE8E);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    SOE_AT(0xCE90);
}
