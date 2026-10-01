#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
} Sprite;

extern Game D_800EC410_game;
extern u8 D_800B2800_fontWidths[];
extern void func_8002B430(void *, s32, s32, s32);

void Font_DrawString_8008231C(u8 *text, s32 x, s32 y, s32 palette) {
    Sprite *p = D_800EC410_game.prim;
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    u32 ch;

    while ((ch = *text) != 0) {
        if (ch >= 16) {
            p->len = 3;
            p->code = 0x7D;
            p->x = x;
            p->y = y;
            p->u = (ch & 15) << 4;
            p->v = ch & 0xF0;
            p->clut = ((palette + 256) << 6) | 27;
            addPrim24(ot, p);
            p++;
        }
        x += D_800B2800_fontWidths[ch];
        text++;
    }
    func_8002B430(p, 0, 1, 0x36);
    addPrim24(ot, p);
    p++;
    D_800EC410_game.prim = p;
}
