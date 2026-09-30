#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8;
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void func_801405F8(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void func_80140684(Zako *arg0) {
    s32 temp;
    Zako_ChasePlayer_80055C20(arg0, 0x12);
    temp = arg0->posY + 0x100;
    func_801405F8(arg0, (D_800EC2C8 - temp) >> 3, 0x32);
    Obj_ApplyVelocity_80055510(arg0);
}
