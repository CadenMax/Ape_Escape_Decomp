#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type28_FireShot_8014017C(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type28_Fire_801406E8(Zako *z) {
    z->unk8F++;
    if ((u8) z->unk8F < 2) {
        ZakoAI_Type28_FireShot_8014017C(z, 0x46, 0xA0);
        Obj_PlaySE_80055424(z, 0x4B);
    } else {
        Obj_PlaySE_80055424(z, 0x48);
    }
}
