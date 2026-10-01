#include "ctx.h"

typedef struct Unk800F5AC0 {
    u16 unk0;
    u16 unk2;
    void *unk4;
    void *unk8;
} Unk800F5AC0;

extern Unk800F5AC0 D_800F5AC0_msgWin;
extern void Text_SetPos_8008DE90(s32 arg0, s32 arg1);
extern void *Text_NextGlyph_8008DE48(void *arg0, u16 *arg1);
extern void func_8008DAB0(u16 arg0, s32 arg1, s32 arg2);

void MsgWin_DrawText_8008E060(void) {
    u16 glyph;
    void *p;
    void *end;
    s32 val;

    Text_SetPos_8008DE90(0x20, 0x28);
    p = D_800F5AC0_msgWin.unk8;
    end = D_800F5AC0_msgWin.unk4;
    val = D_800F5AC0_msgWin.unk2;
    for (;;) {
        if (p >= end) {
            return;
        }
        p = Text_NextGlyph_8008DE48(p, &glyph);
        func_8008DAB0(glyph, val, 1);
    }
}
