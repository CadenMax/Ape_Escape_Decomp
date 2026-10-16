#include "ctx.h"
#include "zako.h"

extern s16 rcos(s16);
extern s16 rsin(s16);
extern void ZakoAI_Type0A_NextTarget_8013D770(Zako *);

void ZakoAI_Type0A_TurnAround_8013D850(Zako *z) {
    s16 angle;

    angle = (z->heading + 0x800) % 0x1000;
    z->heading = angle;
    z->dir.vx = rcos(angle);
    z->dir.vz = rsin(z->heading);
    ZakoAI_Type0A_NextTarget_8013D770(z);
}
