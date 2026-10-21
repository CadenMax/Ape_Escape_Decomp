#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_SpawnZigzag_80070BD0(void *, int, int, int);
extern void Obj_PlaySE_80055424(void *, int);

void ZakoAI_Type6B_DamageZigzag_8013D840(u8 *z) {
    u16 r;

    Effect_SpawnZigzag_80070BD0(z + 0x24, 1, 0, 0x12C);
    r = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = r;

    if (((r >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(z, 0x5B);
    }
}
