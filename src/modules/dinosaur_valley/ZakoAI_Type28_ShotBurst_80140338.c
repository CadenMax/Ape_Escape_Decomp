#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);

void ZakoAI_Type28_ShotBurst_80140338(u16 *shot) {
    u16 pos[3];
    s32 i;

    pos[0] = shot[0];
    pos[1] = shot[1];
    pos[2] = shot[2];
    i = 0;
    do {
        Effect_Spawn_80069918(0xA, pos);

        if (i & 1) {
            Effect_Spawn_80069918(0x16, pos);
        }

        i += 1;
    } while (i < 0x10);

    Effect_Spawn_80069918(5, pos);
    Effect_Spawn_80069918(0x108, pos);
}
