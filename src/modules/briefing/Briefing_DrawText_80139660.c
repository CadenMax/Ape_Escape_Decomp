#include "ctx.h"
#include "scriptctl.h"

typedef struct {
    u8 tag[3], len;
    u32 mode, color;
    s16 x, y;
    u8 u, v;
    u16 clut, w, h;
} Packet;

extern Packet *D_800EC414_gamePrim;
extern ScriptCtl D_8013B9D8_scriptCtl;
extern u8 D_8013B61C_glyphWidths[];

// Draws a glyph string (letters = ASCII - 0x31) at D_8013B9D8_scriptCtl with
// the 16x16 font, advancing by D_8013B61C_glyphWidths.
void Briefing_DrawText_80139660(u8 *text) {
    Packet *p = D_800EC414_gamePrim;
    s32 x = D_8013B9D8_scriptCtl.x, y = D_8013B9D8_scriptCtl.y;
    u32 ch;

    while ((ch = *text) != 0) {
        u32 *ot;

        p->color = 0x404040;
        p->len = 5;
        p->mode = (D_8013B9D8_scriptCtl.tpage & 0x9FF) | 0xE1000200;
        ((u8 *)&p->color)[3] = 0x66;
        p->x = x;
        p->y = y;
        p->u = (ch & 15) << 4;
        p->v = ch & 0xF0;
        p->clut = D_8013B9D8_scriptCtl.clut;
        p->w = 16;
        p->h = 16;
        ot = D_8013B9D8_scriptCtl.ot;
        addPrim24(ot, p);
        p++;
        text++;
        x += D_8013B61C_glyphWidths[ch];
    }

    D_8013B9D8_scriptCtl.x = x;
    D_800EC414_gamePrim = p;
}
