// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Effect_Hit_8006B42C
#include "ctx.h"
#include "zako.h"
#include "effect.h"

// Declared as taking 2 arguments (the definition takes 1): the shipped code in this file needs it.
void Effect_Hit_8006B42C(s32, s32);

// Effect 0x113 (Effect_Hit_8006B42C) at pos + (dx, -(dy+0x80), dz); the hit effect of Zako_PlayHitEffect_80052884 and 19 BNS hit/die/split handlers
void Zako_SpawnHitEffect_800573C0(Zako *z, s32 dx, s32 dy, s32 dz) {
    Vec3s pos;
    s32 height;

    pos.x = z->posX + dx;
    height = dy + 0x80;
    pos.y = z->posY - height;
    pos.z = z->posZ + dz;
    Effect_Hit_8006B42C((s32)&pos, dx);
}
