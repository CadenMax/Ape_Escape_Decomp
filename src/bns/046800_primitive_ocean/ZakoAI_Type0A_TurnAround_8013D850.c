#include "ctx.h"
#include "zako.h"

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void ZakoAI_Type0A_NextTarget_8013D770(Zako *);

void ZakoAI_Type0A_TurnAround_8013D850(Zako *z) {
    s16 angle;

    angle = (z->heading + 0x800) % 0x1000;
    z->heading = angle;
    z->dir.vx = func_8002FC40(angle);
    z->dir.vz = func_8002FB70(z->heading);
    ZakoAI_Type0A_NextTarget_8013D770(z);
}
