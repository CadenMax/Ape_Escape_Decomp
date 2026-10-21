#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);
extern void ZakoAI_Type3F_EffectPair_8013EC78(Zako *, s16, s16, int, int);

void ZakoAI_Type3F_SideEffectAnim_8013ED7C(Zako *z) {
    s16 frame;

    frame = z->animFrame - z->animTable[z->anim * 2];
    if (frame < 5) {
        if (frame == 1) {
            Obj_PlaySE_80055424(z, 0x82);
        }

        ZakoAI_Type3F_EffectPair_8013EC78(z, (s16)((frame * 0x32) + 0x104), (s16)(0x190 - (frame * 0xA)), -0x14, 5);
    }
}
