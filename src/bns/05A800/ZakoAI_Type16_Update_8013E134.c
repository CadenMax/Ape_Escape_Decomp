#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type16_InitShots_8013D77C();
extern void func_80058154(Zako *, s16);
extern s32 ZakoAI_Type16_CheckHit_8013E058(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void ZakoAI_Type16_PlaceNearPlayer_8013DD94(Zako *);
extern void ZakoAI_Type16_BurstFX_8013DC70(s16, s16, s16);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 ZakoAI_Type16_CheckAttack_8013DBF4(Zako *);
extern void func_8013DE4C(Zako *);
extern void ZakoAI_Type16_ThrowShot_8013DE84(Zako *);
extern s32 Zako_FleePlayer_80055C9C(Zako *, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void ZakoAI_Type16_StepSE_8013E004(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);

// // Burrowing thrower. It pops out of the ground next to Spike, throws three shots that reach his height in 20 frames, runs away and digs back in. A non-lethal hit flips it out of the ground (model 0x6E) for 60 frames before it burrows again.
void ZakoAI_Type16_Update_8013E134(Zako *arg0) {
    s16 y;
    s32 z;
    s32 n;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x46;
        arg0->turnSpeed = 0xB6;
        arg0->hitAnim = 2;
        arg0->viewRadius = 0x104;
        arg0->radius = 0x5A;
        arg0->life = 12;
        arg0->drops = 10;
        arg0->flags.w |= 0x200000;
        arg0->size = 0;
        arg0->flags.w &= ~0x1000;
        Zako_DisableCollision_80051E54(arg0);
        ZakoAI_Type16_InitShots_8013D77C();
        arg0->anim = 9;
        arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        if (arg0->life == 0 && arg0->anim == 2 && arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0 + 5) {
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->flags.w &= ~0x200000;
        }
        return;
    }
    if (ZakoAI_Type16_CheckHit_8013E058(arg0) != 0) {
        return;
    }
    switch (arg0->state) {
    case 1:
        arg0->size = 0;
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) != 0) {
            arg0->state = 2;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0 + 15;
            ZakoAI_Type16_PlaceNearPlayer_8013DD94(arg0);
            ZakoAI_Type16_BurstFX_8013DC70(arg0->posX, arg0->posY, arg0->posZ);
            Zako_EnableCollision_80051DEC(arg0);
            arg0->size = 5;
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(arg0);
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        y = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
        arg0->velY += 14;
        arg0->posY += arg0->velY;
        if (arg0->posY >= y) {
            arg0->posY = y;
            Obj_PlaySE_80055424(arg0, 0xB4);
            if (ZakoAI_Type16_CheckAttack_8013DBF4(arg0) == 0) {
                arg0->state = 7;
                Obj_Countdown_800558AC(arg0, 0x1E);
            }
        }
        break;
    case 3:
        if (arg0->anim == 4) {
            if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0 + 14) {
                Obj_PlaySE_80055424(arg0, 0x68);
            }
            if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 0x17) {
                arg0->anim = 5;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Obj_PlaySE_80055424(arg0, 0xB4);
            }
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 5:
                arg0->state = 4;
                arg0->anim = 6;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Obj_Countdown_800558AC(arg0, 0x3C);
                arg0->unk8F = 0;
                break;
            case 7:
                arg0->state = 5;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Obj_Countdown_800558AC(arg0, 0x2D);
                break;
            }
        }
        break;
    case 4:
        func_8013DE4C(arg0);
        if (arg0->countdown % 10 == 0 && !((arg0->flags.w >> 2) & 1)) {
            ZakoAI_Type16_ThrowShot_8013DE84(arg0);
        }
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->unk8F >= 3) {
            if (arg0->animFrame < ((Entry *)arg0->animTable)[arg0->anim].unk2) {
                break;
            }
            arg0->state = 3;
            arg0->anim = 7;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        Obj_Countdown_800558AC(arg0, -1);
        break;
    case 5:
        if (Zako_FleePlayer_80055C9C(arg0, 0x32) != 0) {
            Zako_WalkSnap_80055480(arg0);
            ZakoAI_Type16_StepSE_8013E004(arg0);
        } else {
            arg0->state = 9;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_TurnToward_8005687C(arg0, arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ, 0, 0x1000);
            arg0->velY = arg0->areaRadius * -7 / 100;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 6;
            arg0->anim = 9;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 9:
        if (arg0->countdown != 0) {
            arg0->countdown--;
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk0 + 15) {
            Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
            if (arg0->turnLeft == 0) {
                arg0->velY += 7;
                Obj_ApplyVelocity_80055510(arg0);
                y = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
                if (arg0->posY >= y) {
                    arg0->posY = y;
                    arg0->velZ = 0;
                    arg0->velY = 0;
                    arg0->velX = 0;
                    arg0->state = 5;
                    arg0->anim = 0;
                    arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                    Obj_PlaySE_80055424(arg0, 0xB4);
                }
            }
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            n = arg0->anim + 1;
            if (n >= 15) {
                arg0->state = 8;
                arg0->anim = 4;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Zako_DisableCollision_80051E54(arg0);
            } else {
                arg0->anim = n;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                if (n == 10 || n == 13) {
                    arg0->state = 7;
                    Obj_Countdown_800558AC(arg0, 0x1E);
                }
            }
        }
        break;
    case 7:
        Zako_TurnToPlayer_8005698C(arg0);
        if (ZakoAI_Type16_CheckAttack_8013DBF4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 6;
            arg0->anim++;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 8:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 0x17) {
            ZakoAI_Type16_BurstFX_8013DC70(arg0->posX, arg0->posY, arg0->posZ);
            arg0->state = 1;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 11:
        z = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
        arg0->posY += arg0->velY;
        arg0->velY += 14;
        if (z - 0x96 < arg0->posY) {
            arg0->posY = z - 0x96;
        }
        if (arg0->countdown >= 0x39) {
            ZakoAI_Type16_BurstFX_8013DC70(arg0->posX, z - (0x3C - arg0->countdown) * 100, arg0->posZ);
        }
        if (arg0->countdown < 20 && !(arg0->countdown & 1)) {
            arg0->size = 0;
        } else {
            arg0->size = 15;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 1;
            Obj_Countdown_800558AC(arg0, 0x3C);
            Zako_LoadModel_80052058(arg0, 0x16);
            Zako_SetAnimSet_80052154(arg0, 0x16);
            arg0->rotX = 0;
            arg0->flags.w &= ~0xC00000;
        }
        break;
    }
}
