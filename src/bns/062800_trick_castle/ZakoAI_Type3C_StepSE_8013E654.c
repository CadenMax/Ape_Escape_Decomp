#include "ctx.h"
#include "zako.h"

typedef struct EntityAnim {
    u16 unk0;
    u16 unk2;
} EntityAnim;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3C_StepSE_8013E654(Zako *z, s32 frameA, s32 frameB) {
    s32 frame;

    frame = (u16)z->animFrame - ((EntityAnim *)z->animTable)[z->anim].unk0;
    if ((frame == frameA) || (frame == frameB)) {
        Obj_PlaySE_80055424(z, 0xB8);
    }
}
