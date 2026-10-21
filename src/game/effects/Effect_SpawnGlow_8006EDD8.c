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
    Unk8Bytes pos;                      // 0x00 centre (8-byte copy of the pos argument)
    s16 kind;                           // 0x08 Effect_DrawTexturedSphere_8006E614 kind (& 0xFF texture, 0x100/0x200 shell flags)
    s8 life;                            // 0x0A frames left (0xF at spawn), sets the grey level
    s8 delay;                           // 0x0B frames before the glow starts
    s16 scale;                          // 0x0C Effect_DrawTexturedSphere_8006E614 scale, eased toward targetScale
    s16 targetScale;                    // 0x0E scale eases toward it (radius, or 0 for a shrinking glow)
} UnkF50D0;

extern u8 D_800B1C54_glowNext;
extern UnkF50D0 D_800F50D0_glows[];

// Starts a glow in the next D_800F50D0_glows slot (8-slot ring): kind, delay, and a scale that grows from radius / 4 toward radius, or for a negative radius shrinks from -radius toward 0; Effect_UpdateGlows_8006EE9C draws it with Effect_DrawTexturedSphere_8006E614. Callers: Effect_SpawnFrom_8006974C's composite command 0x33, Effect_Explosion_8006B450 and about 40 other call sites (bosses, zako bursts, warp-in, capture).
void Effect_SpawnGlow_8006EDD8(Unk8Bytes *pos, s32 shape, s32 radius, s32 delay) {
    UnkF50D0 *p;
    UnkF50D0 *q;
    s32 val;

    D_800F50D0_glows[D_800B1C54_glowNext].life = 0xF;
    p = &D_800F50D0_glows[D_800B1C54_glowNext];
    p->delay = delay;
    p->kind = shape;
    D_800F50D0_glows[D_800B1C54_glowNext].pos = *pos;

    if (radius >= 0) {
        val = radius >> 2;
        q = &D_800F50D0_glows[D_800B1C54_glowNext];
        q->targetScale = radius;
        q->scale = val;
    } else {
        val = -radius;
        q = &D_800F50D0_glows[D_800B1C54_glowNext];
        q->targetScale = 0;
        q->scale = val;
    }

    D_800B1C54_glowNext = (D_800B1C54_glowNext + 1) % 8;
}
