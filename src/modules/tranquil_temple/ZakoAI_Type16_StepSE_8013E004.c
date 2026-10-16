#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Anim;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type16_StepSE_8013E004(Zako *z) {
    s32 frame;

    frame = z->animFrame - ((Anim *)z->animTable)[z->anim].start;
    if ((frame == 2) || (frame == 8)) {
        Obj_PlaySE_80055424(z, 0xB4);
    }
}
