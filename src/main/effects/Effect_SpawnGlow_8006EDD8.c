#include "ctx.h"

typedef struct Unk8Bytes {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Unk8Bytes;

typedef struct UnkF50D0 {
    Unk8Bytes unk0;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    s16 unkC;
    s16 unkE;
} UnkF50D0;

extern u8 D_800B1C54_glowNext;
extern UnkF50D0 D_800F50D0_glows[];

// Starts a glow in the next D_800F50D0_glows slot (shape, target radius or shrinking from -radius, delay), drawn by Effect_DrawTexturedSphere_8006E614. Composite effect command 0x33 and many bursts.
void Effect_SpawnGlow_8006EDD8(Unk8Bytes *pos, s32 shape, s32 radius, s32 delay) {
    UnkF50D0 *p;
    UnkF50D0 *q;
    s32 val;

    D_800F50D0_glows[D_800B1C54_glowNext].unkA = 0xF;
    p = &D_800F50D0_glows[D_800B1C54_glowNext];
    p->unkB = delay;
    p->unk8 = shape;
    D_800F50D0_glows[D_800B1C54_glowNext].unk0 = *pos;
    if (radius >= 0) {
        val = radius >> 2;
        q = &D_800F50D0_glows[D_800B1C54_glowNext];
        q->unkE = radius;
        q->unkC = val;
    } else {
        val = -radius;
        q = &D_800F50D0_glows[D_800B1C54_glowNext];
        q->unkE = 0;
        q->unkC = val;
    }
    D_800B1C54_glowNext = (D_800B1C54_glowNext + 1) % 8;
}
