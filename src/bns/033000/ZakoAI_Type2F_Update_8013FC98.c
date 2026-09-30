#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern u16 D_800AE9D0_rand1, D_800AE9D2_rand2;
extern u8 D_80141058_type2FPuffFx[];
extern u8 D_80140F10_type2FRingFx[];
extern u8 D_800B1FFC[];

extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type2F_PlaySENearSpike_8013FC44(Zako *, s32);

// Type 0x2F is an endless projectile. It is launched upward from near home, lands with emitters, effect 0xCA and SE 0x94/0x43, and relaunches. main's dispatcher also sends level 33 here.
void ZakoAI_Type2F_Update_8013FC98(Zako *arg0) {
    SVECTOR v;
    s32 t;
    s32 i;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->attack = 0x201;
        arg0->collFlags = -0x7DFE;
        Zako_PlaceRandomAroundHome_80056D00(arg0, 100);
        arg0->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
        arg0->posY += 100;
        arg0->anim = 0;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        arg0->flags.w |= 8;
    }
    arg0->velY += 4;
    Obj_ApplyVelocity_80055510(arg0);
    if (((arg0->flags.w >> 2) & 1) == 0) {
        v.vx = arg0->posX;
        v.vy = arg0->posY;
        v.vz = arg0->posZ;
        Zako_AddHitSphereNear_80058240(arg0, 100, arg0->posX, arg0->posY, arg0->posZ, arg0->attack, arg0->collFlags);
        Effect_SpawnFrom_8006974C(0xC8, &v, D_80141058_type2FPuffFx, 0);
        Effect_SpawnFrom_8006974C(0xC8, &v, D_80141058_type2FPuffFx, 0);
        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &v, D_80141058_type2FPuffFx, 0);
        }
    }
    if (arg0->countdown == 0) {
        if ((t = Zako_GetGroundY_80056C78(arg0, 0, 0, 0)) < arg0->posY) {
            v.vx = arg0->posX;
            v.vy = t;
            v.vz = arg0->posZ;
            Effect_SpawnRings_800702E4(&v, D_80140F10_type2FRingFx, 1, 0, 0);
            Effect_SpawnRings_800702E4(&v, D_800B1FFC, 1, 0, 0);
            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &v, D_80141058_type2FPuffFx, 0);
            }
            Zako_PlaceRandomAroundHome_80056D00(arg0, arg0->areaRadius);
            arg0->velZ = 0;
            arg0->velX = 0;
            arg0->posY = arg0->homeY;
            arg0->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(arg0, 0x1E);
            ZakoAI_Type2F_PlaySENearSpike_8013FC44(arg0, 0x94);
            ZakoAI_Type2F_PlaySENearSpike_8013FC44(arg0, 0x43);
        }
    } else {
        arg0->countdown--;
    }
}
