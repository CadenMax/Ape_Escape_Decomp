#include "ctx.h"
#include "zako.h"

extern s16 rcos(s16);
extern s16 rsin(s16);

void ZakoAI_Type12_TurnStep_80141BB0(Zako *z) {
    s16 h;

    h = (z->heading + z->turnSpeed) % 0x1000;
    z->heading = h;
    z->dir.vx = rcos(h);
    z->dir.vz = rsin(z->heading);
    z->turnLeft = 0;
}
