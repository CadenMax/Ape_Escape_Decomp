#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *, Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type4F_Init_8013EA8C(Zako *arg0) {
    Zako *ptr;

    arg0->shadowSize = 0x64;
    arg0->attack = 0x800;
    arg0->collFlags = 0xC101;
    arg0->kbForce = 4;
    arg0->kbIndex = 2;
    arg0->radius = 0x50;
    arg0->viewRadius = 0xC8;
    arg0->life = 0xA;
    arg0->unk8F = 0;
    arg0->flags.w &= ~0x1000;
    ptr = &D_800E6A20_zako[arg0->parent];
    arg0->flags.w |= 0x200000;
    ZakoAI_Type4F_PlaceAtThrower_8013E934(arg0, ptr);
    arg0->dir = ptr->dir;
    arg0->size = 0;
    Obj_Countdown_800558AC(arg0, 0x23);
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
}
