#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Entry;

extern s32 D_800EC2C8_playerPosY;

extern void ZakoAI_Type6A_Init_8013F3D0(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type6A_DamageEffects_8013F184(Zako *);
extern void ZakoAI_Type6A_StopLoopSE_8013E260(Zako *);
extern void ZakoAI_Type6A_SetPostKnockbackAnim_8013E824(Zako *);
extern s32 ZakoAI_Type6A_CheckHit_8013E848(Zako *);
extern void ZakoAI_Type6A_DyingBlasts_8013F264(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type6A_ScatterParts_8013DD24(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void ZakoAI_Type6A_UpdateParts_8013E010(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void ZakoAI_Type6A_LandingRing_8013DCD4(Zako *);
extern void ZakoAI_Type6A_ToIdle_8013E980(Zako *);
extern s32 ZakoAI_Type6A_IsAtHome_8013EABC(Zako *);
extern void ZakoAI_Type6A_ChooseAttack_8013E99C(Zako *);
extern void ZakoAI_Type6A_WalkHome_8013EAF4(Zako *);
extern void ZakoAI_Type6A_Beam_8013E580(Zako *);
extern void ZakoAI_Type6A_StartLoopSE_8013E220(Zako *);
extern void ZakoAI_Type6A_AimBeam_8013E3B4(Zako *);
extern void ZakoAI_Type6A_Chase_8013EBD4(Zako *);
extern void ZakoAI_Type6A_NextChaseAnim_8013EB58(Zako *);
extern void ZakoAI_Type6A_HammerSlam_8013E6F4(Zako *);
extern void ZakoAI_Type6A_SwingHitSpheres_8013EC88(Zako *);
extern void ZakoAI_Type6A_SwingNextAnim_8013EE4C(Zako *);

// Life 20; waits 0xBB8 above its path start and drops when Spike comes near. Within 0x400 it
// swings (0xC8 hit spheres on attach0 and attach1 and at the x/z midpoints between the body and each); within 0x800 it fires the beam
// (states 5-7). A beam hit sends it to the chase (state 2), where the bolt stays drawn while the
// hit holds and no stick has travelled >= 0x641; from the chase it stomps (0x258 sphere) once
// Spike is within 0x200. Below life 20 it spawns more sparks, puffs and zigzags as life falls;
// on death it scatters 7 parts (models 0x8F-0x95).
void ZakoAI_Type6A_Update_8013F4F4(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6A_Init_8013F3D0(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6A_DamageEffects_8013F184(z);

    if (z->kbMode != 0) {
        ZakoAI_Type6A_StopLoopSE_8013E260(z);
        ZakoAI_Type6A_SetPostKnockbackAnim_8013E824(z);
        return;
    }

    if (ZakoAI_Type6A_CheckHit_8013E848(z) != 0) {
        return;
    }

    switch (z->state) {
    case 12:
        if (((Entry *)z->animTable)[z->anim].start + 2 < z->animFrame) {
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        ZakoAI_Type6A_DyingBlasts_8013F264(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 13;
            Zako_DisableCollision_80051E54(z);
            Obj_Countdown_800558AC(z, 0x3C);
            ZakoAI_Type6A_ScatterParts_8013DD24(z);
            z->size = 0;
            Zako_DropItems_8005218C(z);
            Obj_PlaySE_80055424(z, 0x4D);
            Effect_Explosion_8006B450(z->posX, z->posY, z->posZ);
        }
        break;
    case 13:
        ZakoAI_Type6A_UpdateParts_8013E010(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Zako_Kill_80051EB8(z, 1);
        }
        break;
    case 8:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            if (((z->homeY - D_800EC2C8_playerPosY) < 0 ? -(z->homeY - D_800EC2C8_playerPosY) : (z->homeY - D_800EC2C8_playerPosY)) < 200) {
                z->state = 9;
                z->anim = 10;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                z->size = 12;
                z->velY = 0;
                Zako_EnableCollision_80051DEC(z);
            }
        }
        break;
    case 9:
        Zako_TurnToPlayer_8005698C(z);
        z->velY += 7;
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].start + 0x28);

        if (Zako_FallToGround_800564AC(z) != 0) {
            z->state = 10;
            Obj_PlaySE_80055424(z, 0x4B);
            Obj_PlaySE_80055424(z, 0x8D);
            ZakoAI_Type6A_LandingRing_8013DCD4(z);
        }
        break;
    case 10:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_ToIdle_8013E980(z);
        }
        break;
    case 1:
        if (ZakoAI_Type6A_IsAtHome_8013EABC(z) == 0) {
            z->state = 11;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        } else {
            Zako_TurnToPlayer_8005698C(z);
            ZakoAI_Type6A_ChooseAttack_8013E99C(z);
        }
        break;
    case 11:
        ZakoAI_Type6A_WalkHome_8013EAF4(z);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0x12) {
            z->state = 6;
            Obj_Countdown_800558AC(z, 5);
            Obj_PlaySE_80055424(z, 0x8E);
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6A_Beam_8013E580(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 7;
            Obj_Countdown_800558AC(z, 0x22);
            ZakoAI_Type6A_StartLoopSE_8013E220(z);
            ZakoAI_Type6A_AimBeam_8013E3B4(z);
        }
        break;
    case 7:
        ZakoAI_Type6A_Beam_8013E580(z);
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6A_ToIdle_8013E980(z);
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
        }
        break;
    case 2:
        ZakoAI_Type6A_Beam_8013E580(z);
        ZakoAI_Type6A_Chase_8013EBD4(z);

        if (z->anim != 2) {
            z->animFrame++;
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_NextChaseAnim_8013EB58(z);
        }
        break;
    case 3:
        z->animFrame++;
        ZakoAI_Type6A_HammerSlam_8013E6F4(z);
        ZakoAI_Type6A_Beam_8013E580(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
            ZakoAI_Type6A_ToIdle_8013E980(z);
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
        }
        break;
    case 4:
        ZakoAI_Type6A_SwingHitSpheres_8013EC88(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_SwingNextAnim_8013EE4C(z);
        }
        break;
    }
}
