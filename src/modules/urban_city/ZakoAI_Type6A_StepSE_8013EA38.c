#include "ctx.h"
#include "zako.h"

extern void Zako_WalkSnap_80055480(void);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_StepSE_8013EA38(Zako *z) {
    u16 *p;

    if (z->turnLeft == 0) {
        Zako_WalkSnap_80055480(); // takes z; it arrives through a0
    }

    p = (u16 *)(z->anim * 4 + (u32)z->animTable);
    if ((z->animFrame == p[0]) || (z->animFrame == ((s32)(p[0] + p[1]) >> 1))) {
        Obj_PlaySE_80055424(z, 0x4B);
    }
}
