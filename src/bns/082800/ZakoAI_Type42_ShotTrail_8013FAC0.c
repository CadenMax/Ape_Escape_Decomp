#include "ctx.h"

extern void Effect_Spawn_80069918(int, short *);

void ZakoAI_Type42_ShotTrail_8013FAC0(short *arg0) {
    short sp[3];

    sp[0] = arg0[0];
    sp[1] = arg0[1];
    sp[2] = arg0[2];
    Effect_Spawn_80069918(4, sp);
}
