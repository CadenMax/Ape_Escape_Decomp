#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Camera_Shake_80048A20(s32);

void ZakoAI_Type09_FootstepShake_8013DD04(Zako *z, s32 frameA, s32 frameB) {
    s32 frame;

    frame = z->animFrame - z->animTable[z->anim * 2];
    if ((frame == frameA) || (frame == frameB)) {
        Obj_PlaySE_80055424(z, 0x43);
        Camera_Shake_80048A20(0);
    }
}
