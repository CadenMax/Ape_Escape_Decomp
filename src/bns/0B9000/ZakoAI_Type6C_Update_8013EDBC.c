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

extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D0_rand1;
extern u8 D_800B1D08[];

extern void ZakoAI_Type6C_Init_8013ECE8(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type6C_UpdateBonePoints_8013E134(Zako *);
extern void ZakoAI_Type6C_CheckHit_8013EB3C(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type6C_StartLoopSE_8013E22C(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type6C_Emitters_8013E2B0(Zako *, s32);
extern void ZakoAI_Type6C_Hover_8013E948(Zako *);
extern void ZakoAI_Type6C_StartShoot_8013EB00(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void ZakoAI_Type6C_Shoot_8013E994(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type6C_StartMove_8013E8A0(Zako *);
extern s32 ZakoAI_Type6C_MoveToPathPoint_8013E7CC(Zako *, s32);
extern void ZakoAI_Type6C_StopLoopSE_8013E26C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type6C_Brake_8013E740(Zako *);
extern void ZakoAI_Type6C_DyingBlasts_8013DAC8(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern void Effect_SpawnGlow_8006EDD8(Vec3s *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern void ZakoAI_Type6C_DamageEffects_8013EC44(Zako *);

// // A flier with 20 life that waits hidden 0x2B8 below its first path point. When Spike comes within 0x800 and above it, it rises, hovers, and fires two beams from its hands. It then flies to the next path point toward Spike, or backs away from him when he is close, and brakes and fires again. When it dies it spins and blasts before it drops its items.
void ZakoAI_Type6C_Update_8013EDBC(Zako *arg0) {
    Vec3s v;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6C_Init_8013ECE8(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type6C_UpdateBonePoints_8013E134(arg0);
    ZakoAI_Type6C_CheckHit_8013EB3C(arg0);
    switch (arg0->state) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x800) != 0 && D_800EC2C8_playerPosY < arg0->posY) {
            arg0->state = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->size = 15;
            arg0->velY = -0x70;
            arg0->orbitAngle = 0;
            ZakoAI_Type6C_StartLoopSE_8013E22C(arg0);
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        Zako_TurnToPlayer_8005698C(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 0);
        arg0->posY += arg0->velY;
        arg0->velY += 7;
        if (arg0->velY >= 0) {
            arg0->state = 3;
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            ZakoAI_Type6C_StopLoopSE_8013E26C(arg0);
            Obj_PlaySE_80055424(arg0, 0x9F);
        }
        break;
    case 3:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 1);
        Zako_TurnToPlayer_8005698C(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type6C_StartShoot_8013EB00(arg0);
            Zako_EnableCollision_80051DEC(arg0);
        }
        break;
    case 4:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 1);
        Zako_TurnToPlayer_8005698C(arg0);
        ZakoAI_Type6C_Shoot_8013E994(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 5;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 5:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 1);
        Zako_TurnToPlayer_8005698C(arg0);
        ZakoAI_Type6C_StartMove_8013E8A0(arg0);
        break;
    case 6:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 0);
        ZakoAI_Type6C_MoveToPathPoint_8013E7CC(arg0, 0x5A);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 7;
            if ((arg0->flags.w >> 6) & 1) {
                arg0->anim = 8;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            } else {
                arg0->anim = 5;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
        }
        break;
    case 7:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 0);
        if (ZakoAI_Type6C_MoveToPathPoint_8013E7CC(arg0, 0x5A) != 0) {
            arg0->state = 8;
            if ((arg0->flags.w >> 6) & 1) {
                arg0->anim = 9;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            } else {
                arg0->anim = 6;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
            ZakoAI_Type6C_StopLoopSE_8013E26C(arg0);
            Obj_PlaySE_80055424(arg0, 0x9F);
        }
        break;
    case 8:
        ZakoAI_Type6C_Hover_8013E948(arg0);
        ZakoAI_Type6C_Brake_8013E740(arg0);
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type6C_StartShoot_8013EB00(arg0);
        }
        break;
    case 9:
        ZakoAI_Type6C_Emitters_8013E2B0(arg0, 1);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type6C_StartMove_8013E8A0(arg0);
            arg0->unk8F = 0x3C;
        }
        break;
    case 10:
        arg0->flags.bits.rotMode = 1;
        arg0->rotX = (arg0->rotX + 3) % 0x1000;
        arg0->rotZ = (arg0->rotZ + 5) % 0x1000;
        if (((Entry *)arg0->animTable)[arg0->anim].unk0 + 3 < arg0->animFrame) {
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
            ZakoAI_Type6C_Emitters_8013E2B0(arg0, 0);
        }
        ZakoAI_Type6C_DyingBlasts_8013DAC8(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            Zako_Kill_80051EB8(arg0, 1);
            Zako_DropItems_8005218C(arg0);
            Obj_PlaySE_80055424(arg0, 0x6E);
            v.x = arg0->posX;
            v.y = arg0->posY - 200;
            v.z = arg0->posZ;
            Effect_SpawnGlow_8006EDD8(&v, 0, 800, 8);
            v.y -= 0x80;
            Effect_SpawnRings_800702E4(&v, D_800B1D08, 1, 8, 0);
        }
        break;
    }
    ZakoAI_Type6C_DamageEffects_8013EC44(arg0);
}
