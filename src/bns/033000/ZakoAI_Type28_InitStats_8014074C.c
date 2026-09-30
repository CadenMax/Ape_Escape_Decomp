#include "ctx.h"
#include "zako.h"

extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type28_InitStats_8014074C(Zako *obj) {
    s16 temp;

    temp = obj->homeX;
    obj->unk44 = 0xC8;
    obj->turnSpeed = 0x5B;
    obj->unk4A = -0x7EFD;
    obj->unkCD = 5;
    obj->weight = 8;
    obj->size = 0xE;
    obj->drops = 1;
    obj->anim = 1;
    obj->unkA0 = 0;
    obj->unk48 = 0;
    obj->flags.w &= ~0x1000;
    obj->animFrame = obj->animTable[2];
    Obj_Countdown_800558AC(obj, (s16)(temp % 60) + 60);
    Zako_DisableCollision_80051E54(obj);
}
