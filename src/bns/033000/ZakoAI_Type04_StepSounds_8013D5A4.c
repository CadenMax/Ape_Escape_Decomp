#include "ctx.h"
#include "zako.h"

extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type04_StepSounds_8013D5A4(Zako *arg0) {
    u16 *ptr;
    s32 diff;

    if (arg0->anim < 2) {
        Zako_ShakeCamera_800553EC(arg0, 0);
        ptr = (u16 *)((s32)arg0->anim * 4 + (s32)arg0->animTable);
        diff = arg0->animFrame - ptr[0];
        if (diff == 5) {
            Obj_PlaySE_80055424(arg0, 0xAC);
        } else if (diff == ((s32)(ptr[1] - ptr[0]) / 2) + 5) {
            Obj_PlaySE_80055424(arg0, 0xAD);
        }
    }
}
