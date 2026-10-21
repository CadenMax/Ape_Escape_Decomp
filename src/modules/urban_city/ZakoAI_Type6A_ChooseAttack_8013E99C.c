#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[0x18];
    u16 anim6Start;                     // animTable[6].start
} UnkSub;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type6A_StartSwing_8013E804(Zako *);
extern void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *, s32);

void ZakoAI_Type6A_ChooseAttack_8013E99C(Zako *z) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x400) == 0) {
        ZakoAI_Type6A_StartSwing_8013E804(z);
        return;
    }

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x800) == 0) {
        z->state = 5;
        z->anim = 6;
        z->animFrame = ((UnkSub *)z->animTable)->anim6Start;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(z, 0);
        z->turnLeft = 0;
    }
}
