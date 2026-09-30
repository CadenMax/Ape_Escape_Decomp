#include "ctx.h"
#include "zako.h"

extern s32 func_8002FB70(s16);

s16 ZakoAI_Type29_AnimSineSpeed_8013D2B8(Zako *arg0, s16 arg1, s16 arg2) {
    u16 *ptr;
    s32 range;
    s32 base;
    s32 phase;

    ptr = (u16 *)((s32)arg0->anim * 4 + (s32)arg0->animTable);
    range = ptr[1];
    base = ptr[0];
    range -= base;
    phase = ((((s32)arg0->animFrame - base + 0x1A) % range) << 12) / range + 0xC00;
    return (s16)((func_8002FB70((s16)(phase % 0x1000)) * (arg1 - arg2)) >> 13) + (arg1 + arg2) / 2;
}
