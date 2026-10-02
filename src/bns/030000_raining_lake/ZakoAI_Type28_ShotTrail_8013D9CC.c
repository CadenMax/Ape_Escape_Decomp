#include "ctx.h"

extern void Effect_Spawn_80069918(int, short *);

typedef struct Unk8013D9CC {
    short x;                            // ZakoType28Shot.x
    short y;                            // ZakoType28Shot.y
    short z;                            // ZakoType28Shot.z
} Unk8013D9CC;

void ZakoAI_Type28_ShotTrail_8013D9CC(Unk8013D9CC *shot) {
    short pos[3];

    pos[0] = shot->x;
    pos[1] = shot->y;
    pos[2] = shot->z;
    Effect_Spawn_80069918(4, pos);
}
