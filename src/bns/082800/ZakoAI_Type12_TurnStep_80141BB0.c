#include "ctx.h"
#include "zako.h"

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type12_TurnStep_80141BB0(Zako *arg0) {
    s16 temp;

    temp = (arg0->heading + arg0->turnSpeed) % 0x1000;
    arg0->heading = temp;
    arg0->dir.vx = func_8002FC40(temp);
    arg0->dir.vz = func_8002FB70(arg0->heading);
    arg0->turnLeft = 0;
}
