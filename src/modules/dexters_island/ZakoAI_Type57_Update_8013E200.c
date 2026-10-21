#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type57_InitDebris_8013DA9C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, void *, s32, s32);
extern void ZakoAI_Type57_Explode_8013E11C(Zako *);
extern void ZakoAI_Type57_Sway_8013E02C(Zako *, s32, s32, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type57_AddHitSphere_8013E19C(Zako *);

// Drops in 0x7D0 above path point 0 and follows the path; its end point breaks it into 20 debris pieces (models 0xA1/0xA2).
// Each type-0x57 zako picks unkDD at random: 0 lands at once and shakes the camera whenever its animFrame is 0;
// 1 hits the ground 5 times (bouncing back up after the first 4, camera shake on each), then starts loop SE 0x707C.
void ZakoAI_Type57_Update_8013E200(Zako *z) {
    s16 groundY;
    s32 hitFlags;
    s32 height;
    s32 state;
    s32 mode;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x12C;
        z->unk8F = 0;
        z->radius = 1;
        z->height = 0x320;
        z->attack = 1;
        z->collFlags = -0x7EFD;
        z->pathIdx = 1;
        z->flags.w = z->flags.w & ~0x40;
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
        z->size = 8;
        z->velY = 0;
        z->unk8F = 0;
        z->orbitAngle = 0;
        z->turnLeft = 0;
        z->posY -= 0x7D0;
        z->velX = (z->dir.vx * 0x31) >> 12;
        z->velZ = (z->dir.vz * 0x31) >> 12;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        z->unkDD = (D_800AE9D0_rand1 >> 8) & 1;
        z->loopSE = -1;
        ZakoAI_Type57_InitDebris_8013DA9C(z);
        z->anim = 1;
        z->animFrame = z->animTable[2];
        z->flags.w = z->flags.w | 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    height = (z->posY - z->rootTrans[1]) * 100;
    if (height < 0) {
        height += 0x3FF;
    }

    z->shadowSize = 0x12C - (height >> 10);

    if ((z->unkDD == 0) && (z->animFrame == 0)) {
        Zako_SpawnEffect_80057524(z, 6, 0, 0, 0);
        Obj_PlaySE_80055424(z, 0xAF);
        Zako_ShakeCamera_800553EC(z, 0);
    }

    state = z->state;
    switch (state) {
    case 1:
        hitFlags = 0;
        z->velY = z->velY + 7;
        Obj_ApplyVelocity_80055510(z);
        groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        if (groundY < z->posY) {
            z->posY = groundY;
            mode = z->unkDD;
            z->unk8F = z->unk8F + 1;

            switch (mode) {
            case 0:
                z->velZ = 0;
                z->velY = 0;
                z->velX = 0;
                z->state = 2;
                z->anim = 0;
                z->animFrame = z->animTable[0];
                break;
            case 1:
                Zako_SpawnEffect_80057524(z, 6, 0, 0, 0);
                Obj_PlaySE_80055424(z, 0xAF);
                Zako_ShakeCamera_800553EC(z, 0);

                if (z->unk8F == 5) {
                    z->velZ = 0;
                    z->velY = 0;
                    z->velX = 0;
                    z->state = 2;
                    z->anim = mode;
                    z->animFrame = z->animTable[2];
                    z->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &z->posX);
                } else {
                    z->velY = -z->velY / 2;
                }

                hitFlags = 0xA00;
                break;
            }
        }

        Zako_AddHitSphereNear_80058240(z, 0xC8, z->rootTrans[0], z->rootTrans[1], z->rootTrans[2], hitFlags | 1, 0x201);
        break;
    case 2:
        Zako_FollowPath_800585F0(z, 0x31, 0, 1);

        if (Zako_IsNearPathPoint_8005848C(z, &z->posX, 0xC8, (u8)(z->pathLen - 1)) != 0) {
            ZakoAI_Type57_Explode_8013E11C(z);
        } else {
            if (z->unkDD == 0) {
                ZakoAI_Type57_Sway_8013E02C(z, 0x10, 0xC8, 0);
            }

            Obj_ApplyVelocity_80055510(z);
        }

        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            Obj_Countdown_800558AC(z, 0xA);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type57_AddHitSphere_8013E19C(z);
        }
        break;
    }
}
