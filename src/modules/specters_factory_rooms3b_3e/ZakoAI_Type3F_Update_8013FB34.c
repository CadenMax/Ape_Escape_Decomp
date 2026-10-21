#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void ZakoAI_Type3F_Init_8013FA24(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type3F_KnockbackBlink_8013F010(Zako *);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type3F_StartDash_8013F724(Zako *, s32);
extern s32 ZakoAI_Type3F_Dash_8013F760(Zako *, s32);
extern void ZakoAI_Type3F_DashHitSphere_8013EEA8(Zako *);
extern void ZakoAI_Type3F_SideEffectAnim_8013ED7C(Zako *);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern s32 ZakoAI_Type3F_SpikeInTerritory_8013F9C0(Zako *, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type3F_StartJump_8013EB94(Zako *, s32);
extern void ZakoAI_Type3F_FirePair_8013EE38(Zako *, s32);
extern void ZakoAI_Type3F_SideEffectStep_8013ED10(Zako *, s16);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type3F_JetEffect_8013E9D8(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type3F_StartLoopSE_8013E884(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type3F_StopLoopSE_8013E8C4(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);
extern void ZakoAI_Type3F_LandEffect_8013E908(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 ZakoAI_Type3F_GrabHitSphere_8013F80C(Zako *);
extern void ZakoAI_Type3F_DeathBursts_8013F860(Zako *);
extern void ZakoAI_Type3F_Explode_8013EADC(Zako *);
extern void ZakoAI_Type3F_UpdateDebris_8013E674(Zako *);
extern void ZakoAI_Type3F_AddBodyHitSphere_8013EF34(Zako *);
extern void ZakoAI_Type3F_DamageEffect_8013F3A4(Zako *);
extern void ZakoAI_Type3F_CheckHit_8013F4B4(Zako *);

// ZAKO type 0x3F (level 21, rooms 0x3B-0x3E): 20 life, hurt only from behind; dashes (SE 0xA8), grabs Spike (attack 0xB00) and carries him toward home, then throws him and he lands hurt (seen in PCSX-Redux, in-game tests round 4, S3), jumps on jets (loop SE 0x7065) and stomps (SE 0x95), fires shell pairs; dies in 6 debris pieces.
void ZakoAI_Type3F_Update_8013FB34(Zako *a) {
    s32 t;
    s32 y;
    s32 d;
    s32 m;
    u16 u0;

    if (((a->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type3F_Init_8013FA24(a);
        a->state = 1;
        a->anim = 9;
        a->animFrame = ((Entry *)a->animTable)[9].unk0;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    if (a->monkeySignal == 4) {
        Zako_Kill_80051EB8(a, 1);
        return;
    }

    if (a->kbMode != 0) {
        ZakoAI_Type3F_KnockbackBlink_8013F010(a);
        return;
    }

    switch (a->state) {
    case 1:
        Zako_WalkSnap_80055480(a);

        if (Zako_IsPlayerOutOfRange_8005656C(a, a->homeX, a->posY, a->homeZ, a->areaRadius) == 0 && D_800EC2A0_player.posY - a->posY < 0xC8) {
            a->state = 2;
            a->anim = 9;
            a->animFrame = ((Entry *)a->animTable)[9].unk0;
            ZakoAI_Type3F_StartDash_8013F724(a, 0x55);
            a->flags.w &= ~1;
        }
        break;
    case 2:
        if (ZakoAI_Type3F_Dash_8013F760(a, -0xA) != 0) {
            a->state = 3;
            a->anim = 0xA;
            a->animFrame = ((Entry *)a->animTable)[0xA].unk0;
            a->flags.w &= ~1;
        } else {
            ZakoAI_Type3F_DashHitSphere_8013EEA8(a);
        }
        break;
    case 3:
        ZakoAI_Type3F_SideEffectAnim_8013ED7C(a);
        Zako_ChasePlayer_80055C20(a, 8);
        Zako_WalkSnap_80055480(a);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 4;
            a->anim = 0;
            a->animFrame = ((Entry *)a->animTable)[0].unk0;
        }
        break;
    case 4:
        if ((a->animFrame - ((Entry *)a->animTable)[a->anim].unk0) % ((((Entry *)a->animTable)[a->anim].unk2 - ((Entry *)a->animTable)[a->anim].unk0) / 2) == 2) {
            Obj_PlaySE_80055424(a, 0xA9);
            Zako_ShakeCamera_800553EC(a, 0);
        }

        if (Zako_IsOutsideArea_80055390(a, -0x64) != 0) {
            if (ZakoAI_Type3F_SpikeInTerritory_8013F9C0(a, 0) != 0) {
                Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 8);
            } else {
                a->state = 0x17;
                a->anim = 0xA;
                a->animFrame = ((Entry *)a->animTable)[0xA].unk2 - 1;
                a->turnSpeed = 0x5B;
            }
        } else {
            Zako_ChasePlayer_80055C20(a, 8);

            if (Zako_SeesPlayer_800567D8(a, 0xB4, 0, 0) != 0) {
                if (Zako_IsPlayerOutOfRange_8005656C(a, a->posX, a->posY, a->posZ, 0x400) != 0) {
                    a->state = 0x13;
                    a->anim = 0xA;
                    a->animFrame = ((Entry *)a->animTable)[0xA].unk2 - 1;
                    a->turnSpeed = 0x5B;
                    Obj_Countdown_800558AC(a, 0x3C);
                } else if (Zako_SeesPlayer_800567D8(a, 0x78, 0x804, 0x200) != 0) {
                    a->state = 9;
                    a->anim = 6;
                    a->turnLeft = 0;
                    a->flags.w &= ~1;
                    a->animFrame = ((Entry *)a->animTable)[6].unk0;
                    Obj_PlaySE_80055424(a, 0x53);
                }
            }
        }

        Zako_WalkSnap_80055480(a);
        break;
    case 19:
        if (a->anim == 0xA) {
            Zako_TurnToPlayer_8005698C(a);
            a->animFrame -= 3;
            if (a->animFrame < ((Entry *)a->animTable)[a->anim].unk0 + 0x14) {
                a->anim = 9;
                a->animFrame = ((Entry *)a->animTable)[9].unk0;
                Obj_PlaySE_80055424(a, 0x37);
            }
        } else {
            if (a->countdown >= 0x15) {
                Zako_TurnToPlayer_8005698C(a);
            }

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                a->state = 0x11;
                ZakoAI_Type3F_StartDash_8013F724(a, 0x82);
                a->turnLeft = 0;
            }
        }
        break;
    case 17:
        if (Zako_IsOutsideArea_80055390(a, 0) != 0 || ZakoAI_Type3F_Dash_8013F760(a, -0x1E) != 0) {
            a->state = 0x12;
            a->radius = 0xC8;
            Obj_Countdown_800558AC(a, 0x5A);
        }
        break;
    case 18:
        switch (a->anim) {
        case 9:
            ZakoAI_Type3F_SideEffectAnim_8013ED7C(a);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                if (ZakoAI_Type3F_SpikeInTerritory_8013F9C0(a, 0) != 0) {
                    a->anim = 0xA;
                    a->animFrame = ((Entry *)a->animTable)[0xA].unk0;
                } else {
                    a->state = 0x16;
                }
            }
            break;
        case 10:
            if (++a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
                a->state = 0xC;
                a->anim = 3;
                a->animFrame = ((Entry *)a->animTable)[3].unk0;
                ZakoAI_Type3F_StartJump_8013EB94(a, 2);
            }
            break;
        }
        break;
    case 23:
        Zako_TurnToPlayer_8005698C(a);
        a->animFrame -= 3;
        if (a->animFrame < ((Entry *)a->animTable)[a->anim].unk0 + 0x14) {
            a->anim = 9;
            a->animFrame = ((Entry *)a->animTable)[9].unk0;
            a->state = 0x16;
        }
        break;
    case 22:
        Zako_TurnToPlayer_8005698C(a);

        switch (a->anim) {
        case 9:
            m = D_800EC410_game.frame % 60;

            if (ZakoAI_Type3F_SpikeInTerritory_8013F9C0(a, 0) != 0) {
                a->anim = 0xA;
                a->animFrame = ((Entry *)a->animTable)[0xA].unk0;
            } else if (ZakoAI_Type3F_SpikeInTerritory_8013F9C0(a, 0) == 0) {
                if (m == 0) {
                    ZakoAI_Type3F_FirePair_8013EE38(a, 0x122);
                } else if (m < 0xA) {
                    ZakoAI_Type3F_SideEffectStep_8013ED10(a, m);
                }
            }
            break;
        case 10:
            if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
                a->state = 4;
                a->anim = 0;
                a->animFrame = ((Entry *)a->animTable)[0].unk0;
            }
            break;
        }
        break;
    case 12:
        if (((Entry *)a->animTable)[a->anim].unk2 - 5 < a->animFrame) {
            Obj_ApplyVelocity_80055510(a);
            ZakoAI_Type3F_JetEffect_8013E9D8(a);
            a->velY += 2;
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);
        }

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 0xE;
            a->anim = 4;
            a->animFrame = ((Entry *)a->animTable)[4].unk0;
            Obj_PlaySE_80055424(a, 0x8D);
            ZakoAI_Type3F_StartLoopSE_8013E884(a);
        }
        break;
    case 14:
        Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);
        ZakoAI_Type3F_JetEffect_8013E9D8(a);
        Obj_ApplyVelocity_80055510(a);
        a->velY += 2;
        if (a->velY >= 0) {
            Obj_Countdown_800558AC(a, 0x2D);
            a->state = 0xD;
            a->velZ = 0;
            a->velY = 0;
            a->velX = 0;
        }
        break;
    case 13:
        Zako_ClampAnimFrame_800570F4(a, ((Entry *)a->animTable)[a->anim].unk2);

        if (a->countdown != 0) {
            ZakoAI_Type3F_JetEffect_8013E9D8(a);

            if (a->countdown >= 0xB) {
                Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);
            } else if (a->countdown == 0xA) {
                ZakoAI_Type3F_FirePair_8013EE38(a, 0x1A4);
            } else if (a->countdown >= 6) {
                ZakoAI_Type3F_SideEffectStep_8013ED10(a, 0xA - a->countdown);
            }
        } else {
            ZakoAI_Type3F_StopLoopSE_8013E8C4(a);
        }

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->velY += 7;
            y = Zako_GetGroundY_80056C78(a, 0, 0, 0);
            if (y < a->posY + a->velY) {
                a->posY = y;
                a->state = 8;
                a->anim = 5;
                a->animFrame = ((Entry *)a->animTable)[5].unk0;
                Obj_PlaySE_80055424(a, 0x95);
                Zako_ShakeCamera_800553EC(a, 0);
            } else {
                a->posY += a->velY;
            }
        }
        break;
    case 20:
        Zako_SetTypeModel_80052058(a, 0x3F);
        ZakoAI_Type3F_StartJump_8013EB94(a, 5);
        a->state = 6;
        a->contact = 0;
        break;
    case 6:
        if (((Entry *)a->animTable)[a->anim].unk2 - 5 < a->animFrame) {
            a->posY += a->velY;
            a->velY += 5;
        }

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 7;
            a->anim = 4;
            a->animFrame = ((Entry *)a->animTable)[4].unk0;
            Obj_PlaySE_80055424(a, 0x8D);
            a->radius = 1;
        }
        break;
    case 7:
        Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 0x1E);
        Obj_ApplyVelocity_80055510(a);
        a->velY += 5;
        Zako_AddHitSphere_8005815C(a, 0xC8, a->posX, a->posY - 0x15E, a->posZ, 0x801, 0x201);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 8;
            a->anim = 5;
            a->animFrame = ((Entry *)a->animTable)[5].unk0;
            Obj_PlaySE_80055424(a, 0x95);
            Zako_ShakeCamera_800553EC(a, 0);
            Zako_WalkSnap_80055480(a);
            ZakoAI_Type3F_LandEffect_8013E908(a);
        }
        break;
    case 8:
        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 4;
            a->anim = 0;
            a->animFrame = ((Entry *)a->animTable)[0].unk0;
            a->radius = 0xC8;
        }
        break;
    case 9:
        u0 = ((Entry *)a->animTable)[a->anim].unk0;
        if (a->animFrame > u0 + 0x14 && a->animFrame < u0 + 0x18) {
            if (a->animFrame == u0 + 0x15) {
                Obj_PlaySE_80055424(a, 0x6D);
            }

            a->radius = 1;

            if (Zako_PopHitResult_8005830C(a, 0) == 6) {
                a->flags.w |= 1;
            }

            a->hit[0] = ZakoAI_Type3F_GrabHitSphere_8013F80C(a);
        } else if (a->flags.w & 1) {
            ZakoAI_Type3F_GrabHitSphere_8013F80C(a);
        }

        d = Zako_GetGroundY_80056C78(a, a->velX, 0, a->velZ);
        if ((a->posY - d >= 0 ? a->posY - d : -(a->posY - d)) < 0xC8) {
            Zako_WalkSnap_80055480(a);
        }

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            if ((a->flags.w & 1) && D_800EC410_game.playerMode == 7) {
                a->state = 0xA;
                a->anim = 7;
                a->animFrame = ((Entry *)a->animTable)[7].unk0;
                a->turnSpeed = 0x5B;
            } else {
                a->state = 4;
                a->anim = 0;
                a->animFrame = ((Entry *)a->animTable)[0].unk0 + 0x14;
                a->radius = 0xC8;
                a->turnSpeed = 0x16;
            }

            a->flags.w &= ~1;
        }
        break;
    case 10:
        Obj_TurnToward_8005687C(a, a->homeX - a->posX, a->homeZ - a->posZ, 0, a->turnSpeed);
        ZakoAI_Type3F_GrabHitSphere_8013F80C(a);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->state = 0xB;
            a->velY = 0;
            a->anim = 8;
            a->animFrame = ((Entry *)a->animTable)[8].unk0;
        }
        break;
    case 11:
        u0 = ((Entry *)a->animTable)[a->anim].unk0;
        if (a->animFrame < u0 + 0x14) {
            ZakoAI_Type3F_GrabHitSphere_8013F80C(a);
        } else if (a->animFrame == u0 + 0x20) {
            Zako_AddHitSphere_8005815C(a, 0x12C, a->posX + ((a->dir.vx * 25) >> 9), a->posY - 0x190, a->posZ + ((a->dir.vz * 25) >> 9), 0x801, 0x204);
        }

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].unk2) {
            a->radius = 0xC8;
            a->state = 4;
            a->anim = 0;
            a->animFrame = ((Entry *)a->animTable)[0].unk0;
        }
        break;
    case 15:
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            Obj_ApplyVelocity_80055510(a);
            ZakoAI_Type3F_JetEffect_8013E9D8(a);

            if (a->posY < a->homeY - 0x400) {
                Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 0x50);
                a->state = 0x10;
            }
        }
        break;
    case 16:
        Zako_ClampAnimFrame_800570F4(a, ((Entry *)a->animTable)[a->anim].unk2);

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->velY += 7;
            t = Zako_GetGroundY_80056C78(a, 0, 0, 0);
            if (t < a->posY + a->velY) {
                a->posY = t;
                a->state = 8;
                a->anim = 5;
                a->animFrame = ((Entry *)a->animTable)[5].unk0;
                Obj_PlaySE_80055424(a, 0x95);
                Zako_ShakeCamera_800553EC(a, 0);
            } else {
                Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 0x50);
                Obj_ApplyVelocity_80055510(a);
            }
        }
        break;
    case 5:
        if (a->countdown < 0x14) {
            ZakoAI_Type3F_DeathBursts_8013F860(a);

            if (((Entry *)a->animTable)[a->anim].unk0 + 2 < a->animFrame) {
                a->animFrame = ((Entry *)a->animTable)[a->anim].unk0;
            }
        } else {
            a->animFrame--;

            if (a->countdown == 0x14) {
                a->anim = 2;
                a->animFrame = ((Entry *)a->animTable)[2].unk0;
            }
        }

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            ZakoAI_Type3F_Explode_8013EADC(a);
        }
        break;
    case 21:
        ZakoAI_Type3F_UpdateDebris_8013E674(a);

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            Zako_Kill_80051EB8(a, 1);
        }
        break;
    }

    ZakoAI_Type3F_AddBodyHitSphere_8013EF34(a);
    ZakoAI_Type3F_DamageEffect_8013F3A4(a);
    ZakoAI_Type3F_CheckHit_8013F4B4(a);
}
