#include "ctx.h"
#include "zako.h"

typedef struct AnimData {
    u8 unk0[0x8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
} AnimData;

extern s32 D_801413F0_type20Stack;

void ZakoAI_Type1A_ApplyStackState_8013E1A0(Zako *arg0) {
    switch (D_801413F0_type20Stack) {
    case 0:
        arg0->state = 3;
        arg0->anim = 2;
        arg0->animFrame = ((AnimData *)arg0->animTable)->unk8;
        break;
    case 1:
        arg0->state = 4;
        arg0->anim = 3;
        arg0->animFrame = ((AnimData *)arg0->animTable)->unkC;
        arg0->animFrame = arg0->animFrame + arg0->unk8F;
        break;
    case 2:
        arg0->state = 5;
        arg0->anim = 3;
        arg0->animFrame = ((AnimData *)arg0->animTable)->unkC;
        arg0->animFrame = arg0->animFrame + arg0->unk8F;
        break;
    }
}
