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

s32 ZakoAI_Type52_PastFirstPathPoint_80140044(Zako *arg0) {
    Sub *sp;
    s16 x;
    s16 y;
    s32 dx;
    s32 dy;
    s32 ex;
    s32 ey;

    sp = (Sub *)arg0->path;
    x = sp->unk0;
    dx = x - arg0->posX;
    y = sp->unk4;
    dy = y - arg0->posZ;
    ex = x - sp->unk8;
    ey = y - sp->unkC;
    return ((dx * dx) + (dy * dy)) > ((ex * ex) + (ey * ey));
}
