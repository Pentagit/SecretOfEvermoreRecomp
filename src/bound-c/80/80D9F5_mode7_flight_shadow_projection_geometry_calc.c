/*
 * $80:D9F5 mode7_flight_shadow_projection_geometry_calc, RTS, 16-bit A, 16-bit X and Y.
 * Builds indirect HDMA tables at $7F:D700..$7F:D70D and arms HDMA channels 6 & 7 for M7A/M7B ($211B) and M7C/M7D.
 *
 * Builds the indirect HDMA command tables in `$7F:D700..$7F:D70D` and arms HDMA Channels 6 and 7 to stream per-scanline
 * Mode 7 matrix coefficients (`M7A..M7D`) into `$211B..$211E` during split-screen Mode 7 flight.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(mode7_flight_shadow_projection_geometry_calc, 0x80D9F5, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xD9F5);
    caller_db = r->db;
    r->db = 0x7Fu;
    RAM8(0x1D700u) = 0xF0u;
    RAM16(0x1D701u) = 0xD000u;
    RAM8(0x1D703u) = 0xF0u;
    RAM16(0x1D704u) = 0xD1C0u;
    RAM8(0x1D706u) = 0u;
    RAM8(0x1D707u) = 0xF0u;
    RAM16(0x1D708u) = 0xD380u;
    RAM8(0x1D70Au) = 0xF0u;
    RAM16(0x1D70Bu) = 0xD540u;
    RAM8(0x1D70Du) = 0u;
    r->db = caller_db;
    soe_db_write8(r, 0x4360u, 0x43u);
    soe_db_write16(r, 0x4362u, 0xD700u);
    soe_db_write8(r, 0x4364u, 0x7Fu);
    soe_db_write8(r, 0x4361u, 0x1Bu);
    soe_db_write8(r, 0x4367u, 0x7Fu);
    soe_db_write8(r, 0x4370u, 0x43u);
    soe_db_write16(r, 0x4372u, 0xD707u);
    soe_db_write8(r, 0x4374u, 0x7Fu);
    soe_db_write8(r, 0x4371u, 0x1Du);
    soe_db_write8(r, 0x4377u, 0x7Fu);
    DP8(r, 0x72u) = 0xC0u;
    soe_set_a8(r, 0xC0u);
    r->x = 0xD707u;
    soe_nz8(r, SOE_A8(r));
}
