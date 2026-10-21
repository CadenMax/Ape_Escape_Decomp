#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144650_type6BDropCount;
extern u8 D_800E7861_zakoGenLive;

extern void ZakoAI_Type6B_Init_8013FBDC(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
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
extern void ZakoAI_Type6B_LandingRing_8013E990(Zako *);
extern s32 ZakoAI_Type6B_ChooseAttack_8013F318(Zako *);
extern void ZakoAI_Type6B_FireMissile_8013F390(Zako *, s32, s32);
extern s32 ZakoAI_Type6B_CheckPlayerClose_8013FAD4(Zako *);
extern void ZakoAI_Type6B_FireShots_8013F4C8(Zako *);
extern void ZakoAI_Type6B_EmitPuff_8013F630(Zako *);
extern void ZakoAI_Type6B_StopLoopSE_8013F1B0(Zako *);
extern void ZakoAI_Type6B_AddBodyHitSphere_8013FB24(Zako *);

// A big shooter that waits high above its home (posY - 0xBB8). Each one counts itself into D_80144650_type6BDropCount when Spike comes near, and they all drop together once the count reaches D_800E7861_zakoGenLive. It fires missiles (state 7) or shots (state 9); when CheckHit sees flag bit 20 with Spike within 1000 it emits puffs instead (state 10). When the last one is removed, Mechanism_Signal(0xF, 0x1E, 0) advances spawn entry 0x1E.
void ZakoAI_Type6B_Update_8013FD38(Zako *z) {
    s32 d;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6B_Init_8013FBDC(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6B_DamageEffects_8013F718(z);

    if (ZakoAI_Type6B_CheckHit_8013F8BC(z) != 0) {
        return;
    }

    Zako_TurnToPlayer_8005698C(z);

    switch (z->state) {
    case 12:
        if (((Entry *)z->animTable)[z->anim].start + 3 < z->animFrame) {
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        ZakoAI_Type6B_DyingBlasts_8013DAC8(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6B_Explode_8013F850(z);
        }
        break;
    case 13:
        ZakoAI_Type6B_UpdateParts_8013ECCC(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6B_Remove_8013F800(z);
        }
        break;
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x800) != 0) {
            if (((z->homeY - D_800EC2C8_playerPosY) < 0 ? -(z->homeY - D_800EC2C8_playerPosY) : (z->homeY - D_800EC2C8_playerPosY)) < 200) {
                D_80144650_type6BDropCount++;
                z->state = 2;
            }
        }
        break;
    case 2:
        if (D_80144650_type6BDropCount == D_800E7861_zakoGenLive) {
            z->state = 3;
            z->anim = 12;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->size = 12;
            z->velY = 0;
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        z->velY += 7;
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].start + 0x28);

        if (Zako_FallToGround_800564AC(z) != 0) {
            z->state = 5;
            Obj_PlaySE_80055424(z, 0x4B);
            Obj_PlaySE_80055424(z, 0x8D);
            ZakoAI_Type6B_LandingRing_8013E990(z);
        }
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame < ((Entry *)z->animTable)[z->anim].end) {
            break;
        }

        z->state = 4;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        break;
    case 4:
        ZakoAI_Type6B_ChooseAttack_8013F318(z);
        break;
    case 11:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end && ZakoAI_Type6B_ChooseAttack_8013F318(z) == 0) {
            z->state = 4;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
        }
        break;
    case 6:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 7;
            z->anim = 10;
            z->animFrame = ((Entry *)z->animTable)[10].start;
        }
        break;
    case 7:
        ZakoAI_Type6B_FireMissile_8013F390(z, 0, 0);
        ZakoAI_Type6B_FireMissile_8013F390(z, 4, 0);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end && ZakoAI_Type6B_CheckPlayerClose_8013FAD4(z) == 0) {
            z->state = 8;
            Obj_Countdown_800558AC(z, 0x14);
        }
        break;
    case 8:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].start);

        if (ZakoAI_Type6B_CheckPlayerClose_8013FAD4(z) == 0 && Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 11;
            z->anim = 11;
            z->animFrame = ((Entry *)z->animTable)[11].start;
        }
        break;
    case 9:
        ZakoAI_Type6B_FireShots_8013F4C8(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 1) {
            z->unkDD = 1;
            z->state = 11;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
        }
        break;
    case 10:
        ZakoAI_Type6B_EmitPuff_8013F630(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim == 5) {
                z->anim = 6;
                z->animFrame = ((Entry *)z->animTable)[6].start;
            } else {
                z->state = 11;
                z->anim = 7;
                z->animFrame = ((Entry *)z->animTable)[7].start;
                ZakoAI_Type6B_StopLoopSE_8013F1B0(z);
            }
        }
        break;
    }

    ZakoAI_Type6B_AddBodyHitSphere_8013FB24(z);
}
