#include "ctx.h"

typedef struct Unk8013FB00 {
    u16 x;                              // ZakoType42Shot.x
    u16 y;                              // ZakoType42Shot.y
    u16 z;                              // ZakoType42Shot.z
} Unk8013FB00;

extern void Effect_Spawn_80069918(int, u16 *);

void ZakoAI_Type42_ShotBurst_8013FB00(Unk8013FB00 *shot) {
    u16 pos[3];

    pos[0] = shot->x;
    pos[1] = shot->y;
    pos[2] = shot->z;
    Effect_Spawn_80069918(0x102, pos);
}
