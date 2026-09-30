#include "ctx.h"
#include "zako.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

extern s32 func_8002FB70(s16 arg0);

s16 ZakoAI_Type0B_AnimSineSpeed_8013D0B0(Zako *arg0, s16 arg1, s16 arg2) {
    AnimRange *range;
    s32 span;
    s32 t;

    range = (AnimRange *) (arg0->anim * 4 + (s32) arg0->animTable);
    span = range->end - range->start;
    t = (((arg0->animFrame - range->start) % span) << 12) / span;
    return (s16) (((func_8002FB70((s16) ((t + 0xC00) % 0x1000)) * (arg1 - arg2)) >> 13) + ((arg1 + arg2) / 2));
}
