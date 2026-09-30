#include "ctx.h"
#include "zako.h"

extern void func_8013D7B0(void);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);

void ZakoAI_Type3E_Init_8013D9C4(Zako *obj) {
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
    func_8013D7B0();
    Zako_InitOrbit_80055F3C(obj, n);
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
}
