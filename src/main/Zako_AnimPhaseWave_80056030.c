#include "ctx.h"
#include "zako.h"

typedef struct UnkPair80056030 {
    u16 unk0;
    u16 unk2;
} UnkPair80056030;

extern s32 func_8002FB70(s16);

// returns a sine wave between arg1 and arg2 driven by the current animation's frame phase (+arg3)
s16 Zako_AnimPhaseWave_80056030(Zako *arg0, s16 arg1, s16 arg2, s32 arg3) {
    UnkPair80056030 *p;
    s32 len;
    s32 t;

    p = (UnkPair80056030 *)(arg0->anim * 4 + (u32)arg0->animTable);
    len = p->unk2 - p->unk0;
    t = (((arg0->animFrame - p->unk0 + arg3) % len) << 13) / len;
    return ((func_8002FB70((t + 0xC00) % 0x1000) * (arg1 - arg2)) >> 13) + ((arg1 + arg2) / 2);
}
