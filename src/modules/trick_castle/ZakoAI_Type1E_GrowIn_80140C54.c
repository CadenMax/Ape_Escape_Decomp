#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u8 D_80144AEC_growInRings[];
extern u16 D_800AE9D0_rand1;

extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type1E_GrowIn_80140C54(Zako *z) {
    Vec3s pos;
    s32 t;
    s32 n;
    s32 base;
    s16 v;

    t = z->countdown;
    n = 30 - t;
    base = 0x1800;
    v = ((n * base) / 30) * n / 30;
    z->scaleY = (((t * 0x5000) / 30) + base) * n / 30;
    z->scaleZ = v;
    z->scaleX = v;

    if (z->countdown % 3) {
        return;
    }

    pos.x = z->posX;
    pos.y = z->posY;
    pos.z = z->posZ;
    Effect_SpawnRings_800702E4(&pos, &D_80144AEC_growInRings[0], 1, 0, 0);
    Effect_SpawnRings_800702E4(&pos, &D_80144AEC_growInRings[0x54], 1, 0, 0);

    if (z->countdown % 18 == 0) {
        pos.y -= 0x20;
        Effect_SpawnRings_800702E4(&pos, &D_80144AEC_growInRings[0xA8], 1, 0, 0);
        Sound_PlaySE_800878D0(9);
    }

    if (z->countdown < 8U) {
        Effect_SpawnRings_800702E4(&pos, &D_80144AEC_growInRings[0xFC], 1, 0, 0);
    }

    if (z->countdown < 30U) {
        pos.y -= ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4;
        pos.x += (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 4;
        pos.z += (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 4;
        Effect_Spawn_80069918(0x112, &pos);
    }
}
