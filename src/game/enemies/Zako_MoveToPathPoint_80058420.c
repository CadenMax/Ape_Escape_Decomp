#include "ctx.h"
#include "zako.h"

typedef struct Vec16_80058420 {
    s16 x;                              // patrol point
    s16 y;                              // patrol point
    s16 z;                              // patrol point
    s16 unk6;
} Vec16_80058420;

extern s16 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);

s16 Zako_MoveToPathPoint_80058420(Zako *z, u8 point, s8 use3D, s16 speed) {
    Vec16_80058420 *p;

    p = &((Vec16_80058420 *)z->path)[point];

    if (use3D == 1) {
        return Zako_MoveToPoint_80055738(z, p->x, p->y, p->z, (s32) speed);
    }

    return Zako_MoveToPoint_80055738(z, p->x, (s16)z->posY, p->z, (s32) speed);
}
