#include "ctx.h"
#include "zako.h"

extern void func_8013D2FC(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void func_8013D4B8(Zako *arg0) {
    if (!(arg0->flags.h[1] & 1)) {
        if (arg0->anim == 0x10) {
            func_8013D2FC(arg0, -5, 0);
        } else {
            func_8013D2FC(arg0, -0xA, 1);
        }
        Obj_ApplyVelocity_80055510(arg0);
    }
}
