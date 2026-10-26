#include "ctx.h"
#include "zako.h"

extern s32 rsin(s16);

// returns a sine wave between a and b (a at the crest) driven by the current animation's frame phase (+offset), two periods per loop of the animation
s16 Zako_AnimPhaseWave_80056030(Zako *z, s16 a, s16 b, s32 offset) {
    AnimRange *p;
    s32 len;
    s32 t;

    p = (AnimRange *)(z->anim * 4 + (u32)z->animTable);
    len = p->end - p->start;
    t = (((z->animFrame - p->start + offset) % len) << 13) / len;
    return ((rsin((t + 0xC00) % 0x1000) * (a - b)) >> 13) + ((a + b) / 2);
}
