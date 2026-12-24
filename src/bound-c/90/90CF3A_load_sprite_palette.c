/*
 * $90:CF3A — load_sprite_palette (RTL)
 */

#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */

SOE_OWN_DB(load_sprite_palette)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(load_sprite_palette, 0x90CF3A, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_x;
    bool kept;

    SOE_AT(0xCF3A);
    caller_db = r->db;
    r->db = 0x90u;
    saved_y = r->y;
    saved_x = r->x;
    r->y = r->a;
    SOE_LOAD(0xCF3F, r->y);
    kept = ((r->x << 3) & 0x8000u) != 0;
    r->x = (uint16_t)(r->x << 4);
    SOE_LOAD(0xCF45, r->x);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + r->x) = LONG16(0x900002u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 2u + r->x) = LONG16(0x900004u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 4u + r->x) = LONG16(0x900006u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 6u + r->x) = LONG16(0x900008u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 8u + r->x) = LONG16(0x90000Au + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x0Au + r->x) = LONG16(0x90000Cu + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x0Cu + r->x) = LONG16(0x90000Eu + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x0Eu + r->x) = LONG16(0x900010u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x10u + r->x) = LONG16(0x900012u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x12u + r->x) = LONG16(0x900014u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x14u + r->x) = LONG16(0x900016u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x16u + r->x) = LONG16(0x900018u + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x18u + r->x) = LONG16(0x90001Au + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x1Au + r->x) = LONG16(0x90001Cu + r->y);
    RAM16(SPRITE_ANIM_CHANNELS_ADDR + 0x1Cu + r->x) = LONG16(0x90001Eu + r->y);
    r->a = r->y;
    r->x = saved_x;
    soe_nz16(r, r->x);
    soe_carry(r, kept);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
