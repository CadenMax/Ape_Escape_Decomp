#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type16_StepSE_8013E004(Zako *arg0) {
    s32 temp;

    temp = arg0->animFrame - ((Anim *)arg0->animTable)[arg0->anim].unk0;
    if ((temp == 2) || (temp == 8)) {
        Obj_PlaySE_80055424(arg0, 0xB4);
    }
}
