#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    u8 pad0[0x10];
    u16 unk10;
} UnkSub;

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);

s32 ZakoAI_Type16_CheckAttack_8013DBF4(Zako *arg0) {
    if ((Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x300) == 0) ||
        (Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x600) != 0)) {
        arg0->state = 3;
        arg0->anim = 4;
        arg0->animFrame = ((UnkSub *)arg0->animTable)->unk10;
        return 1;
    }
    return 0;
}
