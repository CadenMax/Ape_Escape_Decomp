#include "ctx.h"
#include "zako.h"

typedef struct AnimData {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
    u16 unkA;
    u16 anim3Start;                     // animTable[3].start
} AnimData;

extern s32 D_801413F0_type20Stack;

void ZakoAI_Type1A_ApplyStackState_8013E1A0(Zako *self) {
    switch (D_801413F0_type20Stack) {
    case 0:
        self->state = 3;
        self->anim = 2;
        self->animFrame = ((AnimData *)self->animTable)->anim2Start;
        break;
    case 1:
        self->state = 4;
        self->anim = 3;
        self->animFrame = ((AnimData *)self->animTable)->anim3Start;
        self->animFrame = self->animFrame + self->unk8F;
        break;
    case 2:
        self->state = 5;
        self->anim = 3;
        self->animFrame = ((AnimData *)self->animTable)->anim3Start;
        self->animFrame = self->animFrame + self->unk8F;
        break;
    }
}
