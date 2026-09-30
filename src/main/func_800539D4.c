#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void func_800539D4(Zako *arg0) {
    if (arg0->unkA8 > 0) {
        if (arg0->unkAA == 0) {
            Obj_PlaySE_80055424(arg0, 0xA1);
            arg0->unkAA = 1;
        }
    } else if (arg0->unkAA != 0) {
        arg0->unkAA = 0;
    }
}
