/*
 * $8C:DA2F move_entity_by_tile_delta, RTS, 16-bit A, 16-bit X and Y.
 * Move an entity by expression offsets.
 *
 * Handler of script opcode 0x6D. Evaluates entity, dx, dy; scales offsets by 16 and adds them with 16-bit semantics to
 * entity coordinates `+$1A`/`+$1C`; then enters shared `$8C:DAA6` logic to skip dead non-player entities or schedule
 * pathfinding via `$8F:AA82`. Returns carry set. Host-side model: `docs/disassembly/script-vm/opcode-6d-walk-by.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void script_face_target_or_jitter_bind(soe_regs r);   /* $8C:DAA6 */

SOE_ENTRY_DB(move_entity_by_tile_delta, 0x8CEA43, 0x8CDAA6)

SOE_BIND(move_entity_by_tile_delta, 0x8CDA2F, RTS)
{
    uint16_t saved_a;
    bool kept;

    SOE_AT(0xDA2F);
    DP16(r, 0x12u) = 0u;
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    kept = ((r->a << 3) & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 4);
    saved_a = r->a;
    SOE_PUSH(0xDA3D, saved_a);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = (uint16_t)(r->a << 4);
    DP16(r, 0x46u) = saved_a;
    r->y = DP16(r, 0x4Cu);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x46u));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x48u));
    DP16(r, 0x48u) = r->a;
    script_face_target_or_jitter_bind(soe_pass(r));
}
