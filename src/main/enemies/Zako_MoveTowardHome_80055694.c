#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s16);

void Zako_MoveTowardHome_80055694(Zako *z, s32 speed, s32 flag) {
    Vec8 d;
    Vec8 tmp;

    func_800A3820(&tmp, 0, 8);
    tmp.unk0 = z->homeX - z->posX;
    tmp.unk4 = z->homeZ - z->posZ;
    d = tmp;
    Zako_SetMoveDir_80055544(z, (s16 *)&d, speed, flag);
}
