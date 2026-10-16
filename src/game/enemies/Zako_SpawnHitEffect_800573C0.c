#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

extern void Effect_Hit_8006B42C(Vec16 *arg0, s32 arg1);

// Effect 0x113 (Effect_Hit_8006B42C) at pos + (dx, -(dy+0x80), dz); the hit effect of Zako_PlayHitEffect_80052884 and 19 BNS hit/die/split handlers
void Zako_SpawnHitEffect_800573C0(Zako *z, s32 dx, s32 dy, s32 dz) {
    Vec16 pos;
    s32 height;

    pos.x = (u16)z->posX + dx;
    height = dy + 0x80;
    pos.y = (u16)z->posY - height;
    pos.z = (u16)z->posZ + dz;
    Effect_Hit_8006B42C(&pos, dx);
}
