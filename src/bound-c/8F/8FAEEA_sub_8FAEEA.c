/**
 * Routine: $8F:AEEA (sub_8FAEEA)
 * Bank: $8F (ROM Offset: $0FAEEA)
 * Calling convention: RTL
 */

#include "soe.h"
#include "soe_dp.h"

void collision_step_success_commit_bind(soe_regs r);   /* $8F:AF0E */
void entity_set_position_with_z_bind(soe_regs r);   /* $8F:C2E4 */

#define MOVEMENT_OK_OR_STOPPED_BIT 0x0001u
#define MOVEMENT_APPLIED_BIT       0x0002u


static inline uint16_t decode_step_offset(uint16_t raw, uint16_t dp_base) {
    uint16_t swapped_or = (uint16_t)(((raw >> 8) | (raw << 8)) | raw);
    uint16_t dec = (uint16_t)(swapped_or - 1u);
    return (dec & 0x8000u) ? dec : dp_base;
}

/* The BMI after DEC A in decode_step_offset is taken (the step is kept). */
static inline bool step_kept(uint16_t raw) {
    return ((uint16_t)((uint16_t)(((raw >> 8) | (raw << 8)) | raw) - 1u) & 0x8000u) != 0u;
}

/**
 * Advances candidate entity coordinates in DP $46/$48 from $1A/$1C and checks
 * terrain passability via $8F:AF48. On success, sets flag bit $0002 and commits
 * position via $8F:C2E4; on collision, sets bit $0001.
 */
SOE_ENTRY_DB(sub_8FAEEA, 0x8FAF48, 0x8FAF0E, 0x8FC2E4)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FAEEA, 0x8FAEEA, RTL)
{
    SOE_AT(0xAEEA);
    r->a = (uint16_t)(((DP16(r, 0x1Au) << 8 | DP16(r, 0x1Au) >> 8) | DP16(r, 0x1Au)) - 1u);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xAEF2);
        r->a = r->d;
    }
    SOE_AT(0xAEF3);
    DP16(r, 0x46u) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->y) + 1u);
    r->a = (uint16_t)(((DP16(r, 0x1Cu) << 8 | DP16(r, 0x1Cu) >> 8) | DP16(r, 0x1Cu)) - 1u);
    if ((int16_t)r->a >= 0) {
        SOE_AT(0xAF01);
        r->a = r->d;
    }
    SOE_AT(0xAF02);
    soe_carry(r, true);
    r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Cu, r->y));
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8FAF48u, r);   /* probe_metatile_collision */
    if (r->p & SOE_C) {
        SOE_AT(0xAEDE);
        r->a = ABSI16(r, 0x0012u, r->y) | 2u;
        ABSI16(r, 0x0012u, r->y) = r->a;
        soe_nz16(r, r->a);
        entity_set_position_with_z_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xAF0E);
    collision_step_success_commit_bind(soe_pass(r));
}
