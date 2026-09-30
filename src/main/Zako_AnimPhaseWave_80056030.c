#include "ctx.h"
#include "zako.h"

typedef struct UnkPair80056030 {
    u16 unk0;
    u16 unk2;
} UnkPair80056030;

extern s32 func_8002FB70(s16);

// returns a sine wave between a and b (a at the crest) driven by the current animation's frame phase (+offset)
s16 Zako_AnimPhaseWave_80056030(Zako *z, s16 a, s16 b, s32 offset) {
    UnkPair80056030 *p;
    s32 len;
    s32 t;

    p = (UnkPair80056030 *)(z->anim * 4 + (u32)z->animTable);
    len = p->unk2 - p->unk0;
    t = (((z->animFrame - p->unk0 + offset) % len) << 13) / len;
    return ((func_8002FB70((t + 0xC00) % 0x1000) * (a - b)) >> 13) + ((a + b) / 2);
}
