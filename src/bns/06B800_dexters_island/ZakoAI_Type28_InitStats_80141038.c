#include "ctx.h"
#include "zako.h"

typedef struct UnkSub {
    char pad0[4];
    u16 start1;                         // animTable entry 1's start frame
} UnkSub;

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type28_InitStats_80141038(Zako *z) {
    s16 seed;

    seed = (s16) z->homeX;
    z->radius = 0xC8;
    z->turnSpeed = 0x5B;
    z->collFlags = -0x7EFD;
    z->hitAnim = 5;
    z->weight = 8;
    z->size = 0xE;
    z->drops = 1;
    z->anim = 1;
    z->shadowSize = 0;
    z->attack = 0;
    z->flags.w = z->flags.w & ~0x1000;
    z->animFrame = ((UnkSub *)z->animTable)->start1;
    Obj_Countdown_800558AC(z, (s16) (seed % 60) + 0x3C);
    Zako_DisableCollision_80051E54(z);
}
