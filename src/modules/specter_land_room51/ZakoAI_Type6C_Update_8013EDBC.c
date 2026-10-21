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

extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D0_rand1;
extern u8 D_800B1D08_ringTemplate1[];

extern void ZakoAI_Type6C_Init_8013ECE8(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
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

// A flier with 20 life that waits 0x2B8 below its first path point. When Spike comes within 0x800 (x/z) and is higher than it, it rises, hovers, and fires two beams from bone points 0 and 1. It then flies to the neighbouring path point on Spike's side, or, when he is within 0x800, to the one away from him, and brakes and fires again. When it dies it spins and blasts for 60 frames before it drops its items.
void ZakoAI_Type6C_Update_8013EDBC(Zako *z) {
    Vec3s pos;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6C_Init_8013ECE8(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6C_UpdateBonePoints_8013E134(z);
    ZakoAI_Type6C_CheckHit_8013EB3C(z);

    switch (z->state) {
    case 1:
        if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0 && D_800EC2C8_playerPosY < z->posY) {
            z->state = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->size = 15;
            z->velY = -0x70;
            z->orbitAngle = 0;
            ZakoAI_Type6C_StartLoopSE_8013E22C(z);
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        z->posY += z->velY;
        z->velY += 7;
        if (z->velY >= 0) {
            z->state = 3;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Obj_PlaySE_80055424(z, 0x9F);
        }
        break;
    case 3:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartShoot_8013EB00(z);
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 4:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_Shoot_8013E994(z);

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 5:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6C_StartMove_8013E8A0(z);
        break;
    case 6:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        ZakoAI_Type6C_MoveToPathPoint_8013E7CC(z, 0x5A);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 7;

            if ((z->flags.w >> 6) & 1) {
                z->anim = 8;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else {
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 7:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);

        if (ZakoAI_Type6C_MoveToPathPoint_8013E7CC(z, 0x5A) != 0) {
            z->state = 8;

            if ((z->flags.w >> 6) & 1) {
                z->anim = 9;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else {
                z->anim = 6;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }

            ZakoAI_Type6C_StopLoopSE_8013E26C(z);
            Obj_PlaySE_80055424(z, 0x9F);
        }
        break;
    case 8:
        ZakoAI_Type6C_Hover_8013E948(z);
        ZakoAI_Type6C_Brake_8013E740(z);
        ZakoAI_Type6C_Emitters_8013E2B0(z, 0);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartShoot_8013EB00(z);
        }
        break;
    case 9:
        ZakoAI_Type6C_Emitters_8013E2B0(z, 1);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6C_StartMove_8013E8A0(z);
            z->unk8F = 0x3C;
        }
        break;
    case 10:
        z->flags.bits.rotMode = 1;
        z->rotX = (z->rotX + 3) % 0x1000;
        z->rotZ = (z->rotZ + 5) % 0x1000;

        if (((Entry *)z->animTable)[z->anim].start + 3 < z->animFrame) {
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
            ZakoAI_Type6C_Emitters_8013E2B0(z, 0);
        }

        ZakoAI_Type6C_DyingBlasts_8013DAC8(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Zako_Kill_80051EB8(z, 1);
            Zako_DropItems_8005218C(z);
            Obj_PlaySE_80055424(z, 0x6E);
            pos.x = z->posX;
            pos.y = z->posY - 200;
            pos.z = z->posZ;
            Effect_SpawnGlow_8006EDD8(&pos, 0, 800, 8);
            pos.y -= 0x80;
            Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, 8, 0);
        }
        break;
    }

    ZakoAI_Type6C_DamageEffects_8013EC44(z);
}
