#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    s16 x;                              // patrol point x
    s16 y;                              // patrol point y
    s16 z;                              // patrol point z
    s16 unk6;
} AnimFrame;

extern s32 rcos(s32);
extern s32 rsin(s32);

void ZakoAI_Type0A_NextTarget_8013D770(Zako *e) {
    AnimFrame *frame;
    s32 angle;

    if (e->pathLen != 0) {
        e->pathIdx ^= 1;
        frame = ((AnimFrame *)e->path) + e->pathIdx;
        e->unkBC = frame->x;
        e->unkC0 = frame->z;
        return;
    }

    angle = (e->heading + 0x100) % 0x1000;
    e->unkBC = e->homeX + ((rcos(angle) * e->areaRadius) >> 12);
    e->unkC0 = e->homeZ + ((rsin(angle) * e->areaRadius) >> 12);
}
