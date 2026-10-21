#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type16_InitShots_8013D77C();
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type16_CheckHit_8013E058(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void ZakoAI_Type16_PlaceNearPlayer_8013DD94(Zako *);
extern void ZakoAI_Type16_BurstEffect_8013DC70(s16, s16, s16);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 ZakoAI_Type16_CheckAttack_8013DBF4(Zako *);
extern void ZakoAI_Type16_EndThrowOnContact_8013DE4C(Zako *);
extern void ZakoAI_Type16_ThrowShot_8013DE84(Zako *);
extern s32 Zako_FleePlayer_80055C9C(Zako *, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void ZakoAI_Type16_StepSE_8013E004(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);

// Thrower. PlaceNearPlayer puts it 0x400 above the ground near Spike and state 2 drops it onto the ground with gravity; it throws three shots (one every 10 frames) whose y step is (Spike's y - its y) / 20 and that live 20 frames, then flees him. A non-lethal hit (StartHurt) switches it to model 0x6E for 60 frames.
void ZakoAI_Type16_Update_8013E134(Zako *z) {
    s16 ground;
    s32 floorY;
    s32 next;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x46;
        z->turnSpeed = 0xB6;
        z->hitAnim = 2;
        z->height = 0x104;
        z->radius = 0x5A;
        z->life = 12;
        z->drops = 10;
        z->flags.w |= 0x200000;
        z->size = 0;
        z->flags.w &= ~0x1000;
        Zako_DisableCollision_80051E54(z);
        ZakoAI_Type16_InitShots_8013D77C();
        z->anim = 9;
        z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        if (z->life == 0 && z->anim == 2 && z->animFrame == ((Entry *)z->animTable)[z->anim].start + 5) {
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->flags.w &= ~0x200000;
        }

        return;
    }

    if (ZakoAI_Type16_CheckHit_8013E058(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        z->size = 0;

        if (Obj_Countdown_800558AC(z, -1) == 0 && Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start + 15;
            ZakoAI_Type16_PlaceNearPlayer_8013DD94(z);
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
            Zako_EnableCollision_80051DEC(z);
            z->size = 5;
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(z);
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        ground = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        z->velY += 14;
        z->posY += z->velY;
        if (z->posY >= ground) {
            z->posY = ground;
            Obj_PlaySE_80055424(z, 0xB4);

            if (ZakoAI_Type16_CheckAttack_8013DBF4(z) == 0) {
                z->state = 7;
                Obj_Countdown_800558AC(z, 0x1E);
            }
        }
        break;
    case 3:
        if (z->anim == 4) {
            if (z->animFrame == ((Entry *)z->animTable)[z->anim].start + 14) {
                Obj_PlaySE_80055424(z, 0x68);
            }

            if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0x17) {
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Obj_PlaySE_80055424(z, 0xB4);
            }
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 5:
                z->state = 4;
                z->anim = 6;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x3C);
                z->unk8F = 0;
                break;
            case 7:
                z->state = 5;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x2D);
                break;
            }
        }
        break;
    case 4:
        ZakoAI_Type16_EndThrowOnContact_8013DE4C(z);

        if (z->countdown % 10 == 0 && !((z->flags.w >> 2) & 1)) {
            ZakoAI_Type16_ThrowShot_8013DE84(z);
        }

        Zako_TurnToPlayer_8005698C(z);

        if (z->unk8F >= 3) {
            if (z->animFrame < ((Entry *)z->animTable)[z->anim].end) {
                break;
            }

            z->state = 3;
            z->anim = 7;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        Obj_Countdown_800558AC(z, -1);
        break;
    case 5:
        if (Zako_FleePlayer_80055C9C(z, 0x32) != 0) {
            Zako_WalkSnap_80055480(z);
            ZakoAI_Type16_StepSE_8013E004(z);
        } else {
            z->state = 9;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_TurnToward_8005687C(z, z->homeX - z->posX, z->homeZ - z->posZ, 0, 0x1000);
            z->velY = z->areaRadius * -7 / 100;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 6;
            z->anim = 9;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 9:
        if (z->countdown != 0) {
            z->countdown--;
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].start + 15) {
            Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

            if (z->turnLeft == 0) {
                z->velY += 7;
                Obj_ApplyVelocity_80055510(z);
                ground = Zako_GetGroundY_80056C78(z, 0, 0, 0);
                if (z->posY >= ground) {
                    z->posY = ground;
                    z->velZ = 0;
                    z->velY = 0;
                    z->velX = 0;
                    z->state = 5;
                    z->anim = 0;
                    z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                    Obj_PlaySE_80055424(z, 0xB4);
                }
            }
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            next = z->anim + 1;
            if (next >= 15) {
                z->state = 8;
                z->anim = 4;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Zako_DisableCollision_80051E54(z);
            } else {
                z->anim = next;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;

                if (next == 10 || next == 13) {
                    z->state = 7;
                    Obj_Countdown_800558AC(z, 0x1E);
                }
            }
        }
        break;
    case 7:
        Zako_TurnToPlayer_8005698C(z);

        if (ZakoAI_Type16_CheckAttack_8013DBF4(z) == 0 && Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 6;
            z->anim++;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 8:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0x17) {
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
            z->state = 1;
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 11:
        floorY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        z->posY += z->velY;
        z->velY += 14;

        if (floorY - 0x96 < z->posY) {
            z->posY = floorY - 0x96;
        }

        if (z->countdown >= 0x39) {
            ZakoAI_Type16_BurstEffect_8013DC70(z->posX, floorY - (0x3C - z->countdown) * 100, z->posZ);
        }

        if (z->countdown < 20 && !(z->countdown & 1)) {
            z->size = 0;
        } else {
            z->size = 15;
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
            Obj_Countdown_800558AC(z, 0x3C);
            Zako_SetTypeModel_80052058(z, 0x16);
            Zako_SetAnimSet_80052154(z, 0x16);
            z->rotX = 0;
            z->flags.w &= ~0xC00000;
        }
        break;
    }
}
