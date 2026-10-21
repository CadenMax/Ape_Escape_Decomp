#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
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
extern u8 D_800B1CB4_ringTemplates[];
extern u8 D_80141150_type09HeadStarEffect[];

extern void ZakoAI_Type09_Init_8013DD5C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type09_MouthPuff_8013D7AC(Zako *, s32);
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
extern void ZakoAI_Type09_FinishOrRewindToAnim_8013D9EC(Zako *, s32);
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

// Lead, not proof: room 0x23's letter (message 28, PAL .bin 0x2A62AA / 0x2A62DE) says an ice column breaks if
// something heavy is launched into it. Room 0x23 has three type 0x09 (zako slots 0-2 in build/runtime/room-23.state); its
// five Breakables (objects 0x12-0x16, 0x400 tall) have unk8[0] = 1, so only contact codes (& 0xFF00) == 0x800
// break them, and the crash sphere of ZakoAI_Type09_SlideUntilCrash_8013D5BC (Zako_AddHitSphereAttack800_8005838C) is attack 0x800.
// It waits with a loop SE (0x70B3) until Spike is inside its area box, then chases him; state 5 swings a hit sphere ahead of it on anim 3 frames 24 and 37. A hit puts it into knockback (state 6), then SlideUntilCrash (state 7) until the ground 200 units ahead differs from homeY by more than 200 (a step up or a drop) or it leaves its area. Nothing in this module sets state 12, so 12, 13 and 17 (a 120-frame down time that resets life to 3) are not reached from here. In the punch state, a kind-6 contact on frames 25 and 38 (outside player states 0x1D0-0x210) spawns chunks, effect 0x112 and rings at D_800B4E48_playerBodyPoint.
void ZakoAI_Type09_Update_8013DE5C(Zako *z) {
    Vec3s v;
    s32 frame;
    s32 phase;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type09_Init_8013DD5C(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->anim == 2) {
        z->turnSpeed = 0x2D;
    } else {
        z->turnSpeed = 0x16;
    }

    ZakoAI_Type09_MouthPuff_8013D7AC(z, z->attach0);

    switch (z->state) {
    case 1:
        if (z->loopSE == -1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70B3, 0x1000, &z->posX);
        }

        if (Zako_IsSpikeInBoxXZ_80057084(z, z->areaRadius) != 0) {
            z->state = 2;
            z->anim = 5;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;

            if (z->loopSE != -1) {
                Sound_FreeLoopSlot_800881F8(z->loopSE);
            }

            z->loopSE = -1;
            Obj_PlaySE_80055424(z, 0xB4);
        }
        break;
    case 2:
        z->animFrame++;
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 3:
        ZakoAI_Type09_FootstepShake_8013DD04(z, 0x10, 0x38);
        Zako_ChasePlayer_80055C20(z, 5);
        Obj_ApplyVelocity_80055510(z);

        if (ZakoAI_Type09_CheckAttack_8013DA9C(z) == 0 && ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (Zako_IsSpikeInBoxXZ_80057084(z, 0x600) != 0) {
                z->state = 18;
                z->anim = 15;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }

            ZakoAI_Type09_CheckReturnHome_8013D578(z);
        }
        break;
    case 18:
        Zako_ChasePlayer_80055C20(z, 5);
        Obj_ApplyVelocity_80055510(z);

        if (ZakoAI_Type09_CheckAttack_8013DA9C(z) == 0 && ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 4:
        ZakoAI_Type09_FootstepShake_8013DD04(z, 9, 0x10);
        Zako_ChasePlayer_80055C20(z, 0x1E);
        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type09_CheckAttack_8013DA9C(z);
        ZakoAI_Type09_CheckHit_8013D100(z);
        ZakoAI_Type09_CheckReturnHome_8013D578(z);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (ZakoAI_Type09_CheckHit_8013D100(z) == 0) {
            if (z->anim != 3) {
                ZakoAI_Type09_FinishOrRewindToAnim_8013D9EC(z, 3);
            } else {
                frame = z->animFrame - ((Entry *)z->animTable)[z->anim].start;
                if (frame == 20 || frame == 33) {
                    Obj_PlaySE_80055424(z, 0x6D);
                }

                if (frame == 24 || frame == 37) {
                    Zako_AddHitSphereNear_80058240(z, 200, z->posX + ((z->dir.vx * 125) >> 10), z->posY - z->height / 2,
                                  z->posZ + ((z->dir.vz * 125) >> 10), z->attack, z->collFlags);
                }

                if ((frame == 25 || frame == 38) && (z->contact >> 28) == 6 && (D_800EC2FE_playerState < 0x1D0 || D_800EC2FE_playerState > 0x210)) {
                    Effect_SpawnChunks_80070310(D_800B4E48_playerBodyPoint, D_80141158_type09HitChunks);
                    Effect_Spawn_80069918(0x112, D_800B4E48_playerBodyPoint);
                    Effect_SpawnRings_800702E4(D_800B4E48_playerBodyPoint, D_800B1CB4_ringTemplates, 1, 0, &z->dir);
                }

                if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
                    z->state = 14;
                    z->anim = 1;
                    z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                }
            }
        }
        break;
    case 14:
        if (ZakoAI_Type09_CheckHit_8013D100(z) == 0 && z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 6:
        if (z->animFrame == ((Entry *)z->animTable)[z->anim].end && z->anim != 7) {
            z->anim = 7;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        ZakoAI_Type09_Knockback_8013DB2C(z);
        break;
    case 7:
        ZakoAI_Type09_SlideUntilCrash_8013D5BC(z);
        break;
    case 8:
        ZakoAI_Type09_Skid_8013D4B8(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->radius = 0x118;
            z->state = 9;
            z->anim = 10;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 9:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 10;
            z->anim = 9;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 10:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 11:
        if (z->anim == 0) {
            ZakoAI_Type09_FootstepShake_8013DD04(z, 0x10, 0x38);

            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) == 0) {
                z->state = 18;
                z->anim = 15;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            } else {
                Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 5);
            }
        } else {
            Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 0x1E);
        }

        Obj_ApplyVelocity_80055510(z);

        if (Math_InSquareXZ_80056E9C(z->homeX - z->posX, z->homeZ - z->posZ, 200) != 0) {
            z->state = 20;
        }

        ZakoAI_Type09_CheckHit_8013D100(z);
        break;
    case 20:
        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type09_CheckHit_8013D100(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) != 0) {
                z->state = 19;
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                z->animFrame = ((Entry *)z->animTable)[z->anim].end - 1;
            } else {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 19:
        z->animFrame -= 2;
        if (z->animFrame <= ((Entry *)z->animTable)[z->anim].start) {
            z->state = 1;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 12:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->radius = 0x118;
            z->state = 13;
            z->anim = 12;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x78);
        }
        break;
    case 13:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 17;
            z->anim = 13;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->life = 3;
            Obj_PlaySE_80055424(z, 0xB4);
        }
        break;
    case 17:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 9;
            z->anim = 10;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    }

    ZakoAI_Type09_SelectModel_8013D904(z);

    if (z->anim == 12 || z->anim == 8) {
        phase = D_800EC410_game.frame & 3;
        v.x = z->posX + z->dir.vx / 16;
        v.y = z->posY - 0x1B8;
        v.z = z->posZ + z->dir.vz / 16;

        if (phase == 0) {
            Effect_SpawnFrom_8006974C(200, &v, D_80141150_type09HeadStarEffect, 0);
        } else if (phase == 2) {
            Effect_SpawnFrom_8006974C(201, &v, D_80141150_type09HeadStarEffect, 0);
        }
    }
}
