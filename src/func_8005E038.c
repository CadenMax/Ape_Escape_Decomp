#include "ctx.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct {
    s32 unk0;
    TILE *unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10[0x70];
    u32 unk80[2][0x101E];
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern TILE *D_800EC414;

void func_8005E038(s32 arg0) {
    TILE *p;
    u32 *ot;

    p = D_800EC410.unk4;
    ot = D_800EC410.unk80[D_800EC410.unkC];

    ((u8 *)p)[3] = 3;
    p->code = 0x60;
    p->y0 = 0xE6;
    p->h = 4;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    p->x0 = 0;
    p->w = arg0;

    if (arg0 < 200) {
        p->b0 = 255;
    } else if (arg0 < 400) {
        p->r0 = 255;
        p->g0 = 255;
    } else {
        p->r0 = 255;
    }

    p->tag = (p->tag & 0xFF000000) | (*ot & 0x00FFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0x00FFFFFF);
    p++;
    D_800EC414 = p;
}
