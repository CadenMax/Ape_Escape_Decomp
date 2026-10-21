#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3F_DamageSparks_8013F1C0(Zako *z) {
    u32 rnd;

    if (!((z->flags.w >> 2) & 1)) {
        Effect_SpawnZigzag_80070BD0(z->rootTrans, 0, 0, 0x12C);
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (!((rnd >> 8) & 0xF)) {
        Obj_PlaySE_80055424(z, 0x5B);
    }
}
