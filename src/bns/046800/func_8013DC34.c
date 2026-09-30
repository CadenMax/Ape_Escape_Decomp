#include "ctx.h"
#include "zako.h"

extern s32 func_8013DBAC(Zako *, s16);
extern void func_8013DB6C(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern void func_8013DAD8(Zako *);

s32 func_8013DC34(Zako *arg0, s16 arg1) {
    s32 var_s1;

    var_s1 = 0;
    if (arg0->pathLen != 0) {
        if (func_8013DBAC(arg0, arg1) != 0) {
            func_8013DB6C(arg0);
            var_s1 = 1;
        }
        Obj_ApplyVelocity_80055510(arg0);
    } else {
        if (Zako_WalkToXZ_80055AC0(arg0, arg0->unkBC, arg0->unkC0, arg1) != 0) {
            func_8013DB6C(arg0);
            var_s1 = 1;
        }
        func_8013DAD8(arg0);
        arg0->posX = arg0->posX + arg0->velX;
        arg0->posZ = arg0->posZ + arg0->velZ;
    }
    return var_s1;
}
