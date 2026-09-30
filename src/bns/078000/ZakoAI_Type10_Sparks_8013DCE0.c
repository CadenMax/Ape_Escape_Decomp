#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_SpawnZigzag_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);

void ZakoAI_Type10_Sparks_8013DCE0(Zako *arg0) {
    u16 temp;

    if (!((arg0->flags.w >> 2) & 1)) {
        Effect_SpawnZigzag_80070BD0(&arg0->posX, 1, 0, 0x64);
    }
    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (!((temp >> 8) & 0xF)) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
