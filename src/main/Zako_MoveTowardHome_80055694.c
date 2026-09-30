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

void Zako_MoveTowardHome_80055694(Zako *arg0, s32 arg1, s32 arg2) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = arg0->homeX - arg0->posX;
    sp18.unk4 = arg0->homeZ - arg0->posZ;
    sp10 = sp18;
    Zako_SetMoveDir_80055544(arg0, (s16 *)&sp10, arg1, arg2);
}
