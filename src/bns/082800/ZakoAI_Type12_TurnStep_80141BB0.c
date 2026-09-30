#include "ctx.h"
#include "zako.h"

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type12_TurnStep_80141BB0(Zako *z) {
    s16 h;

    h = (z->heading + z->turnSpeed) % 0x1000;
    z->heading = h;
    z->dir.vx = func_8002FC40(h);
    z->dir.vz = func_8002FB70(z->heading);
    z->turnLeft = 0;
}
