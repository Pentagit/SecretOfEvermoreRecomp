/*
 * $8E:9A2F ring_bazooka_ammo_build, RTL, 16-bit A, 16-bit X and Y.
 * Build the bazooka ammo ring.
 *
 * Fills `RING_BAZOOKA_AMMO`: Thunder Ball, Particle Bomb, Cryo-Blast for each ammo held; the cursor on the selected ammo
 * (`$2349`/2).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(ring_bazooka_ammo_build)

SOE_BIND(ring_bazooka_ammo_build, 0x8E9A2F, RTL)
{
    uint8_t caller_db;

    SOE_AT(0x9A2F);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR) = 0u;
    r->x = 0u;
    if ((RAM16(AMMO_THUNDER_BALL_ADDR) & 0x00FFu) != 0) {
        SOE_AT(0x9A43);
        RAM16(RING_BAZOOKA_AMMO_ITEMS_ADDR + r->x) = 0x0042u;
        RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR)++;
        r->x += 2u;
    }
    SOE_AT(0x9A4E);
    if ((RAM16(AMMO_PARTICLE_BOMB_ADDR) & 0x00FFu) != 0) {
        SOE_AT(0x9A56);
        RAM16(RING_BAZOOKA_AMMO_ITEMS_ADDR + r->x) = 0x0044u;
        RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR)++;
        r->x += 2u;
    }
    SOE_AT(0x9A61);
    if ((RAM16(AMMO_CRYO_BLAST_ADDR) & 0x00FFu) != 0) {
        SOE_AT(0x9A69);
        RAM16(RING_BAZOOKA_AMMO_ITEMS_ADDR + r->x) = 0x0046u;
        RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR)++;
        r->x += 2u;
    }
    SOE_AT(0x9A74);
    r->a = (RAM16(AMMO_SELECTED_TYPE_ADDR) & 0x00FFu) >> 1;
    soe_cmp16(r, r->a, RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR));
    if ((int16_t)(r->a - RAM16(RING_BAZOOKA_AMMO_COUNT_ADDR)) < 0) {
        SOE_AT(0x9A81);
        RAM16(RING_BAZOOKA_AMMO_CURSOR_ADDR) = r->a;
        r->db = caller_db;
        soe_nz8(r, caller_db);
        return;
    }
    SOE_AT(0x9A80);
    r->a = r->d;
    SOE_AT(0x9A81);
    RAM16(RING_BAZOOKA_AMMO_CURSOR_ADDR) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
