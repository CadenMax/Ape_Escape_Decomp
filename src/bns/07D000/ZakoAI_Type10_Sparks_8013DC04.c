#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_Sparks_8013DC04(Zako *arg0) {
    u32 temp;

    if (((arg0->flags.w >> 2) & 1) == 0) {
        Effect_SpawnZigzag_80070BD0(&arg0->posX, 1, 0, 0x64);
    }
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
