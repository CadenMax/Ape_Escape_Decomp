#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

extern void ZakoAI_Type1E_StepFX_801408C8(Zako *arg0, s32 arg1);

void ZakoAI_Type1E_StepFrames_8014095C(Zako *arg0, s32 arg1, s32 arg2) {
    s32 diff;

    diff = arg0->animFrame - ((Anim *) arg0->animTable)[arg0->anim].unk0;
    if (diff == arg1) {
        ZakoAI_Type1E_StepFX_801408C8(arg0, 1);
    } else if (diff == arg2) {
        ZakoAI_Type1E_StepFX_801408C8(arg0, -1);
    }
}
