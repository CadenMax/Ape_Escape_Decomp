#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_PlaySE_80055424(s32, s32);

void ZakoAI_Type1F_RandomSE_8013D6EC(s32 arg0) {
    u16 temp;

    temp = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp;
    if (((temp >> 8) & 7) == 0) {
        Obj_PlaySE_80055424(arg0, 0xB1);
    }
}
