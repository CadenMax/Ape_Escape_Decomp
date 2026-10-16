#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    char pad0[0x10];
    Vec16_3 *pos;                       // position vector passed to Projectile_Set (the player shot's or enemy shot's own position), moved by the velocity each frame
    char pad14[0x26 - 0x14];
    u8 hitSE;                           // SE played at pos when the projectile ends with reason 0 (a hit, contact 6 or 0xB); 0xFF = none (Projectile_HitEffect)
    u8 surfaceSE;                       // SE played at pos when the projectile ends with reason 1 (a room-surface contact, 0xA); 0xFF = none (Projectile_HitEffect)
    char pad28[0x32 - 0x28];
    s16 endEffect;                      // Effect_Spawn id at pos when the projectile ends with reason 0 or 1 (Projectile_HitEffect; Projectile_SetHitEffect's first argument)
} Struct80084CD4;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void Projectile_HitEffect_80084CD4(Struct80084CD4 *p, s32 reason) {
    if (reason != 2) {
        Effect_Spawn_80069918(p->endEffect, p->pos);
        if (reason == 0) {
            if (p->hitSE != 0xFF) {
                Sound_PlaySEAt_80087AF8(p->hitSE, p->pos);
            }
        } else {
            if (p->surfaceSE != 0xFF) {
                Sound_PlaySEAt_80087AF8(p->surfaceSE, p->pos);
            }
        }
    }
}
