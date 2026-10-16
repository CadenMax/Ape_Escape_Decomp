#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type12_Sign_8013FA40(s32);
extern void ZakoAI_Type12_EaseTilt_8013FA60(s16 *, s32);

void ZakoAI_Type12_Tilt_8013FAB8(Zako *actor) {
    actor->rotX += ZakoAI_Type12_Sign_8013FA40(actor->posX - actor->unkBC) * 10;
    actor->rotZ += ZakoAI_Type12_Sign_8013FA40(actor->posZ - actor->unkC0) * 10;
    ZakoAI_Type12_EaseTilt_8013FA60(&actor->rotX, 0x17C);
    ZakoAI_Type12_EaseTilt_8013FA60(&actor->rotZ, 0x17C);
    actor->unkBC = actor->posX;
    actor->unkC0 = actor->posZ;
}
