/*
 * $8C:BA48 ui_window_aspect_ratio_scaled_box_draw, RTL, 16-bit A, 16-bit X and Y.
 * Calculates scaled UI window aspect ratio bounds and coordinates using hardware math registers.
 *
 * Low confidence — Calculates scaled UI window aspect ratio bounds and coordinates using hardware math registers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(ui_window_aspect_ratio_scaled_box_draw, 0x9080D2, 0x9081BD)

SOE_BIND(ui_window_aspect_ratio_scaled_box_draw, 0x8CBA48, RTL)
{
    uint16_t io_value;
    uint16_t io_value_2;

    SOE_AT(0xBA48);
    soe_db_write16(r, WRDIVL, ABSI16(r, 0x0036u, r->x));
    soe_db_write8(r, WRDIVB, ABSI8(r, 0x002Eu, r->x));
    soe_set_a8(r, ABSI8(r, 0x002Eu, r->x));
    SOE_AT(0xBA5A);
    SOE_AT(0xBA5D);
    SOE_AT(0xBA5F);
    r->a = soe_db_read16(r, RDDIVL);
    DP16(r, 0x04u) = r->a;
    r->a = soe_db_read16(r, RDMPYL);
    soe_db_write16(r, WRMPYA, (uint16_t)((r->a << 8 | r->a >> 8) | ABSI16(r, 0x0032u, r->x)));
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0016u, r->x) << 3), io_value);
    DP16(r, 0x02u) = (uint16_t)(r->a + ABSI16(r, 0x000Au, r->x) + (r->p & SOE_C));
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x04u) << 8 | DP16(r, 0x04u) >> 8) | ABSI16(r, 0x0034u, r->x)));
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(ABSI16(r, 0x0014u, r->x) << 3), ABSI16(r, 0x000Cu, r->x));
    io_value_2 = soe_db_read16(r, RDMPYL);
    r->a = soe_adc16(r, r->a, io_value_2);
    DP16(r, 0x04u) = r->a;
    DP16(r, 0x06u) = 0x0036u;
    r->a = 0x0036u;
    r->y = 0x0868u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x9080D2u, r);   /* entity_anim_frame_advance_step */
    r->x = 0x0868u;
    soe_nz16(r, r->x);
    soe_call_rtl(0x9081BDu, r);   /* anim_record_draw_sprite_to_oam */
}
