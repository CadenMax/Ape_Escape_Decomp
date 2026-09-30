#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern u16 D_800EC2FE_playerState;
extern u8 D_800B4E48_playerBodyPoint[];
extern u8 D_80141158_type09HitChunks[];
extern u8 D_800B1CB4[];
extern u8 D_80141150_type09SlidePuffFx[];

extern void ZakoAI_Type09_Init_8013DD5C(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type09_FootDust_8013D7AC(Zako *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern s32 Zako_IsSpikeInBoxXZ_80057084(Zako *, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type09_FootstepShake_8013DD04(Zako *, s32, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 ZakoAI_Type09_CheckAttack_8013DA9C(Zako *);
extern s32 ZakoAI_Type09_CheckHit_8013D100(Zako *);
extern void ZakoAI_Type09_CheckReturnHome_8013D578(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type09_BlendToAnim_8013D9EC(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Effect_SpawnChunks_80070310(void *, void *);
extern void Effect_Spawn_80069918(s32, void *);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
extern void ZakoAI_Type09_Knockback_8013DB2C(Zako *);
extern void ZakoAI_Type09_SlideUntilCrash_8013D5BC(Zako *);
extern void ZakoAI_Type09_Skid_8013D4B8(Zako *);
extern s32 ZakoAI_Type09_PlayerOutOfRange_8013D520(Zako *);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s32);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type09_SelectModel_8013D904(Zako *);
extern void Effect_SpawnFrom_8006974C(s32, Vec3s *, void *, s32);

// // A brawler. It sleeps until Spike comes close, then chases and punches him. A hit from Spike throws it back, and it slides and spins until it hits a ledge or its area edge and crashes (shockwave, camera shake). States 12, 13 and 17 (a 120-frame down time that resets life to 3) are never entered from this module. In the punch state, a kind-6 contact on frames 25 and 38 (outside player states 0x1D0-0x210) spawns chunks and effect 0x112 at D_800B4E48_playerBodyPoint.
void ZakoAI_Type09_Update_8013DE5C(Zako *arg0) {
    Vec3s v;
    s32 d;
    s32 r;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type09_Init_8013DD5C(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->anim == 2) {
        arg0->turnSpeed = 0x2D;
    } else {
        arg0->turnSpeed = 0x16;
    }
    ZakoAI_Type09_FootDust_8013D7AC(arg0, arg0->attach0);
    switch (arg0->state) {
    case 1:
        if (arg0->loopSE == -1) {
            arg0->loopSE = Sound_AddLoopEntry_8008850C(0x70B3, 0x1000, &arg0->posX);
        }
        if (Zako_IsSpikeInBoxXZ_80057084(arg0, arg0->areaRadius) != 0) {
            arg0->state = 2;
            arg0->anim = 5;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            if (arg0->loopSE != -1) {
                Sound_FreeLoopSlot_800881F8(arg0->loopSE);
            }
            arg0->loopSE = -1;
            Obj_PlaySE_80055424(arg0, 0xB4);
        }
        break;
    case 2:
        arg0->animFrame++;
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 3:
        ZakoAI_Type09_FootstepShake_8013DD04(arg0, 0x10, 0x38);
        Zako_ChasePlayer_80055C20(arg0, 5);
        Obj_ApplyVelocity_80055510(arg0);
        if (ZakoAI_Type09_CheckAttack_8013DA9C(arg0) == 0 && ZakoAI_Type09_CheckHit_8013D100(arg0) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (Zako_IsSpikeInBoxXZ_80057084(arg0, 0x600) != 0) {
                arg0->state = 18;
                arg0->anim = 15;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
            ZakoAI_Type09_CheckReturnHome_8013D578(arg0);
        }
        break;
    case 18:
        Zako_ChasePlayer_80055C20(arg0, 5);
        Obj_ApplyVelocity_80055510(arg0);
        if (ZakoAI_Type09_CheckAttack_8013DA9C(arg0) == 0 && ZakoAI_Type09_CheckHit_8013D100(arg0) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 4;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 4:
        ZakoAI_Type09_FootstepShake_8013DD04(arg0, 9, 0x10);
        Zako_ChasePlayer_80055C20(arg0, 0x1E);
        Obj_ApplyVelocity_80055510(arg0);
        ZakoAI_Type09_CheckAttack_8013DA9C(arg0);
        ZakoAI_Type09_CheckHit_8013D100(arg0);
        ZakoAI_Type09_CheckReturnHome_8013D578(arg0);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(arg0);
        if (ZakoAI_Type09_CheckHit_8013D100(arg0) == 0) {
            if (arg0->anim != 3) {
                ZakoAI_Type09_BlendToAnim_8013D9EC(arg0, 3);
            } else {
                d = arg0->animFrame - ((Entry *)arg0->animTable)[arg0->anim].unk0;
                if (d == 20 || d == 33) {
                    Obj_PlaySE_80055424(arg0, 0x6D);
                }
                if (d == 24 || d == 37) {
                    Zako_AddHitSphereNear_80058240(arg0, 200, arg0->posX + ((arg0->dir.vx * 125) >> 10), arg0->posY - arg0->viewRadius / 2,
                                  arg0->posZ + ((arg0->dir.vz * 125) >> 10), arg0->attack, arg0->collFlags);
                }
                if ((d == 25 || d == 38) && (arg0->contact >> 28) == 6 && (D_800EC2FE_playerState < 0x1D0 || D_800EC2FE_playerState > 0x210)) {
                    Effect_SpawnChunks_80070310(D_800B4E48_playerBodyPoint, D_80141158_type09HitChunks);
                    Effect_Spawn_80069918(0x112, D_800B4E48_playerBodyPoint);
                    Effect_SpawnRings_800702E4(D_800B4E48_playerBodyPoint, D_800B1CB4, 1, 0, &arg0->dir);
                }
                if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
                    arg0->state = 14;
                    arg0->anim = 1;
                    arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                }
            }
        }
        break;
    case 14:
        if (ZakoAI_Type09_CheckHit_8013D100(arg0) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 6:
        if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk2 && arg0->anim != 7) {
            arg0->anim = 7;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        ZakoAI_Type09_Knockback_8013DB2C(arg0);
        break;
    case 7:
        ZakoAI_Type09_SlideUntilCrash_8013D5BC(arg0);
        break;
    case 8:
        ZakoAI_Type09_Skid_8013D4B8(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->radius = 0x118;
            arg0->state = 9;
            arg0->anim = 10;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 9:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 10;
            arg0->anim = 9;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 10:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 11:
        if (arg0->anim == 0) {
            ZakoAI_Type09_FootstepShake_8013DD04(arg0, 0x10, 0x38);
            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(arg0) == 0) {
                arg0->state = 18;
                arg0->anim = 15;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            } else {
                Zako_WalkToXZ_80055AC0(arg0, arg0->homeX, arg0->homeZ, 5);
            }
        } else {
            Zako_WalkToXZ_80055AC0(arg0, arg0->homeX, arg0->homeZ, 0x1E);
        }
        Obj_ApplyVelocity_80055510(arg0);
        if (Math_InSquareXZ_80056E9C(arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ, 200) != 0) {
            arg0->state = 20;
        }
        ZakoAI_Type09_CheckHit_8013D100(arg0);
        break;
    case 20:
        Obj_ApplyVelocity_80055510(arg0);
        ZakoAI_Type09_CheckHit_8013D100(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(arg0) != 0) {
                arg0->state = 19;
                arg0->anim = 5;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk2 - 1;
            } else {
                arg0->state = 3;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
        }
        break;
    case 19:
        arg0->animFrame -= 2;
        if (arg0->animFrame <= ((Entry *)arg0->animTable)[arg0->anim].unk0) {
            arg0->state = 1;
            arg0->anim = 4;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 12:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->radius = 0x118;
            arg0->state = 13;
            arg0->anim = 12;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 0x78);
        }
        break;
    case 13:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 17;
            arg0->anim = 13;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->life = 3;
            Obj_PlaySE_80055424(arg0, 0xB4);
        }
        break;
    case 17:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 9;
            arg0->anim = 10;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    }
    ZakoAI_Type09_SelectModel_8013D904(arg0);
    if (arg0->anim == 12 || arg0->anim == 8) {
        r = D_800EC410_game.frame & 3;
        v.x = arg0->posX + arg0->dir.vx / 16;
        v.y = arg0->posY - 0x1B8;
        v.z = arg0->posZ + arg0->dir.vz / 16;
        if (r == 0) {
            Effect_SpawnFrom_8006974C(200, &v, D_80141150_type09SlidePuffFx, 0);
        } else if (r == 2) {
            Effect_SpawnFrom_8006974C(201, &v, D_80141150_type09SlidePuffFx, 0);
        }
    }
}
