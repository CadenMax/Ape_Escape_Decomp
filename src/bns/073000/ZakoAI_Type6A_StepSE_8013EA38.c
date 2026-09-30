#include "ctx.h"
#include "zako.h"

extern void Zako_WalkSnap_80055480(void);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_StepSE_8013EA38(Zako *arg0) {
    u16 *p;

    if (arg0->turnLeft == 0) {
        Zako_WalkSnap_80055480();
    }
    p = (u16 *)(arg0->anim * 4 + (u32)arg0->animTable);
    if ((arg0->animFrame == p[0]) || (arg0->animFrame == ((s32)(p[0] + p[1]) >> 1))) {
        Obj_PlaySE_80055424(arg0, 0x4B);
    }
}
