#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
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
extern u8 D_800B1DB0[];

extern void ZakoAI_Type1E_Init_80140A18(Zako *);
extern void func_80058154(Zako *, s16);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type1E_OnDamage_801402D8(Zako *);
extern void ZakoAI_Type1E_CheckStun_801401F8(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type1E_CheckAppear_80140EE0(Zako *);
extern void ZakoAI_Type1E_AppearFX_80140B40(Zako *);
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
extern void TrickCastle_AddFx_8013D54C(s32, s32, s32, s32, s32);
extern void ZakoAI_Type1E_FlickerModel_80140554(Zako *);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void ZakoAI_Type1E_Attack_801403FC(Zako *);
extern void ZakoAI_Type1E_StartChase_8014006C(Zako *);
extern void ZakoAI_Type1E_HandSparks_801403C0(Zako *);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern void ZakoAI_Type1E_SignalDefeat_80140F5C();
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void ZakoAI_Type1E_UpdatePower_80140778(Zako *);

// Shared phase flag D_80145D20_type1EPhase (2 = appearing, 1 = charging) drives the type 0x24 lightning pylons (ZakoAI_Type24_Update_80141AE0); D_80145D24_type1EPowerTimer is the power timer, D_80145D28_type1EFlinch the flinch flag, D_80145D38_type1ECharged set after the first charge.
void ZakoAI_Type1E_Update_80140F84(Zako *arg0) {
    Vec3s v;
    s32 i;
    s32 t;
    s32 p;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type1E_Init_80140A18(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
            arg0->velZ = 0;
            arg0->velX = 0;
        }
        return;
    }
    ZakoAI_Type1E_OnDamage_801402D8(arg0);
    ZakoAI_Type1E_CheckStun_801401F8(arg0);
    switch (arg0->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk2);
        ZakoAI_Type1E_CheckAppear_80140EE0(arg0);
        break;
    case 11:
        ZakoAI_Type1E_AppearFX_80140B40(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 10;
            arg0->anim = 6;
            arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 0x1E);
            arg0->size = 0xFF;
            arg0->flags.w |= 0x4000000;
            ZakoAI_Type1E_GrowIn_80140C54(arg0);
            D_80145D20_type1EPhase = 0;
            Sound_PlaySE_800878D0(8);
        }
        break;
    case 10:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk0);
        ZakoAI_Type1E_GrowIn_80140C54(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type1E_StartWindUp_80140088(arg0, 1);
            arg0->size = 15;
            arg0->flags.w &= ~0x4000000;
            Zako_EnableCollision_80051DEC(arg0);
            Sound_PlaySE_800878D0(0xC);
        }
        break;
    case 2:
        Zako_MoveTowardPlayer_800555F8(arg0, ZakoAI_Type1E_MoveSpeed_80140358(arg0));
        ZakoAI_Type1E_StayInArea_801409AC(arg0, D_80145D24_type1EPowerTimer);
        ZakoAI_Type1E_StepFrames_8014095C(arg0, 0x17, 0x39);
        if (D_80145D24_type1EPowerTimer != 0) {
            ZakoAI_Type1E_StepFrames_8014095C(arg0, 0x16, 0x38);
            arg0->animFrame++;
            if (((Entry *) arg0->animTable)[arg0->anim].unk2 < arg0->animFrame) {
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
            }
            t = D_80145D24_type1EPowerTimer;
            if (t == 1) {
                arg0->state = 5;
                arg0->anim = 2;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                D_80145D38_type1ECharged = t;
                Sound_PlaySE_800878D0(9);
            }
        } else if (arg0->countdown == 0 || --arg0->countdown == 0) {
            ZakoAI_Type1E_StartWindUp_80140088(arg0, arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk2);
        }
        ZakoAI_Type1E_CheckHit_80140244(arg0);
        break;
    case 5:
        if (arg0->countdown != 0) {
            arg0->countdown--;
        }
        if (arg0->animFrame < ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_TurnToPlayer_8005698C(arg0);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
                if (arg0->animFrame < ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x18) {
                    p = arg0->attach0;
                    TrickCastle_AddFx_8013D54C(2, arg0->slot, p, p, 0);
                }
            }
            ZakoAI_Type1E_FlickerModel_80140554(arg0);
        } else if (arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_LoadModel_80052058(arg0, 0x1E);
        }
        ZakoAI_Type1E_Attack_801403FC(arg0);
        if (ZakoAI_Type1E_CheckHit_80140244(arg0) == 0) {
            ZakoAI_Type1E_StepFrames_8014095C(arg0, 0x3B, 0x62);
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                ZakoAI_Type1E_StartChase_8014006C(arg0);
            }
        }
        break;
    case 7:
        if (arg0->anim == 0) {
            Zako_MoveTowardPlayer_800555F8(arg0, ZakoAI_Type1E_MoveSpeed_80140358(arg0));
            ZakoAI_Type1E_StayInArea_801409AC(arg0, 0);
            ZakoAI_Type1E_StepFrames_8014095C(arg0, 0x17, 0x39);
        }
        if (D_80145D28_type1EFlinch != 0 || ZakoAI_Type1E_CheckHit_80140244(arg0) == 0) {
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                if (arg0->anim == 0) {
                    arg0->anim = 6;
                    arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                } else {
                    arg0->state = 3;
                    arg0->anim = 7;
                    arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                    Obj_Countdown_800558AC(arg0, 0x3C);
                    D_80145D28_type1EFlinch = 0;
                }
            }
        }
        break;
    case 3:
        ZakoAI_Type1E_HandSparks_801403C0(arg0);
        D_80145D24_type1EPowerTimer = 0xF0;
        D_80145D20_type1EPhase = 1;
        if (arg0->anim == 9) {
            Zako_MoveTowardPlayer_800555F8(arg0, 0x14);
            ZakoAI_Type1E_StayInArea_801409AC(arg0, 0);
            arg0->animFrame++;
            if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk2;
                ZakoAI_Type1E_StepFrames_8014095C(arg0, ((Entry *) arg0->animTable)[arg0->anim].unk2 - ((Entry *) arg0->animTable)[arg0->anim].unk0, 0);
            }
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            switch (arg0->anim) {
            case 7:
                arg0->anim = 8;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                break;
            case 8:
                arg0->anim = 9;
                arg0->animFrame = ((Entry *) arg0->animTable)[arg0->anim].unk0;
                break;
            case 9:
                ZakoAI_Type1E_StartChase_8014006C(arg0);
                Obj_Countdown_800558AC(arg0, 0x78);
                D_80145D20_type1EPhase = 0;
                break;
            }
        }
        break;
    case 8:
        ZakoAI_Type1E_CheckHit_80140244(arg0);
        if (D_80145D24_type1EPowerTimer != 0) {
            D_80145D24_type1EPowerTimer = 0x1F;
        }
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type1E_StartChase_8014006C(arg0);
            Obj_Countdown_800558AC(arg0, 0x78);
            D_80145D20_type1EPhase = 0;
            if (D_80145D24_type1EPowerTimer != 0) {
                D_80145D24_type1EPowerTimer = 0;
                Zako_LoadModel_80052058(arg0, 0x1E);
            }
        }
        break;
    case 9:
        arg0->animFrame++;
        ZakoAI_Type1E_StepFrames_8014095C(arg0, 0x12, 1);
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type1E_StartWindUp_80140088(arg0, 1);
        }
        break;
    case 4:
        if (arg0->animFrame == ((Entry *) arg0->animTable)[arg0->anim].unk0 + 0x30) {
            Zako_ShakeCamera_800553EC(arg0, 2);
            Sound_PlaySE_800878D0(0x79);
            for (i = 0; i < 36; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = arg0->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = arg0->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = arg0->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->posX;
            v.y = arg0->posY - 0x20;
            v.z = arg0->posZ;
            Effect_SpawnRings_800702E4(&v, D_800B1DB0, 1, 0, 0);
        }
        if (arg0->animFrame >= ((Entry *) arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type1E_SignalDefeat_80140F5C();
            Zako_Kill_80051EB8(arg0, 1);
        }
        break;
    }
    ZakoAI_Type1E_UpdatePower_80140778(arg0);
}
