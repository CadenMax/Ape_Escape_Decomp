#include "ctx.h"

extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(void *, s32);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type6A_DamageZigzag_8013F01C(u8 *z) {
    u16 rnd;

    Effect_SpawnZigzag_80070BD0(z + 0x24, 1, 0, 0x12C);
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(z, 0x5B);
    }
}
