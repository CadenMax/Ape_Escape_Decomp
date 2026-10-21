#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type28_FireShot_8013D858(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type28_Fire_8013DDBC(Zako *z) {
    u8 temp;

    temp = z->unk8F + 1;
    z->unk8F = temp;

    if (temp < 2) {
        ZakoAI_Type28_FireShot_8013D858(z, 0x46, 0xA0);
        Obj_PlaySE_80055424(z, 0x4B);
    } else {
        Obj_PlaySE_80055424(z, 0x48);
    }
}
