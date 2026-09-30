#include "ctx.h"
#include "zako.h"

extern void func_800585F0(Zako *, s16, s32, s8);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 func_8005848C(Zako *, u8 *, s16, u8);

s16 func_8013D6C4(Zako *arg0, s16 arg1, s16 arg2, s8 arg3) {
    func_800585F0(arg0, arg1, 0, arg3);
    Obj_ApplyVelocity_80055510(arg0);
    return func_8005848C(arg0, (u8 *)&arg0->posX, arg2, arg0->pathIdx);
}
