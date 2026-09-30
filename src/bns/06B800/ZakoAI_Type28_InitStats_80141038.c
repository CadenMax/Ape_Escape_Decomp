#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    char pad0[4];
    u16 unk4;
} UnkSub;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type28_InitStats_80141038(Zako *arg0) {
    s16 temp;

    temp = (s16) arg0->homeX;
    arg0->radius = 0xC8;
    arg0->turnSpeed = 0x5B;
    arg0->collFlags = -0x7EFD;
    arg0->hitAnim = 5;
    arg0->weight = 8;
    arg0->size = 0xE;
    arg0->drops = 1;
    arg0->anim = 1;
    arg0->shadowSize = 0;
    arg0->attack = 0;
    arg0->flags.w = arg0->flags.w & ~0x1000;
    arg0->animFrame = ((UnkSub *)arg0->animTable)->unk4;
    Obj_Countdown_800558AC(arg0, (s16) (temp % 60) + 0x3C);
    Zako_DisableCollision_80051E54(arg0);
}
