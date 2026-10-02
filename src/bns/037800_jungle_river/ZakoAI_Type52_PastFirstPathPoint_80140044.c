#include "ctx.h"
#include "zako.h"

typedef struct Sub {
    s16 x;                              // path point 0 x
    s16 unk2;
    s16 z;                              // path point 0 z
    s16 unk6;
    s16 x1;                             // path point 1 x
    s16 unkA;
    s16 z1;                             // path point 1 z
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
    x = pt->x;
    dx = x - self->posX;
    y = pt->z;
    dy = y - self->posZ;
    ex = x - pt->x1;
    ey = y - pt->z1;
    return ((dx * dx) + (dy * dy)) > ((ex * ex) + (ey * ey));
}
