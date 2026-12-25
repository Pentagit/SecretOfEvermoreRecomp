/*
 * $8F:B31E — entity_collision_slot_deactivate_and_detach (RTL)
 * $8F:DF41 — entity_wake_up_and_resume_ai (RTL)
 */

#include "soe.h"
#include "soe_ram.h"

void waypoint_node_release_bind(soe_regs r);   /* $8F:9916 */
void entity_go_to_sleep_bind(soe_regs r);   /* $8F:C514 */

static void deactivate_and_detach_impl(soe_regs r)
{
    SOE_AT(0xB31E);
    uint8_t old_db = r->db;
    r->db = 0x7Eu;

    r->y = DP16(r, 0x4C);
    r->x = RAM16((uint16_t)(r->y + 0x006Cu));
    if ((r->x & 0x8000u) == 0) {
        soe_call_rtl(0x8F9916u, r);
        RAM16((uint16_t)(r->y + 0x006Cu)) = r->a;
    } else {
        SOE_AT(0xB332);
    }

    if ((RAM16((uint16_t)(r->y + 0x0010u)) & 0x0100u) != 0) {
        soe_call_rts(0x8FC514u, r);
    } else {
        SOE_AT(0xB33D);
    }

    RAM16(0x1072u) = (uint16_t)(RAM16(0x1072u) - 1u);
    RAM16(0x1074u) = (uint16_t)(RAM16(0x1074u) - 1u);

    RAM16((uint16_t)(r->y + 0x0010u)) = 0;
    RAM16((uint16_t)(r->y + 0x0012u)) = 0;
    RAM16((uint16_t)(r->y + 0x0014u)) = 0;
    RAM16((uint16_t)(r->y + 0x0016u)) = 0;
    RAM16((uint16_t)(r->y + 0x0024u)) = 0;
    RAM16((uint16_t)(r->y + 0x0080u)) = 0;
    RAM16((uint16_t)(r->y + 0x0036u)) = 0;
    RAM16((uint16_t)(r->y + 0x0038u)) = 0;
    RAM16((uint16_t)(r->y + 0x002Au)) = 0;

    uint16_t target = DP16(r, 0x4C);
    r->x = 0x3D83u;
    r->y = RAM16(0x3DE1u);
    while (r->y != target) {
        SOE_AT(0xB367);
        r->x = r->y;
        r->y = RAM16((uint16_t)(r->x + 0x005Eu));
    }
    r->p |= SOE_C;
    RAM16((uint16_t)(r->x + 0x005Eu)) = RAM16((uint16_t)(r->y + 0x005Eu));

    r->x = 0x3D85u;
    r->y = RAM16(0x3DE3u);
    while (r->y != 0) {
        SOE_AT(0xB37D);
        r->x = r->y;
        r->y = RAM16((uint16_t)(r->x + 0x005Eu));
    }
    SOE_AT(0xB383);
    RAM16((uint16_t)(r->x + 0x005Eu)) = target;
    r->x = target;
    RAM16((uint16_t)(r->x + 0x005Eu)) = 0;
    r->a = target;
    soe_nz16(r, target);
    r->db = old_db;
}

SOE_OWN_DB(entity_collision_slot_deactivate_and_detach)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_collision_slot_deactivate_and_detach, 0x8FB31E, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xB31E);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = DP16(r, 0x4Cu);
    r->x = RAM16(0x006Cu + r->y);
    soe_nz16(r, r->x);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0xB32B);
        waypoint_node_release_bind(soe_pass(r));
        RAM16(0x006Cu + r->y) = r->a;
    }
    SOE_AT(0xB332);
    r->a = RAM16(0x0010u + r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 0x0100u);
    if ((r->a & 0x0100u) != 0) {
        SOE_AT(0xB33A);
        entity_go_to_sleep_bind(soe_pass(r));
    }
    SOE_AT(0xB33D);
    RAM16(ROOM_SPAWNED_ENTITY_COUNT_ADDR)--;
    RAM16(ROOM_CUMULATIVE_SPAWN_COUNT_ADDR)--;
    RAM16(0x0010u + r->y) = r->d;
    RAM16(0x0012u + r->y) = r->d;
    RAM16(0x0014u + r->y) = r->d;
    RAM16(0x0016u + r->y) = r->d;
    RAM16(0x0024u + r->y) = r->d;
    RAM16(0x0080u + r->y) = r->d;
    RAM16(0x0036u + r->y) = r->d;
    RAM16(0x0038u + r->y) = r->d;
    RAM16(0x002Au + r->y) = r->d;
    r->a = r->d;
    r->x = 0x3D83u;
    r->y = RAM16(ACTIVE_COMPANION_HEAD_ADDR);
    soe_nz16(r, r->y);
    for (;;) {
        SOE_AT_LOOP(0xB36B, r);
        soe_cmp16(r, r->y, DP16(r, 0x4Cu));
        if (r->y == DP16(r, 0x4Cu)) {
            break;
        }
        SOE_AT(0xB367);
        r->x = r->y;
        r->y = RAM16(0x005Eu + r->y);
        soe_nz16(r, r->y);
    }
    SOE_AT(0xB36F);
    r->a = RAM16(0x005Eu + r->y);
    RAM16(0x005Eu + r->x) = r->a;
    r->x = 0x3D85u;
    r->y = RAM16(ENTITY_RECORD_FREE_HEAD_ADDR);
    soe_nz16(r, r->y);
    if (r->y != 0) {
        do {
            SOE_AT_LOOP(0xB37D, r);
            r->x = r->y;
            r->y = RAM16(0x005Eu + r->y);
            soe_nz16(r, r->y);
        } while (r->y != 0);
    }
    SOE_AT(0xB383);
    r->a = DP16(r, 0x4Cu);
    RAM16(0x005Eu + r->x) = r->a;
    RAM16(0x005Eu + r->a) = 0u;
    r->db = caller_db;
    r->x = r->a;
    soe_nz8(r, caller_db);
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(entity_wake_up_and_resume_ai, 0x8FDF41, RTL)
{
    SOE_AT(0xDF41);
    r->y = DP16(r, 0x4Cu);
    r->x = ABSI16(r, 0x008Cu, r->y);
    ABSI16(r, 0x0008u, r->x) = 0u;
    ABSI16(r, 0x000Cu, r->x)++;
    soe_nz16(r, ABSI16(r, 0x000Cu, r->x));
    entity_collision_slot_deactivate_and_detach_bind(soe_pass(r));
}
