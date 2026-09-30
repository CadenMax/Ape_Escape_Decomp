#include "ctx.h"
#include "zako.h"

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);

void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *arg0) {
    s32 angle;
    s32 q;

    angle = arg0->heading + 0xC00;
    q = angle / 0x1000;
    q = angle - q * 0x1000;
    arg0->scaleX = func_8002FC40(q);
    arg0->scaleZ = func_8002FB70(q);
}
