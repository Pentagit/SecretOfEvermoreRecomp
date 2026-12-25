/*
 * $8E:99D2 calc_equipped_armor_defense (knowledge entry of that name), RTL, 16-bit A, X, Y.
 *
 * Builds the Boy's weapon ring, whatever the name says: of the 13 weapons (X = $1A down to 2) every owned one goes into the
 * list $07A8, $07A4 counts them and $07A6 is the place of the one in his hand ($0ABA). A weapon is owned when its bit
 * ($C4:59C0) is set in its flag word (address in $C4:59A4). The list holds the ring's icon: $40 for weapon $1A, else the
 * word $1E bytes into its item record ($C4:3874 has the record's offset).
 * DP $12 = the weapon, $14 = the list's end in bytes.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   calc_equipped_armor_defense ($8E99D2) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  40 instructions (93 bytes)
 * - Compiled C ASM:   275 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   6.9x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      0f3ca57e8239c034
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

#define DP_WEAPON       0x12
#define DP_LIST_END     0x14
#define LAST_WEAPON     0x001Au
#define ICON_OF_LAST    0x0040u
#define FLAG_ADDRESSES  0xC459A4u
#define FLAG_BITS       0xC459C0u
#define ITEM_RECORDS    0xC43874u
#define ITEM_ICON       0xC4001Eu

SOE_DB_GATE(calc_equipped_armor_defense) { (void)r; return true; }       /* it sets DB = $7E itself */

SOE_BIND(calc_equipped_armor_defense, 0x8E99D2, RTL)
{
    uint8_t caller_db = r->db;

    SOE_AT(0x99D2);
    RAM16(RING_BOY_WEAPONS_COUNT_ADDR) = 0;
    RAM16(RING_BOY_WEAPONS_CURSOR_ADDR) = 0;
    DP16(r, DP_LIST_END) = 0;
    r->x = LAST_WEAPON;
    do {
        SOE_AT(0x99E6);
        r->y = ROM16(FLAG_ADDRESSES + r->x);
        r->a = ROM16(FLAG_BITS + r->x) & RAM16(r->y);
        if (r->a == 0) {
            SOE_AT(0x9A29);
        } else {
            SOE_AT(0x99F4);
            DP16(r, DP_WEAPON) = r->x;
            if (r->x == LAST_WEAPON) {
                SOE_AT(0x99FB);
                r->a = ICON_OF_LAST;
            } else {
                SOE_AT(0x9A05);
                r->x = ROM16(ITEM_RECORDS + r->x);
                r->a = ROM16(ITEM_ICON + r->x);
            }
            r->y = DP16(r, DP_LIST_END);
            RAM16(RING_BOY_WEAPONS_ITEMS_ADDR + r->y) = r->a;
            soe_cmp16(r, RAM16(EQUIPPED_WEAPON_ADDR), DP16(r, DP_WEAPON));
            if (r->p & SOE_Z) {
                SOE_AT(0x9A1A);
                r->a = RAM16(RING_BOY_WEAPONS_COUNT_ADDR);
                RAM16(RING_BOY_WEAPONS_CURSOR_ADDR) = r->a;
            } else {
                SOE_AT(0x9A20);
            }
            RAM16(RING_BOY_WEAPONS_COUNT_ADDR)++;
            DP16(r, DP_LIST_END) = (uint16_t)(DP16(r, DP_LIST_END) + 2u);
            r->x = DP16(r, DP_WEAPON);
        }
        r->x = (uint16_t)(r->x - 2u);
    } while (r->x != 0);
    SOE_AT(0x9A2D);
    soe_nz8(r, caller_db);                                  /* PLB */
}
