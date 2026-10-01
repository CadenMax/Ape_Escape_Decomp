#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *, Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type4F_Init_8013EA8C(Zako *z) {
    Zako *thrower;

    z->shadowSize = 0x64;
    z->attack = 0x800;
    z->collFlags = 0xC101;
    z->kbForce = 4;
    z->kbIndex = 2;
    z->radius = 0x50;
    z->viewRadius = 0xC8;
    z->life = 0xA;
    z->unk8F = 0;
    z->flags.w &= ~0x1000;
    thrower = &D_800E6A20_zako[z->parent];
    z->flags.w |= 0x200000;
    ZakoAI_Type4F_PlaceAtThrower_8013E934(z, thrower);
    z->dir = thrower->dir;
    z->size = 0;
    Obj_Countdown_800558AC(z, 0x23);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}
