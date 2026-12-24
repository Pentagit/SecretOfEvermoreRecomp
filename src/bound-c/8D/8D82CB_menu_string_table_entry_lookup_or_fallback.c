/*
 * $8D:82CB menu_string_table_entry_lookup_or_fallback, RTL, 16-bit A, 16-bit X and Y.
 * Menu string table lookup with empty string fallback.
 *
 * Decompresses and retrieves a localized menu string from string table `$47`. Decodes the string descriptor via
 * `$8C:B81D`: if the resolved string pointer at `[$22]` is empty (first byte 0), invokes fallback handler `$8C:BB72`,
 * reads fallback index `$03DB`, and retries. Dispatches valid string to menu display handler `$80:B173`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(menu_string_table_entry_lookup_or_fallback, 0x8CB81D, 0x8CBB72, 0x80B173)

SOE_BIND(menu_string_table_entry_lookup_or_fallback, 0x8D82CB, RTL)
{
    SOE_AT(0x82CB);
    r->a = 0x0047u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x82CE, r);
        r->x = 0x03A5u;
        r->y = 0x0379u;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CB81Du, r);   /* dialogue_choice_joypad_cursor_loop */
        r->a = LONG16(SOE_DPPTR(r, 0x22u)) & 0x00FFu;
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0x82EA);
            soe_call_rtl(0x80B173u, r);   /* check_name_profanity */
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x82E1);
        soe_call_rtl(0x8CBB72u, r);   /* screen_mosaic_pixelate_transition */
        r->a = ABS16(r, WINDOW_SUBGRID_2_ADDR + 0x0Au);
        soe_nz16(r, r->a);
    }
}
