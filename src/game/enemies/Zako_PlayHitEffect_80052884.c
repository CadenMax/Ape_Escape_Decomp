#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);

void Zako_PlayHitEffect_80052884(Zako *z) {
    s32 kind;

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    kind = z->flags.b[3] & 3;
    switch (kind) {
    case 1:
        Obj_PlaySE_80055424(z, 0x60);
        break;
    case 2:
        Obj_PlaySE_80055424(z, 0x6A);
        break;
    default:
        Obj_PlaySE_80055424(z, 0x5F);
        break;
    }

    Obj_PlaySE_80055424(z, 0x15);
}
