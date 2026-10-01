#include "ctx.h"
#include "zako.h"

extern s32 func_8002FB70(s16);

s16 ZakoAI_Type29_AnimSineSpeed_8013D2B8(Zako *z, s16 hi, s16 lo) {
    u16 *frames;
    s32 range;
    s32 base;
    s32 phase;

    frames = (u16 *)((s32)z->anim * 4 + (s32)z->animTable);
    range = frames[1];
    base = frames[0];
    range -= base;
    phase = ((((s32)z->animFrame - base + 0x1A) % range) << 12) / range + 0xC00;
    return (s16)((func_8002FB70((s16)(phase % 0x1000)) * (hi - lo)) >> 13) + (hi + lo) / 2;
}
