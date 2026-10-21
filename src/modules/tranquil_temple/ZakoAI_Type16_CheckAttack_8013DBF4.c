#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} UnkSub;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);

s32 ZakoAI_Type16_CheckAttack_8013DBF4(Zako *z) {
    if ((Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x300) == 0) ||
        (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x600) != 0)) {
        z->state = 3;
        z->anim = 4;
        z->animFrame = ((UnkSub *)z->animTable)->anim4Start;
        return 1;
    }

    return 0;
}
