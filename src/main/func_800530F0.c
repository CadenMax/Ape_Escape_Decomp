#include "ctx.h"
#include "zako.h"

extern void func_800571E4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void func_80057524(Zako *, s32, s32, s32, s32);

void func_800530F0(Zako *arg0) {
    arg0->state = 0xB;
    arg0->anim = 4;
    arg0->animFrame = arg0->animTable[8];
    func_800571E4(arg0);
    Obj_PlaySE_80055424(arg0, 0x68);
    arg0->flags.w &= ~1;
    func_80057524(arg0, 4, 0, 0, 0);
    arg0->unk44 = 0x2D;
    arg0->viewRadius = 0x72;
}
