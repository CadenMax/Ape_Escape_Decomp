#include "ctx.h"
#include "zako.h"

extern void func_8014017C(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void func_801406E8(Zako *arg0) {
    arg0->unk8F++;
    if ((u8) arg0->unk8F < 2) {
        func_8014017C(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
