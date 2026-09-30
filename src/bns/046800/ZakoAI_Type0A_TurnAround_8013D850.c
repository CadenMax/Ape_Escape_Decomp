#include "ctx.h"
#include "zako.h"

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void ZakoAI_Type0A_NextTarget_8013D770(Zako *);

void ZakoAI_Type0A_TurnAround_8013D850(Zako *arg0) {
    s16 angle;

    angle = (arg0->heading + 0x800) % 0x1000;
    arg0->heading = angle;
    arg0->dir.vx = func_8002FC40(angle);
    arg0->dir.vz = func_8002FB70(arg0->heading);
    ZakoAI_Type0A_NextTarget_8013D770(arg0);
}
