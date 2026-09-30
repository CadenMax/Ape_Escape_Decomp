#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_SpawnZigzag_80070BD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void Obj_PlaySE_80055424(s32 arg0, s32 arg1);

void ZakoAI_Type6C_DamageZigzag_8013D840(s32 arg0) {
    u16 temp_v0;

    Effect_SpawnZigzag_80070BD0(arg0 + 0x24, 1, 0, 0x12C);
    temp_v0 = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp_v0;
    if (((temp_v0 >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
