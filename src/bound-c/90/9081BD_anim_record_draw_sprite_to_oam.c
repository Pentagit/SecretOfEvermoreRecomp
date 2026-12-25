/*
 * $90:81BD anim_record_draw_sprite_to_oam, RTL, 16-bit A, 16-bit X and Y.
 * Animation record sprite frame graphics OAM committer.
 *
 * Renders an animation record’s active frame graphic directly into the OAM staging buffer. Reads 24-bit frame pattern
 * pointer from `+$06,X` / `+$08,X`, sets direct page graphics source `$26..$28`, masks palette bits `+$0C,X` into
 * attribute word `$06`, and commits the sprite to OAM via `$80:9033`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(anim_record_draw_sprite_to_oam, 0x9081C0)

SOE_BIND(anim_record_draw_sprite_to_oam, 0x9081BD, RTL)
{
    SOE_AT(0x81BD);
    r->a = ABSI16(r, 0x0006u, r->x);
    soe_nz16(r, r->a);
    soe_call_rtl(0x9081C0u, r);   /* anim_record_draw_sprite_to_oam_fast */
}
