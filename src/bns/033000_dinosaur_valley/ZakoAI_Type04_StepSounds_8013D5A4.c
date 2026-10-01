#include "ctx.h"
#include "zako.h"

extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type04_StepSounds_8013D5A4(Zako *z) {
    u16 *entry;
    s32 diff;

    if (z->anim < 2) {
        Zako_ShakeCamera_800553EC(z, 0);
        entry = (u16 *)((s32)z->anim * 4 + (s32)z->animTable);
        diff = z->animFrame - entry[0];
        if (diff == 5) {
            Obj_PlaySE_80055424(z, 0xAC);
        } else if (diff == ((s32)(entry[1] - entry[0]) / 2) + 5) {
            Obj_PlaySE_80055424(z, 0xAD);
        }
    }
}
