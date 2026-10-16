#include "ctx.h"

typedef struct Unk80140C4C {
    u16 x;                              // 0x00 ZakoType28Shot.x
    u16 y;                              // 0x02 ZakoType28Shot.y
    u16 z;                              // 0x04 ZakoType28Shot.z
} Unk80140C4C;

extern void Effect_Spawn_80069918(s32, u16 *);

void ZakoAI_Type28_ShotBurst_80140C4C(Unk80140C4C *shot) {
    u16 pos[3];
    s32 i;

    i = 0;
    do {
        i += 1;
        pos[0] = shot->x;
        pos[1] = shot->y;
        pos[2] = shot->z;
        Effect_Spawn_80069918(0xA, pos);
    } while (i < 0x20);
}
