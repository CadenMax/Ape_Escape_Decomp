#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type16_BurstEffect_8013DC70(s16 x, s16 y, s16 z) {
    s16 pos[3];
    s32 i;
    u16 r;

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    Effect_Spawn_80069918(6, pos);

    for (i = 3; i > 0; i--) {
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[0] = x + ((s32) ((r >> 8) - 0x80) / 2);
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[1] = y + ((s32) ((r >> 8) - 0x80) / 2);
        r = (D_800AE9D0_rand1 * 5) + 1;
        D_800AE9D0_rand1 = r;
        pos[2] = z + ((s32) ((r >> 8) - 0x80) / 2);
        Effect_Spawn_80069918(6, pos);
    }
}
