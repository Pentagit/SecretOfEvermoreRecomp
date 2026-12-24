/*
 * $80:8552 snes_set_timer_irq_scanline_and_vector, RTL, 16-bit A, 16-bit X and Y.
 * SNES PPU H/V-Timer IRQ position and vector configurator.
 *
 * Configures the SNES hardware PPU horizontal/vertical timer interrupt (H/V-Timer IRQ). Disables interrupts, stores
 * custom IRQ handler vector `X`/`A` into WRAM pointers `$012B` and `$012D`, programs target beam horizontal position
 * from low byte of `Y` into `$4209` (`HTIMEL`) / `$010A`, programs target vertical scanline from high byte of `Y` into
 * `$4207` (`VTIMEL`) / `$0108`, and enables timer IRQ, VBlank NMI, and joypad auto-read by writing `$B1` to `$4200`
 * (`NMITIMEN`) and `$0E6B`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define HTIMEL      0x4207u
#define NMITIMEN    0x4200u
#define VTIMEL      0x4209u

SOE_BIND(snes_set_timer_irq_scanline_and_vector, 0x808552, RTL)
{
    uint8_t saved_p;

    SOE_AT(0x8552);
    saved_p = r->p;
    SOE_PUSH(0x8554, saved_p);
    r->p |= SOE_I;
    ABS16(r, IRQ_USER_HOOK_FAR_PTR_ADDR + 2u) = r->a;
    ABS16(r, IRQ_USER_HOOK_FAR_PTR_ADDR) = r->x;
    r->a = r->y & 0x00FFu;
    ABS16(r, PPU_SHADOW_VTIMEL_ADDR) = r->a;
    soe_db_write16(r, VTIMEL, r->a);
    r->a = r->y >> 8;
    ABS16(r, PPU_SHADOW_HTIMEL_ADDR) = r->a;
    soe_db_write16(r, HTIMEL, r->a);
    soe_db_write8(r, NMITIMEN, 0xB1u);
    ABS8(r, NMITIMEN_MIRROR_ADDR) = 0xB1u;
    soe_set_a8(r, 0xB1u);
    r->p = saved_p;
}
