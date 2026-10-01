#include "ctx.h"
#include "sprt.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

extern u16 D_800BCE2E_textClut;
extern void func_80125560(RECT *, s32, s32);
extern void func_801251F4(s32);
extern void func_80128098(Sprt *);
extern void func_80128008(Sprt *, s32);

void Ski_RenderTextToVram_801011A0(Sprt *spr, s16 x, s16 y, u8 *str) {
    RECT rc;
    s16 cx = x;
    u8 *p = str;
    s16 n = 0;
    s16 i;
    s32 c;
    Sprt *s;

    for (;;) {
        c = *p++ - 0x20;
        if (c < 0) {
            goto done;
        }
        rc.x = (c & 0xF) * 2 + 0x140;
        rc.y = (u32)(c & 0x70) >> 1;
        rc.w = 2;
        rc.h = 8;
        func_80125560(&rc, cx / 4 + 0x140, y);
        cx += 8;
        n++;
        func_801251F4(0);
    }
done:
    for (i = 0; i < 2; i++) {
        s = &spr[i];
        func_80128098(s);
        func_80128008(s, 1);
        s->u0 = x;
        s->v0 = y;
        s->w = n * 8;
        s->h = 8;
        s->clut = D_800BCE2E_textClut;
    }
}
