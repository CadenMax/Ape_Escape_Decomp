#include "ctx.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

typedef struct AnimObj {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    AnimRange *unk88;
} AnimObj;

extern s32 func_8002FB70(s16 arg0);

s16 func_8013D0B0(AnimObj *arg0, s16 arg1, s16 arg2) {
    AnimRange *range;
    s32 span;
    s32 t;

    range = (AnimRange *) (arg0->unk7F * 4 + (s32) arg0->unk88);
    span = range->end - range->start;
    t = (((arg0->unk5C - range->start) % span) << 12) / span;
    return (s16) (((func_8002FB70((s16) ((t + 0xC00) % 0x1000)) * (arg1 - arg2)) >> 13) + ((arg1 + arg2) / 2));
}
