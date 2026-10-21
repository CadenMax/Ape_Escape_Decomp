#include "ctx.h"
#include "zako.h"

extern s32 D_80145D24_type1EPowerTimer;
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type1E_TakeHit_801401D4(Zako *);

s32 ZakoAI_Type1E_CheckHit_80140244(Zako *z) {
    if (D_80145D24_type1EPowerTimer != 0 || (z->contact >> 0x1C) != 0xB) {
        return 0;
    }

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Sound_PlaySE_800878D0(0x60);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(z, 0xB4);
    z->anim = 5;
    z->animFrame = z->animTable[0xA];
    ZakoAI_Type1E_TakeHit_801401D4(z);
    return 1;
}
