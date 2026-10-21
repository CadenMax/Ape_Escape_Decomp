#include "ctx.h"
#include "zako.h"

typedef struct Unk80140380 {
    s32 unk00;
    s32 unk04;
} Unk80140380;

extern u16 D_800AE9D0_rand1;
extern void ZakoAI_Type08_MuzzlePos_80140380(Zako *, Unk80140380 *, s32);
extern void ZakoAI_Type08_SpawnBolt_80140274(Unk80140380 *, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_DrawTexturedSphere_8006E614(void *, s32, s32, s32);

void ZakoAI_Type08_ChargeEffect_801403E8(Zako *z) {
    SVECTOR vel;
    Unk80140380 muzzle;
    u8 c;

    c = z->countdown;
    if (c >= 0x41) {
        if ((c & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vx = z->velX + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vy = z->velY - ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vz = z->velZ + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            ZakoAI_Type08_MuzzlePos_80140380(z, &muzzle, 0x72);
            ZakoAI_Type08_SpawnBolt_80140274(&muzzle, &vel);
        }

        if (z->countdown >= 0x4B) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(z, 0x5B);
            }
        }
    } else {
        u8 d;

        d = 0x40 - c;

        if (c == 0x40) {
            Obj_PlaySE_80055424(z, 0x8E);
        }

        Effect_DrawTexturedSphere_8006E614(&z->velX, z->countdown * 24, 4, (d << 16) | (d << 8) | d);
        z->countdown = z->countdown * 3 / 4;
    }
}
