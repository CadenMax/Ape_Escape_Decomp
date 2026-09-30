#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

extern void ZakoAI_Type1E_StepFX_801408C8(Zako *arg0, s32 arg1);

void ZakoAI_Type1E_StepFrames_8014095C(Zako *z, s32 leftFrame, s32 rightFrame) {
    s32 diff;

    diff = z->animFrame - ((Anim *) z->animTable)[z->anim].unk0;
    if (diff == leftFrame) {
        ZakoAI_Type1E_StepFX_801408C8(z, 1);
    } else if (diff == rightFrame) {
        ZakoAI_Type1E_StepFX_801408C8(z, -1);
    }
}
