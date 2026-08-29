#include "ctx.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Sub;

typedef struct Obj {
    s8 pad0[0x24];
    s32 unk24;
    s8 pad28[4];
    s32 unk2C;
    s8 pad30[0x60];
    Sub *unk90;
} Obj;

s32 func_80140044(Obj *arg0) {
    Sub *sp;
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;
    s32 ex;
    s32 ey;

    sp = arg0->unk90;
    x = sp->unk0;
    dx = x - arg0->unk24;
    y = sp->unk4;
    dy = y - arg0->unk2C;
    ex = x - sp->unk8;
    ey = y - sp->unkC;
    return ((dx * dx) + (dy * dy)) > ((ex * ex) + (ey * ey));
}
