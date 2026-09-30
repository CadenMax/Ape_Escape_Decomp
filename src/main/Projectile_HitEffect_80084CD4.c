#include "ctx.h"

typedef struct {
    u16 x, y, z;
} Vec16_3;

typedef struct {
    char pad0[0x10];
    Vec16_3 *unk10;
    char pad14[0x26 - 0x14];
    u8 unk26;
    u8 unk27;
    char pad28[0x32 - 0x28];
    s16 unk32;
} Struct80084CD4;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Sound_PlaySEAt_80087AF8(s32, Vec16_3 *);

void Projectile_HitEffect_80084CD4(Struct80084CD4 *arg0, s32 arg1) {
    if (arg1 != 2) {
        Effect_Spawn_80069918(arg0->unk32, arg0->unk10);
        if (arg1 == 0) {
            if (arg0->unk26 != 0xFF) {
                Sound_PlaySEAt_80087AF8(arg0->unk26, arg0->unk10);
            }
        } else {
            if (arg0->unk27 != 0xFF) {
                Sound_PlaySEAt_80087AF8(arg0->unk27, arg0->unk10);
            }
        }
    }
}
