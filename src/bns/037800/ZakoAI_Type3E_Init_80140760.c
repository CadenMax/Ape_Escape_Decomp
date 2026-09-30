#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type3E_StartLoopSE_80140504(void);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);

void ZakoAI_Type3E_Init_80140760(Zako *obj) {
    s32 n = 0x32;

    obj->turnSpeed = 0x7D;
    obj->unk48 = 1;
    obj->unk4A = 0x103;
    obj->size = 4;
    obj->unk44 = 0x1E;
    obj->weight = 0xA;
    obj->unkA0 = n;
    obj->viewRadius = n;
    obj->unkAA = 0;
    obj->drops = 0;
    obj->flags.w &= ~0x1000;
    ZakoAI_Type3E_StartLoopSE_80140504();
    Zako_InitOrbit_80055F3C(obj, n);
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
}
