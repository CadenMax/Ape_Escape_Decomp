#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140D40_hittable;

extern void ZakoAI_Type56_Init_8013ED4C(Zako *);
extern void ZakoAI_Type56_SatellitesInit_8013D910();
extern void func_80058154(Zako *, s16);
extern s32 ZakoAI_Type56_UpdateKnockback_8013EC70(Zako *);
extern void ZakoAI_Type56_CheckHit_8013E8CC(Zako *);
extern void ZakoAI_Type56_BodyHitSphere_8013EAD4(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type56_StartChase_8013E7F0(Zako *);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type56_StartWindup_8013E7C8(Zako *);
extern void ZakoAI_Type56_StartSummon_8013E814(Zako *);
extern void ZakoAI_Type56_SatelliteEmerge_8013E650(Zako *, s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *);
extern void ZakoAI_Type56_SatellitesUpdate_8013E4E0(Zako *);

// ZAKO type 0x56 (room 0x47): 24 life; summons 3 (5 below 13 life) orbiting satellites that it launches at Spike as homing bombs; at 0 life it becomes type 0x39 in the same slot.
void ZakoAI_Type56_Update_8013EE4C(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type56_Init_8013ED4C(arg0);
        arg0->areaRadius = 0x600;
        ZakoAI_Type56_SatellitesInit_8013D910();
        D_80140CF4_satelliteCount = 3;
        arg0->state = 8;
        arg0->anim = 12;
        arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (ZakoAI_Type56_UpdateKnockback_8013EC70(arg0) != 0) {
        return;
    }
    ZakoAI_Type56_CheckHit_8013E8CC(arg0);
    ZakoAI_Type56_BodyHitSphere_8013EAD4(arg0);
    if (((D_800EC2C8_playerPosY - arg0->posY) < 0 ? -(D_800EC2C8_playerPosY - arg0->posY) : (D_800EC2C8_playerPosY - arg0->posY)) < 0x600) {
        arg0->size = 15;
    } else {
        arg0->size = 0;
    }
    switch (arg0->state) {
    case 8:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk0 + 1);
        if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->searchRadius) == 0) {
            arg0->state = 9;
            Obj_PlaySE_80055424(arg0, 0xAC);
        }
        break;
    case 9:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 3:
                ZakoAI_Type56_StartChase_8013E7F0(arg0);
                break;
            case 12:
                arg0->anim = 13;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            case 13:
                arg0->anim = 2;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            case 2:
                arg0->anim = 3;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            }
        }
        break;
    case 6:
        Zako_ChasePlayer_80055C20(arg0, 0xC);
        Obj_ApplyVelocity_80055510(arg0);
        if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
            arg0->state = 7;
            arg0->turnSpeed = 0x38;
        }
        break;
    case 7:
        if (arg0->countdown != 0) {
            arg0->countdown--;
        }
        if (Zako_WalkToXZ_80055AC0(arg0, arg0->homeX, arg0->homeZ, 0x14) != 0 && arg0->countdown == 0) {
            if (arg0->life >= 13) {
                ZakoAI_Type56_StartChase_8013E7F0(arg0);
            } else {
                ZakoAI_Type56_StartWindup_8013E7C8(arg0);
            }
        } else {
            Obj_ApplyVelocity_80055510(arg0);
        }
        break;
    case 1:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->anim == 3 && arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0 + 0x29) {
            ZakoAI_Type56_StartWindup_8013E7C8(arg0);
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type56_StartSummon_8013E814(arg0);
        }
        break;
    case 3:
        if (((Entry *)arg0->animTable)[arg0->anim].unk2 - arg0->animFrame <= D_80140CF4_satelliteCount * 5 - 1) {
            ZakoAI_Type56_SatelliteEmerge_8013E650(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2 - arg0->animFrame);
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 4;
            arg0->anim = 6;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 4:
        Zako_StepOrbitAngle_80055A08(arg0, 0x1C);
        Zako_TurnToPlayer_8005698C(arg0);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 5;
            arg0->anim = 7;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, D_80140CF4_satelliteCount * 51);
            D_80140D40_hittable = 1;
        }
        break;
    case 5:
        Zako_StepOrbitAngle_80055A08(arg0, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 7:
                arg0->anim = 8;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            case 8:
                arg0->anim = 10;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                break;
            case 10:
                ZakoAI_Type56_StartSummon_8013E814(arg0);
                break;
            }
        }
        break;
    }
    ZakoAI_Type56_PlaceUpperCollider_8013EC24(arg0);
    ZakoAI_Type56_SatellitesUpdate_8013E4E0(arg0);
}
