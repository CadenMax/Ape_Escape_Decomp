#include "ctx.h"
#include "zako.h"

extern s16 rcos(s32);
extern s16 rsin(s32);

void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *z) {
    s32 angle;
    s32 q;

    angle = z->heading + 0xC00;
    q = angle / 0x1000;
    q = angle - q * 0x1000;
    z->scaleX = rcos(q);
    z->scaleZ = rsin(q);
}
