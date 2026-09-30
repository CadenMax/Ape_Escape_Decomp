#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[0x18];
    u16 unk18;
} UnkSub;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type6A_StartSwing_8013E804(Zako *);
extern void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *, s32);

void ZakoAI_Type6A_ChooseAttack_8013E99C(Zako *arg0) {
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x400) == 0) {
        ZakoAI_Type6A_StartSwing_8013E804(arg0);
        return;
    }
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x800) == 0) {
        arg0->state = 5;
        arg0->anim = 6;
        arg0->animFrame = ((UnkSub *)arg0->animTable)->unk18;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(arg0, 0);
        arg0->turnLeft = 0;
    }
}
