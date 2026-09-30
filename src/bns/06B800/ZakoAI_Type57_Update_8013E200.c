#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type57_InitDebris_8013DA9C(Zako *);
extern void func_80058154(Zako *, s32);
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

// Drops in 0x7D0 above path point 0 and follows the path. Its end point explodes it into 20 pieces (models 0xA1/0xA2). Half of them walk with camera-shaking steps, and the other half bounce 5 times and roll.
void ZakoAI_Type57_Update_8013E200(Zako *arg0) {
    s16 temp_v0;
    s32 var_s3;
    s32 var_v0;
    s32 temp_s0;
    s32 temp_s2;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x12C;
        arg0->unk8F = 0;
        arg0->radius = 1;
        arg0->viewRadius = 0x320;
        arg0->attack = 1;
        arg0->collFlags = -0x7EFD;
        arg0->pathIdx = 1;
        arg0->flags.w = arg0->flags.w & ~0x40;
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
        arg0->size = 8;
        arg0->velY = 0;
        arg0->unk8F = 0;
        arg0->orbitAngle = 0;
        arg0->turnLeft = 0;
        arg0->posY -= 0x7D0;
        arg0->velX = (arg0->dir.vx * 0x31) >> 12;
        arg0->velZ = (arg0->dir.vz * 0x31) >> 12;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        arg0->unkDD = (D_800AE9D0_rand1 >> 8) & 1;
        arg0->loopSE = -1;
        ZakoAI_Type57_InitDebris_8013DA9C(arg0);
        arg0->anim = 1;
        arg0->animFrame = arg0->animTable[2];
        arg0->flags.w = arg0->flags.w | 8;
    }
    func_80058154(arg0, arg0->radius);
    var_v0 = (arg0->posY - arg0->rootTrans[1]) * 100;
    if (var_v0 < 0) {
        var_v0 += 0x3FF;
    }
    arg0->shadowSize = 0x12C - (var_v0 >> 10);
    if ((arg0->unkDD == 0) && (arg0->animFrame == 0)) {
        Zako_SpawnEffect_80057524(arg0, 6, 0, 0, 0);
        Obj_PlaySE_80055424(arg0, 0xAF);
        Zako_ShakeCamera_800553EC(arg0, 0);
    }
    temp_s0 = arg0->state;
    switch (temp_s0) {
    case 1:
        var_s3 = 0;
        arg0->velY = arg0->velY + 7;
        Obj_ApplyVelocity_80055510(arg0);
        temp_v0 = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
        if (temp_v0 < arg0->posY) {
            arg0->posY = temp_v0;
            temp_s2 = arg0->unkDD;
            arg0->unk8F = arg0->unk8F + 1;
            switch (temp_s2) {
            case 0:
                arg0->velZ = 0;
                arg0->velY = 0;
                arg0->velX = 0;
                arg0->state = 2;
                arg0->anim = 0;
                arg0->animFrame = arg0->animTable[0];
                break;
            case 1:
                Zako_SpawnEffect_80057524(arg0, 6, 0, 0, 0);
                Obj_PlaySE_80055424(arg0, 0xAF);
                Zako_ShakeCamera_800553EC(arg0, 0);
                if (arg0->unk8F == 5) {
                    arg0->velZ = 0;
                    arg0->velY = 0;
                    arg0->velX = 0;
                    arg0->state = 2;
                    arg0->anim = temp_s2;
                    arg0->animFrame = arg0->animTable[2];
                    arg0->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &arg0->posX);
                } else {
                    arg0->velY = -arg0->velY / 2;
                }
                var_s3 = 0xA00;
                break;
            }
        }
        Zako_AddHitSphereNear_80058240(arg0, 0xC8, arg0->rootTrans[0], arg0->rootTrans[1], arg0->rootTrans[2], var_s3 | 1, 0x201);
        break;
    case 2:
        Zako_FollowPath_800585F0(arg0, 0x31, 0, 1);
        if (Zako_IsNearPathPoint_8005848C(arg0, &arg0->posX, 0xC8, (u8)(arg0->pathLen - 1)) != 0) {
            ZakoAI_Type57_Explode_8013E11C(arg0);
        } else {
            if (arg0->unkDD == 0) {
                ZakoAI_Type57_Sway_8013E02C(arg0, 0x10, 0xC8, 0);
            }
            Obj_ApplyVelocity_80055510(arg0);
        }
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            Obj_Countdown_800558AC(arg0, 0xA);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type57_AddHitSphere_8013E19C(arg0);
        }
        break;
    }
}
