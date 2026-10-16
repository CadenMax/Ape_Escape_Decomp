#include "ctx.h"
#include "zako.h"

typedef struct Anim {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Anim;

extern void ZakoAI_Type1E_StepEffect_801408C8(Zako *arg0, s32 arg1);

// sidePosFrame / sideNegFrame: anim frames that call StepEffect with side 1 / -1
void ZakoAI_Type1E_StepFrames_8014095C(Zako *z, s32 sidePosFrame, s32 sideNegFrame) {
    s32 diff;

    diff = z->animFrame - ((Anim *) z->animTable)[z->anim].start;
    if (diff == sidePosFrame) {
        ZakoAI_Type1E_StepEffect_801408C8(z, 1);
    } else if (diff == sideNegFrame) {
        ZakoAI_Type1E_StepEffect_801408C8(z, -1);
    }
}
