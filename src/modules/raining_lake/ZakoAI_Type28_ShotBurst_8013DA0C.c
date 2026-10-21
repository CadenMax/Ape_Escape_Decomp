#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);

typedef struct Unk8013DA0C {
    u16 x;                              // ZakoType28Shot.x
    u16 y;                              // ZakoType28Shot.y
    u16 z;                              // ZakoType28Shot.z
} Unk8013DA0C;

void ZakoAI_Type28_ShotBurst_8013DA0C(Unk8013DA0C *shot) {
    u16 pos[4];
    s32 i;

    pos[0] = shot->x;
    pos[1] = shot->y;
    i = 0;
    pos[2] = shot->z;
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
