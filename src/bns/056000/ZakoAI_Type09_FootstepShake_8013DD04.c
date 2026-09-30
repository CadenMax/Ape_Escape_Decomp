#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Camera_Shake_80048A20(s32);

void ZakoAI_Type09_FootstepShake_8013DD04(Zako *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = arg0->animFrame - arg0->animTable[arg0->anim * 2];
    if ((temp == arg1) || (temp == arg2)) {
        Obj_PlaySE_80055424(arg0, 0x43);
        Camera_Shake_80048A20(0);
    }
}
