#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type16_BurstFX_8013DC70(s16 arg0, s16 arg1, s16 arg2) {
    s16 sp[3];
    s32 i;
    u16 t;

    sp[0] = arg0;
    sp[1] = arg1;
    sp[2] = arg2;
    Effect_Spawn_80069918(6, sp);
    for (i = 3; i > 0; i--) {
        t = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = t;
        sp[0] = arg0 + ((s32) ((t >> 8) - 0x80) / 2);
        t = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = t;
        sp[1] = arg1 + ((s32) ((t >> 8) - 0x80) / 2);
        t = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = t;
        sp[2] = arg2 + ((s32) ((t >> 8) - 0x80) / 2);
        Effect_Spawn_80069918(6, sp);
    }
}
