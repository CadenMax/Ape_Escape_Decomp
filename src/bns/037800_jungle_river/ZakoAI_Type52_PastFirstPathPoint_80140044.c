#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Sub;

s32 ZakoAI_Type52_PastFirstPathPoint_80140044(Zako *self) {
    Sub *pt;
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;
    s32 ex;
    s32 ey;

    pt = (Sub *)self->path;
    x = pt->unk0;
    dx = x - self->posX;
    y = pt->unk4;
    dy = y - self->posZ;
    ex = x - pt->unk8;
    ey = y - pt->unkC;
    return ((dx * dx) + (dy * dy)) > ((ex * ex) + (ey * ey));
}
