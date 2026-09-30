#include "ctx.h"
#include "zako.h"

typedef struct Sub8013F528 {
    u8 pad0[0xC];
    u16 unkC;
} Sub8013F528;

extern s32 D_80140D40;
extern s32 D_80140D48;
extern Zako *D_80140D4C;
extern void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *, s32);

void ZakoAI_Type39_Init_8013F528(Zako *arg0) {
    arg0->unkA0 = 0xB4;
    arg0->turnSpeed = 0x2D;
    arg0->unk48 = 1;
    arg0->unk4A = -0x7EFD;
    arg0->unk44 = 0x8C;
    arg0->viewRadius = 0x168;
    arg0->weight = 0xA;
    arg0->life = 0xE;
    arg0->unkCD = 3;
    arg0->size = 0xF;
    arg0->unk7C = -1;
    D_80140D40 = 1;
    D_80140D48 = 1;
    arg0->flags.w = arg0->flags.w & ~0x1000;
    ZakoAI_Type39_SetLoopSE_8013F4D4(arg0, 0xB1);
    arg0->state = 1;
    arg0->anim = 3;
    D_80140D4C = arg0;
    arg0->animFrame = ((Sub8013F528 *)arg0->animTable)->unkC;
}
