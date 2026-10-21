#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140D40_hittable;

extern void ZakoAI_Type56_Init_8013ED4C(Zako *);
extern void ZakoAI_Type56_SatellitesInit_8013D910();
extern void Zako_EmptyStub_80058154(Zako *, s16);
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
extern void ZakoAI_Type56_StartJuggle_8013E7C8(Zako *);
extern void ZakoAI_Type56_StartSummon_8013E814(Zako *);
extern void ZakoAI_Type56_SatelliteEmerge_8013E650(Zako *, s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *);
extern void ZakoAI_Type56_SatellitesUpdate_8013E4E0(Zako *);

// ZAKO type 0x56 (room 0x47): 24 life; summons 3 (5 below 13 life) orbiting satellites that it launches at Spike (they chase him and explode); at 0 life it respawns the room's inactive type 0x39 (Zako_SpawnType_80056BE4, parent = this slot) and removes itself.
void ZakoAI_Type56_Update_8013EE4C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type56_Init_8013ED4C(z);
        z->areaRadius = 0x600;
        ZakoAI_Type56_SatellitesInit_8013D910();
        D_80140CF4_satelliteCount = 3;
        z->state = 8;
        z->anim = 12;
        z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type56_UpdateKnockback_8013EC70(z) != 0) {
        return;
    }

    ZakoAI_Type56_CheckHit_8013E8CC(z);
    ZakoAI_Type56_BodyHitSphere_8013EAD4(z);

    if (((D_800EC2C8_playerPosY - z->posY) < 0 ? -(D_800EC2C8_playerPosY - z->posY) : (D_800EC2C8_playerPosY - z->posY)) < 0x600) {
        z->size = 15;
    } else {
        z->size = 0;
    }

    switch (z->state) {
    case 8:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].start + 1);

        if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0) {
            z->state = 9;
            Obj_PlaySE_80055424(z, 0xAC);
        }
        break;
    case 9:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 3:
                ZakoAI_Type56_StartChase_8013E7F0(z);
                break;
            case 12:
                z->anim = 13;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            case 13:
                z->anim = 2;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            case 2:
                z->anim = 3;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            }
        }
        break;
    case 6:
        Zako_ChasePlayer_80055C20(z, 0xC);
        Obj_ApplyVelocity_80055510(z);

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->state = 7;
            z->turnSpeed = 0x38;
        }
        break;
    case 7:
        if (z->countdown != 0) {
            z->countdown--;
        }

        if (Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 0x14) != 0 && z->countdown == 0) {
            if (z->life >= 13) {
                ZakoAI_Type56_StartChase_8013E7F0(z);
            } else {
                ZakoAI_Type56_StartJuggle_8013E7C8(z);
            }
        } else {
            Obj_ApplyVelocity_80055510(z);
        }
        break;
    case 1:
        Zako_TurnToPlayer_8005698C(z);

        if (z->anim == 3 && z->animFrame == ((Entry *)z->animTable)[z->anim].start + 0x29) {
            ZakoAI_Type56_StartJuggle_8013E7C8(z);
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type56_StartSummon_8013E814(z);
        }
        break;
    case 3:
        if (((Entry *)z->animTable)[z->anim].end - z->animFrame <= D_80140CF4_satelliteCount * 5 - 1) {
            ZakoAI_Type56_SatelliteEmerge_8013E650(z, ((Entry *)z->animTable)[z->anim].end - z->animFrame);
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 6;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 4:
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 7;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, D_80140CF4_satelliteCount * 51);
            D_80140D40_hittable = 1;
        }
        break;
    case 5:
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 7:
                z->anim = 8;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            case 8:
                z->anim = 10;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                break;
            case 10:
                ZakoAI_Type56_StartSummon_8013E814(z);
                break;
            }
        }
        break;
    }

    ZakoAI_Type56_PlaceUpperCollider_8013EC24(z);
    ZakoAI_Type56_SatellitesUpdate_8013E4E0(z);
}
