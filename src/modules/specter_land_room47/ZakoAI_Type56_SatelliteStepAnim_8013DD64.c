#include "ctx.h"
#include "amusec1boss.h"

void ZakoAI_Type56_SatelliteStepAnim_8013DD64(Type56Satellite *sat) {
    Type56Satellite *e;
    Type56AnimRange *step;
    u16 frame;

    e = sat;
    frame = e->animFrame + 1;
    step = (Type56AnimRange *)(e->anim * sizeof(Type56AnimRange) + (u32)e->anims);
    e->animFrame = frame;

    if (step->end < frame) {
        e->animFrame = step->start;
    }
}
