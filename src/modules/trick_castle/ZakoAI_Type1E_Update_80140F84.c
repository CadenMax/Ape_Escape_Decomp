#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern s32 D_80145D20_type1EPhase;
extern s32 D_80145D24_type1EPowerTimer;
extern s32 D_80145D28_type1EFlinch;
extern s32 D_80145D38_type1ECharged;
extern u8 D_800B1DB0_ringTemplate3[];

extern void ZakoAI_Type1E_Init_80140A18(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type1E_OnDamage_801402D8(Zako *);
extern void ZakoAI_Type1E_OnTouchSpike_801401F8(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type1E_CheckAppear_80140EE0(Zako *);
extern void ZakoAI_Type1E_AppearEffect_80140B40(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type1E_GrowIn_80140C54(Zako *);
extern void Sound_PlaySE_800878D0(s32);
extern void ZakoAI_Type1E_StartWindUp_80140088(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 ZakoAI_Type1E_MoveSpeed_80140358(Zako *);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern void ZakoAI_Type1E_StayInArea_801409AC(Zako *, s32);
extern void ZakoAI_Type1E_StepFrames_8014095C(Zako *, s32, s32);
extern s32 ZakoAI_Type1E_CheckHit_80140244(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void TrickCastle_AddEffect_8013D54C(s32, s32, s32, s32, s32);
extern void ZakoAI_Type1E_FlickerModel_80140554(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void ZakoAI_Type1E_Attack_801403FC(Zako *);
extern void ZakoAI_Type1E_StartChase_8014006C(Zako *);
extern void ZakoAI_Type1E_AxeSparks_801403C0(Zako *);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern void ZakoAI_Type1E_SignalDefeat_80140F5C();
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type1E_UpdatePower_80140778(Zako *);

// Shared phase flag D_80145D20_type1EPhase (0 from Init and at the end of states 11, 3 and 8; 2 set by CheckAppear; 1 set in state 3 below) is read by the type 0x24 zakos (ZakoAI_Type24_Update_80141AE0 / ArmTimer); D_80145D24_type1EPowerTimer is the power timer, D_80145D28_type1EFlinch the flinch flag, D_80145D38_type1ECharged set to 1 when the power timer reaches 1 in state 2 (only Init clears it).
void ZakoAI_Type1E_Update_80140F84(Zako *z) {
    Vec3s pos;
    s32 i;
    s32 t;
    s32 hand;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type1E_Init_80140A18(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->velZ = 0;
            z->velX = 0;
        }

        return;
    }

    ZakoAI_Type1E_OnDamage_801402D8(z);
    ZakoAI_Type1E_OnTouchSpike_801401F8(z);

    switch (z->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *) z->animTable)[z->anim].end);
        ZakoAI_Type1E_CheckAppear_80140EE0(z);
        break;
    case 11:
        ZakoAI_Type1E_AppearEffect_80140B40(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 10;
            z->anim = 6;
            z->animFrame = ((Entry *) z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x1E);
            z->size = 0xFF;
            z->flags.w |= 0x4000000;
            ZakoAI_Type1E_GrowIn_80140C54(z);
            D_80145D20_type1EPhase = 0;
            Sound_PlaySE_800878D0(8);
        }
        break;
    case 10:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *) z->animTable)[z->anim].start);
        ZakoAI_Type1E_GrowIn_80140C54(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type1E_StartWindUp_80140088(z, 1);
            z->size = 15;
            z->flags.w &= ~0x4000000;
            Zako_EnableCollision_80051DEC(z);
            Sound_PlaySE_800878D0(0xC);
        }
        break;
    case 2:
        Zako_MoveTowardPlayer_800555F8(z, ZakoAI_Type1E_MoveSpeed_80140358(z));
        ZakoAI_Type1E_StayInArea_801409AC(z, D_80145D24_type1EPowerTimer);
        ZakoAI_Type1E_StepFrames_8014095C(z, 0x17, 0x39);

        if (D_80145D24_type1EPowerTimer != 0) {
            ZakoAI_Type1E_StepFrames_8014095C(z, 0x16, 0x38);
            z->animFrame++;
            if (((Entry *) z->animTable)[z->anim].end < z->animFrame) {
                z->animFrame = ((Entry *) z->animTable)[z->anim].start;
            }

            t = D_80145D24_type1EPowerTimer;
            if (t == 1) {
                z->state = 5;
                z->anim = 2;
                z->animFrame = ((Entry *) z->animTable)[z->anim].start;
                D_80145D38_type1ECharged = t;
                Sound_PlaySE_800878D0(9);
            }
        } else if (z->countdown == 0 || --z->countdown == 0) {
            ZakoAI_Type1E_StartWindUp_80140088(z, z->animFrame == ((Entry *) z->animTable)[z->anim].end);
        }

        ZakoAI_Type1E_CheckHit_80140244(z);
        break;
    case 5:
        if (z->countdown != 0) {
            z->countdown--;
        }

        if (z->animFrame < ((Entry *) z->animTable)[z->anim].start + 0x30) {
            Zako_TurnToPlayer_8005698C(z);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(z, 0x5B);

                if (z->animFrame < ((Entry *) z->animTable)[z->anim].start + 0x18) {
                    hand = z->attach0;
                    TrickCastle_AddEffect_8013D54C(2, z->slot, hand, hand, 0);
                }
            }

            ZakoAI_Type1E_FlickerModel_80140554(z);
        } else if (z->animFrame == ((Entry *) z->animTable)[z->anim].start + 0x30) {
            Zako_SetTypeModel_80052058(z, 0x1E);
        }

        ZakoAI_Type1E_Attack_801403FC(z);

        if (ZakoAI_Type1E_CheckHit_80140244(z) == 0) {
            ZakoAI_Type1E_StepFrames_8014095C(z, 0x3B, 0x62);

            if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
                ZakoAI_Type1E_StartChase_8014006C(z);
            }
        }
        break;
    case 7:
        if (z->anim == 0) {
            Zako_MoveTowardPlayer_800555F8(z, ZakoAI_Type1E_MoveSpeed_80140358(z));
            ZakoAI_Type1E_StayInArea_801409AC(z, 0);
            ZakoAI_Type1E_StepFrames_8014095C(z, 0x17, 0x39);
        }

        if (D_80145D28_type1EFlinch != 0 || ZakoAI_Type1E_CheckHit_80140244(z) == 0) {
            if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
                if (z->anim == 0) {
                    z->anim = 6;
                    z->animFrame = ((Entry *) z->animTable)[z->anim].start;
                } else {
                    z->state = 3;
                    z->anim = 7;
                    z->animFrame = ((Entry *) z->animTable)[z->anim].start;
                    Obj_Countdown_800558AC(z, 0x3C);
                    D_80145D28_type1EFlinch = 0;
                }
            }
        }
        break;
    case 3:
        ZakoAI_Type1E_AxeSparks_801403C0(z);
        D_80145D24_type1EPowerTimer = 0xF0;
        D_80145D20_type1EPhase = 1;

        if (z->anim == 9) {
            Zako_MoveTowardPlayer_800555F8(z, 0x14);
            ZakoAI_Type1E_StayInArea_801409AC(z, 0);
            z->animFrame++;
            if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
                z->animFrame = ((Entry *) z->animTable)[z->anim].end;
                ZakoAI_Type1E_StepFrames_8014095C(z, ((Entry *) z->animTable)[z->anim].end - ((Entry *) z->animTable)[z->anim].start, 0);
            }
        }

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 7:
                z->anim = 8;
                z->animFrame = ((Entry *) z->animTable)[z->anim].start;
                break;
            case 8:
                z->anim = 9;
                z->animFrame = ((Entry *) z->animTable)[z->anim].start;
                break;
            case 9:
                ZakoAI_Type1E_StartChase_8014006C(z);
                Obj_Countdown_800558AC(z, 0x78);
                D_80145D20_type1EPhase = 0;
                break;
            }
        }
        break;
    case 8:
        ZakoAI_Type1E_CheckHit_80140244(z);

        if (D_80145D24_type1EPowerTimer != 0) {
            D_80145D24_type1EPowerTimer = 0x1F;
        }

        if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
            ZakoAI_Type1E_StartChase_8014006C(z);
            Obj_Countdown_800558AC(z, 0x78);
            D_80145D20_type1EPhase = 0;

            if (D_80145D24_type1EPowerTimer != 0) {
                D_80145D24_type1EPowerTimer = 0;
                Zako_SetTypeModel_80052058(z, 0x1E);
            }
        }
        break;
    case 9:
        z->animFrame++;
        ZakoAI_Type1E_StepFrames_8014095C(z, 0x12, 1);

        if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
            ZakoAI_Type1E_StartWindUp_80140088(z, 1);
        }
        break;
    case 4:
        if (z->animFrame == ((Entry *) z->animTable)[z->anim].start + 0x30) {
            Zako_ShakeCamera_800553EC(z, 2);
            Sound_PlaySE_800878D0(0x79);

            for (i = 0; i < 36; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.x = z->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.y = z->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                pos.z = z->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
                Effect_Spawn_80069918(0x16, &pos);
                Effect_Spawn_80069918(6, &pos);
            }

            pos.x = z->posX;
            pos.y = z->posY - 0x20;
            pos.z = z->posZ;
            Effect_SpawnRings_800702E4(&pos, D_800B1DB0_ringTemplate3, 1, 0, 0);
        }

        if (z->animFrame >= ((Entry *) z->animTable)[z->anim].end) {
            ZakoAI_Type1E_SignalDefeat_80140F5C();
            Zako_Kill_80051EB8(z, 1);
        }
        break;
    }

    ZakoAI_Type1E_UpdatePower_80140778(z);
}
