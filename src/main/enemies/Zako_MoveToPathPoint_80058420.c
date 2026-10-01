#include "ctx.h"
#include "zako.h"

typedef struct Vec16_80058420 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec16_80058420;

extern s16 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);

s16 Zako_MoveToPathPoint_80058420(Zako *z, u8 point, s8 use3D, s16 speed) {
    Vec16_80058420 *p;

    p = &((Vec16_80058420 *)z->path)[point];
    if (use3D == 1) {
        return Zako_MoveToPoint_80055738(z, p->unk0, p->unk2, p->unk4, (s32) speed);
    }
    return Zako_MoveToPoint_80055738(z, p->unk0, (s16)z->posY, p->unk4, (s32) speed);
}
