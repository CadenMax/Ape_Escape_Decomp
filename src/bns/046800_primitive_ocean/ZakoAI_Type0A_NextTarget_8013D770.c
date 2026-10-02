#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    s16 x;                              // patrol point x
    s16 y;                              // patrol point y
    s16 z;                              // patrol point z
    s16 unk6;
} AnimFrame;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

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
    e->unkBC = e->homeX + ((func_8002FC40(angle) * e->areaRadius) >> 12);
    e->unkC0 = e->homeZ + ((func_8002FB70(angle) * e->areaRadius) >> 12);
}
