#include "ctx.h"

extern void Effect_Spawn_80069918(int, short *);

void ZakoAI_Type42_ShotTrail_8013FAC0(short *shot) {
    short pos[3];

    pos[0] = shot[0];
    pos[1] = shot[1];
    pos[2] = shot[2];
    Effect_Spawn_80069918(4, pos);
}
