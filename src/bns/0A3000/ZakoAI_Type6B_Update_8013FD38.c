#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144650_type6BDropCount;
extern u8 D_800E7861_zakoGenLive;

extern void ZakoAI_Type6B_Init_8013FBDC(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type6B_DamageEffects_8013F718(Zako *);
extern s32 ZakoAI_Type6B_CheckHit_8013F8BC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type6B_DyingBlasts_8013DAC8(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type6B_Explode_8013F850(Zako *);
extern void ZakoAI_Type6B_UpdateParts_8013ECCC(Zako *);
extern void ZakoAI_Type6B_Remove_8013F800(Zako *);
extern s32 Player_WithinXZ_80057114(s16, s16, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type6B_LandingDust_8013E990(Zako *);
extern s32 ZakoAI_Type6B_ChooseAttack_8013F318(Zako *);
extern void ZakoAI_Type6B_FireMissile_8013F390(Zako *, s32, s32);
extern s32 ZakoAI_Type6B_CheckPlayerClose_8013FAD4(Zako *);
extern void ZakoAI_Type6B_FireShots_8013F4C8(Zako *);
extern void ZakoAI_Type6B_EmitPuff_8013F630(Zako *);
extern void ZakoAI_Type6B_StopLoopSE_8013F1B0(Zako *);
extern void ZakoAI_Type6B_AddBodyHitSphere_8013FB24(Zako *);

// // A big shooter that waits high above its home (posY - 0xBB8). Each one counts itself into D_80144650_type6BDropCount when Spike comes near, and they all drop together once the count reaches D_800E7861_zakoGenLive. It fires missiles (state 7), shots (state 9) or, up close, smoke puffs (state 10). When the last one is removed, Gimmick_Signal(0xF, 0x1E, 0) advances spawn entry 0x1E.
void ZakoAI_Type6B_Update_8013FD38(Zako *arg0) {
    s32 d;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6B_Init_8013FBDC(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type6B_DamageEffects_8013F718(arg0);
    if (ZakoAI_Type6B_CheckHit_8013F8BC(arg0) != 0) {
        return;
    }
    Zako_TurnToPlayer_8005698C(arg0);
    switch (arg0->state) {
    case 12:
        if (((Entry *)arg0->animTable)[arg0->anim].unk0 + 3 < arg0->animFrame) {
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        ZakoAI_Type6B_DyingBlasts_8013DAC8(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type6B_Explode_8013F850(arg0);
        }
        break;
    case 13:
        ZakoAI_Type6B_UpdateParts_8013ECCC(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type6B_Remove_8013F800(arg0);
        }
        break;
    case 1:
        if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, 0x800) != 0) {
            if (((arg0->homeY - D_800EC2C8_playerPosY) < 0 ? -(arg0->homeY - D_800EC2C8_playerPosY) : (arg0->homeY - D_800EC2C8_playerPosY)) < 200) {
                D_80144650_type6BDropCount++;
                arg0->state = 2;
            }
        }
        break;
    case 2:
        if (D_80144650_type6BDropCount == D_800E7861_zakoGenLive) {
            arg0->state = 3;
            arg0->anim = 12;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->size = 12;
            arg0->velY = 0;
            Zako_EnableCollision_80051DEC(arg0);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(arg0);
        arg0->velY += 7;
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk0 + 0x28);
        if (Zako_FallToGround_800564AC(arg0) != 0) {
            arg0->state = 5;
            Obj_PlaySE_80055424(arg0, 0x4B);
            Obj_PlaySE_80055424(arg0, 0x8D);
            ZakoAI_Type6B_LandingDust_8013E990(arg0);
        }
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame < ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            break;
        }
        arg0->state = 4;
        arg0->anim = 0;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        break;
    case 4:
        ZakoAI_Type6B_ChooseAttack_8013F318(arg0);
        break;
    case 11:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 && ZakoAI_Type6B_ChooseAttack_8013F318(arg0) == 0) {
            arg0->state = 4;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        }
        break;
    case 6:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 7;
            arg0->anim = 10;
            arg0->animFrame = ((Entry *)arg0->animTable)[10].unk0;
        }
        break;
    case 7:
        ZakoAI_Type6B_FireMissile_8013F390(arg0, 0, 0);
        ZakoAI_Type6B_FireMissile_8013F390(arg0, 4, 0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 && ZakoAI_Type6B_CheckPlayerClose_8013FAD4(arg0) == 0) {
            arg0->state = 8;
            Obj_Countdown_800558AC(arg0, 0x14);
        }
        break;
    case 8:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk0);
        if (ZakoAI_Type6B_CheckPlayerClose_8013FAD4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 11;
            arg0->anim = 11;
            arg0->animFrame = ((Entry *)arg0->animTable)[11].unk0;
        }
        break;
    case 9:
        ZakoAI_Type6B_FireShots_8013F4C8(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 - 1) {
            arg0->unkDD = 1;
            arg0->state = 11;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        }
        break;
    case 10:
        ZakoAI_Type6B_EmitPuff_8013F630(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->anim == 5) {
                arg0->anim = 6;
                arg0->animFrame = ((Entry *)arg0->animTable)[6].unk0;
            } else {
                arg0->state = 11;
                arg0->anim = 7;
                arg0->animFrame = ((Entry *)arg0->animTable)[7].unk0;
                ZakoAI_Type6B_StopLoopSE_8013F1B0(arg0);
            }
        }
        break;
    }
    ZakoAI_Type6B_AddBodyHitSphere_8013FB24(arg0);
}
