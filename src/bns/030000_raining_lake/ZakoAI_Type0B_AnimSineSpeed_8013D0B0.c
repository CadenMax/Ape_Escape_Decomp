#include "ctx.h"
#include "zako.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

extern s32 func_8002FB70(s16 arg0);

s16 ZakoAI_Type0B_AnimSineSpeed_8013D0B0(Zako *z, s16 hi, s16 lo) {
    AnimRange *range;
    s32 span;
    s32 t;

    range = (AnimRange *) (z->anim * 4 + (s32) z->animTable);
    span = range->end - range->start;
    t = (((z->animFrame - range->start) % span) << 12) / span;
    return (s16) (((func_8002FB70((s16) ((t + 0xC00) % 0x1000)) * (hi - lo)) >> 13) + ((hi + lo) / 2));
}
