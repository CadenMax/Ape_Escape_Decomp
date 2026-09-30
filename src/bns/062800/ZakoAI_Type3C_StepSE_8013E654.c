#include "ctx.h"
#include "zako.h"

typedef struct EntityAnim {
    u16 unk0;
    u16 unk2;
} EntityAnim;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3C_StepSE_8013E654(Zako *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = (u16)arg0->animFrame - ((EntityAnim *)arg0->animTable)[arg0->anim].unk0;
    if ((temp == arg1) || (temp == arg2)) {
        Obj_PlaySE_80055424(arg0, 0xB8);
    }
}
