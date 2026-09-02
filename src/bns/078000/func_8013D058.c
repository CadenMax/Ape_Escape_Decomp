#include "ctx.h"

typedef struct {
    u32 tag;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
} Prim8013;

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 unk8[0x4070];
} OtBuf8013;

typedef struct {
    s32 unk0;
    Prim8013 *unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x70];
    OtBuf8013 unk80[2];
} Ctx8013;

extern Ctx8013 D_800EC410;

void func_8013D058(void) {
    Prim8013 *p;
    OtBuf8013 *ot;
    s32 t;
    s32 g;
    s32 f;

    f = D_800EC410.unk0;
    t = f & 0x1F;
    g = f & 8;
    if (t >= 0x10) {
        t = 0x1F - t;
    }
    t = (t << 3) + 0x60;
    p = D_800EC410.unk4;
    ot = &D_800EC410.unk80[D_800EC410.unkC];
    ((u8 *)p)[3] = 5;
    p->unk4 = 0xE100021B;
    p->unk8 = (t << 16) | (t << 8) | t | 0x66000000;
    p->unkC = 0x7000A4;
    p->unk14 = 0x200038;
    p->unk10 = (g << 10) | 0x7CED00A0;
    p->tag = (p->tag & 0xFF000000) | (ot->unk4 & 0xFFFFFF);
    ot->unk4 = (ot->unk4 & 0xFF000000) | ((u32)p & 0xFFFFFF);
    D_800EC410.unk4 = p + 1;
}
