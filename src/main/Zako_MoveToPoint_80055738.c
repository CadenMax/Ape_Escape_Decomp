#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

extern void func_800A3820(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s16);

s16 Zako_MoveToPoint_80055738(Zako *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    Vec8 sp18;
    Vec8 sp20;

    func_800A3820(&sp20, 0, 8);
    sp20.unk0 = arg1 - arg0->posX;
    sp20.unk2 = arg2 - arg0->posY;
    sp20.unk4 = arg3 - arg0->posZ;
    sp18 = sp20;
    if (((sp18.unk0 * sp18.unk0) + (sp18.unk2 * sp18.unk2) + (sp18.unk4 * sp18.unk4)) < (arg4 * arg4)) {
        arg0->velX = sp18.unk0;
        arg0->velY = sp18.unk2;
        arg0->velZ = sp18.unk4;
        if ((sp18.unk0 != 0) || (sp18.unk4 != 0)) {
            Obj_TurnToward_8005687C(arg0, sp18.unk0, sp18.unk4, 0, arg0->turnSpeed);
        }
        return 1;
    }
    Zako_SetMoveDir_80055544(arg0, &sp18.unk0, arg4, 0);
    return 0;
}
