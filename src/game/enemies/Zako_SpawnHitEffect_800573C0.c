#include "ctx.h"
#include "zako.h"
#include "effect.h"

// Effect 0x113 (Effect_Hit_8006B42C) at pos + (dx, -(dy+0x80), dz); the hit effect of Zako_PlayHitEffect_80052884 and 19 BNS hit/die/split handlers
void Zako_SpawnHitEffect_800573C0(Zako *z, s32 dx, s32 dy, s32 dz) {
    Vec3s pos;
    s32 height;

    pos.x = z->posX + dx;
    height = dy + 0x80;
    pos.y = z->posY - height;
    pos.z = z->posZ + dz;
    // Called through a cast where the bytes need it: it passes 2 arguments to a function that takes 1.
    ((void (*)(s32, s32))Effect_Hit_8006B42C)((s32)&pos, dx);
}
