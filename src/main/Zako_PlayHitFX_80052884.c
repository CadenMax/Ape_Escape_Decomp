#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);

void Zako_PlayHitFX_80052884(Zako *arg0) {
    s32 temp_v1;

    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    temp_v1 = arg0->flags.b[3] & 3;
    switch (temp_v1) {
    case 1:
        Obj_PlaySE_80055424(arg0, 0x60);
        break;
    case 2:
        Obj_PlaySE_80055424(arg0, 0x6A);
        break;
    default:
        Obj_PlaySE_80055424(arg0, 0x5F);
        break;
    }
    Obj_PlaySE_80055424(arg0, 0x15);
}
