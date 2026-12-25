/*
 * $90:D7DD particle_emitter_timeline_step_and_palette_lerp, RTL, 16-bit A, 16-bit X and Y.
 * Steps particle emission scripts and interpolates color palette fading via hardware color lerp.
 *
 * Low confidence — Steps particle emission scripts and interpolates color palette fading via hardware color lerp.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void graphics_color_555_linear_blend_lerp_bind(soe_regs r);   /* $90:D2A6 */
void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_ENTRY_DB(particle_emitter_timeline_step_and_palette_lerp, 0x90D2A6, 0x8085FA)

SOE_BIND(particle_emitter_timeline_step_and_palette_lerp, 0x90D7DD, RTL)
{
    uint16_t saved_y;
    bool kept;

    SOE_AT(0xD7DD);
    r->y = 0x0051u;
    soe_nz16(r, r->y);
at_D7E0:
    SOE_AT_LOOP(0xD7E0, r);
    r->x = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->y);
    SOE_LOAD(0xD7E0, r->x);
    if (r->x == 0) {
        goto at_D807;
    }
    SOE_AT(0xD7E5);
    r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR, r->y);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        goto at_D7EA;
    }
at_D7FC:
    SOE_AT_LOOP(0xD7FC, r);
    saved_y = r->y;
    SOE_PUSH(0xD7FC, saved_y);
    soe_call_rts(0x900000u | LONG16(0x900000u | (0x0000u + r->x)), r);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR, saved_y)--;
    r->x = saved_y;
    r->y = saved_y;
    if (!(r->p & SOE_C)) {
        goto at_D807;
    }
at_D7EA:
    SOE_AT(0xD7EA);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->y), 4u);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->y) = r->a;
    r->x = r->a;
    SOE_LOAD(0xD7F4, r->x);
    r->a = LONG16(0x900002u + r->x);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR, r->y) = r->a;
    soe_nz16(r, r->a);
    goto at_D7FC;
at_D807:
    SOE_AT(0xD807);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->y, 0x001Bu);
    r->y = r->a;
    kept = r->p & SOE_C;
    soe_nz16(r, r->y);
    if (kept) {
        goto at_D7E0;
    }
    SOE_AT(0xD80F);
    soe_carry(r, false);
    r->a = soe_adc16(r, ABS16(r, PROJECTILE_CLUSTER_TRACKING_VELOCITY_ADDR), ABS16(r, PROJECTILE_CLUSTER_TRACKING_RATE_ADDR));
    if (!(r->p & SOE_N)) {
        goto at_D819;
    }
    SOE_AT(0xD818);
    r->a = r->d;
at_D819:
    SOE_AT(0xD819);
    if ((int16_t)(r->a - 0x0100u) < 0) {
        goto at_D821;
    }
    SOE_AT(0xD81E);
    r->a = 0x0100u;
at_D821:
    SOE_AT(0xD821);
    soe_cmp16(r, r->a, ABS16(r, PROJECTILE_CLUSTER_TRACKING_VELOCITY_ADDR));
    if (r->a == ABS16(r, PROJECTILE_CLUSTER_TRACKING_VELOCITY_ADDR)) {
        goto at_D857;
    }
    SOE_AT(0xD826);
    ABS16(r, PROJECTILE_CLUSTER_TRACKING_VELOCITY_ADDR) = r->a;
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x16u) = ABS16(r, PROJECTILE_CLUSTER_MASTER_ENTITY_ADDR);
    r->a = ABS16(r, PROJECTILE_CLUSTER_TRACKING_DIST_ADDR);
    DP16(r, 0x18u) = r->a;
    soe_nz16(r, r->a);
    graphics_color_555_linear_blend_lerp_bind(soe_pass(r));
    soe_cmp16(r, r->a, ABS16(r, PROJECTILE_CLUSTER_HEADING_ADDR));
    if (r->a == ABS16(r, PROJECTILE_CLUSTER_HEADING_ADDR)) {
        goto at_D857;
    }
    SOE_AT(0xD83E);
    ABS16(r, PROJECTILE_CLUSTER_HEADING_ADDR) = r->a;
    DP16(r, 0x26u) = 0x0F50u;
    DP16(r, 0x27u) = 0x000Fu;
    DP16(r, 0x2Eu) = 0x00BEu;
    r->a = 0x00BEu;
    r->x = 2u;
    soe_nz16(r, r->x);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
at_D857:
    SOE_AT(0xD857);
}
