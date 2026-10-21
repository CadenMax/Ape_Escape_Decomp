#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Entry;

extern u16 D_800AE9D0_rand1, D_800AE9D2_rand2;
extern u8 D_8013F7E8_type2FFlameEffect[];
extern u8 D_8013F6A0_type2FRingEffect[];
extern u8 D_800B1FFC_explosionDisc[];

extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type2F_PlaySENear_8013E9EC(Zako *, s32);

void ZakoAI_Type2F_Update_8013EA38(Zako *z) {
    SVECTOR pos;
    s32 ground;
    s32 i;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 1;
        z->radius = 1;
        Zako_PlaceRandomAroundHome_80056D00(z, 100);
        z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
        z->posY += 100;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    z->velY += 4;
    Obj_ApplyVelocity_80055510(z);

    if (((z->flags.w >> 2) & 1) == 0) {
        pos.vx = z->posX;
        pos.vy = z->posY;
        pos.vz = z->posZ;
        Zako_AddHitSphereNear_80058240(z, 100, z->posX, z->posY, z->posZ, z->attack, z->collFlags);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013F7E8_type2FFlameEffect, 0);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_8013F7E8_type2FFlameEffect, 0);

        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_8013F7E8_type2FFlameEffect, 0);
        }
    }

    if (z->countdown == 0) {
        if ((ground = Zako_GetGroundY_80056C78(z, 0, 0, 0)) < z->posY) {
            pos.vx = z->posX;
            pos.vy = ground;
            pos.vz = z->posZ;
            Effect_SpawnRings_800702E4(&pos, D_8013F6A0_type2FRingEffect, 1, 0, 0);
            Effect_SpawnRings_800702E4(&pos, D_800B1FFC_explosionDisc, 1, 0, 0);

            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &pos, D_8013F7E8_type2FFlameEffect, 0);
            }

            Zako_PlaceRandomAroundHome_80056D00(z, z->areaRadius);
            z->velZ = 0;
            z->velX = 0;
            z->posY = z->homeY;
            z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(z, 0x1E);
            ZakoAI_Type2F_PlaySENear_8013E9EC(z, 0x94);
            ZakoAI_Type2F_PlaySENear_8013E9EC(z, 0x43);
        }
    } else {
        z->countdown--;
    }
}
