#include "ctx.h"
#include "zako.h"

extern void Obj_Countdown_800558AC(Zako *, int);
extern void ZakoAI_Type26_InitShots_8013F454(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type26_Init_8013FA0C(Zako *actor)
{
    short x = actor->homeX;
    actor->unkCD = 5;
    actor->unk44 = 200;
    actor->turnSpeed = 91;
    actor->unk4A = 0x8103;
    actor->weight = 8;
    actor->size = 14;
    actor->anim = 1;
    actor->drops = 5;
    actor->unkA0 = 0;
    actor->unk48 = 0;
    actor->flags.w &= ~0x1000;
    actor->animFrame = actor->animTable[2];
    Obj_Countdown_800558AC(actor, (short)(x % 60) + 60);
    ZakoAI_Type26_InitShots_8013F454(actor);
    Zako_DisableCollision_80051E54(actor);
}
