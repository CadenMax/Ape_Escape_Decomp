#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s32 x;                              // 0x00 shape position x
    s32 y;                              // 0x04 shape position y
    s32 z;                              // 0x08 shape position z
    u8 padC[0x24 - 0xC];
    u16 unk24;
    u16 flags;                          // 0x26 shape flags (CollisionShape.flags)
} Obj;

typedef struct {
    u8 pad0[8];
    SVECTOR v8;
    SVECTOR v10;
    VECTOR v18;
} Scr;

typedef struct {
    u16 speed;                          // 0x00 knockback speed
    u16 angle;                          // 0x02 knockback elevation angle
} Pair;

extern s16 D_800EC38A_playerHurtTimer;
extern Player D_800EC2A0_player;
extern s16 D_800F4E8E_playerBlink;
extern u8 D_800EC390_playerHurtLatch;
extern Game D_800EC410_game;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800EC38F_playerKnockbackHits;
extern s16 D_800EC388_playerCookies;
extern s32 D_800B0344_contactVelScale[];
extern Pair D_800B0330_contactKnockback[];

extern void Player_SetState_80064268(s32);
extern void Player_PlaySE_800689CC(s32);
extern void Player_GroundImpact_8006BFE4(void);
extern void Player_SetMode_8007B3D4(s32);
extern Obj *Collision_GetShape_800721D0(s32);
extern void VectorNormalS(VECTOR *, SVECTOR *);
extern void Camera_EndRadarView_80048768(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Camera_ExitLook_80048450(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Player_Damage_8005E720(s32);
extern void PlayerAct_ClimbJumpOff_800663B8(void);
extern void PlayerAct_SegmentLetGo_80066494(void);
extern void PlayerAct_StartBlink_80066078(void);
extern void Player_HitFlash_8006C320(void);
extern void Player_StartHurtEffect_8006C348(s32);
extern void Player_SpawnSwimKnockbackEffect_8006C264(void);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Camera_Shake_80048A20(s32);

s32 Player_HandleContact_80067028(void) {
    Scr *scr = (Scr *)0x1F800000;
    Player *c;
    Obj *o;
    CameraCtl *m;
    s32 n;
    s32 t;
    u16 s5;
    u16 s6;
    s32 k;
    s32 s1;
    s32 s2; s32 s3;
    s32 a; s32 a_g6;
    s32 b;
    s32 a_g2, b_g2;
    s32 a_g3, b_g3;
    s32 a_g4, b_g4;
    s32 a_g5, b_g5;
    u32 k2;

    t = D_800EC38A_playerHurtTimer - 1;
    if (t >= 0) {
        if (t < 0x97) {
            n = t;
        } else {
            n = 0x96;
        }
    } else {
        n = 0;
    }

    D_800EC2A0_player.hurtTimer = n;

    if (D_800EC2A0_player.state == 0x4D) {
        if (--D_800EC2A0_player.hazardTimer == 0) {
            D_800EC2A0_player.velY = 0xFFF80000;
            Player_SetState_80064268(0x2B);
            Player_PlaySE_800689CC(0xB);
            Player_GroundImpact_8006BFE4();
        }

        return 0;
    }

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xD0 || D_800EC2A0_player.state == 0x4C || D_800EC2A0_player.state == 0x22 || D_800F4E8E_playerBlink > 0) {
        D_800EC390_playerHurtLatch = 0;
        return 0;
    }

    if (D_800EC410_game.playerMode == 0xA) {
        switch (D_800EC2A0_player.contact >> 28) {
        case 4:
        case 5:
        case 11:
            Player_SetMode_8007B3D4(0);
            break;
        }
    }

    c = &D_800EC2A0_player;
    if (c->cookies <= 0) {
        return 0;
    }

    switch (c->contact >> 28) {
    default:
        c->hurtLatch = 0;
        return 0;
    case 4:
    case 5:
        if ((c->area >> 12) == 1) {
            return 0;
        }

        if (c->groundY < c->posY + 0x20) {
            return 0;
        }

        o = Collision_GetShape_800721D0((u16)c->contact & 0xFFF);
        scr->v18.vx = o->x - c->posX;
        scr->v18.vy = 0;
        scr->v18.vz = o->z - c->posZ;
        VectorNormalS(&scr->v18, &scr->v8);
        { s32 x = scr->v8.vx; s32 z;
        c->accelY = 0;
        z = scr->v8.vz;
        c->accelX = -(x << 3);
        c->accelZ = -(z << 3); }

        if (c->state == 0x24) {
            goto ret0;
        }

        c->velY = 0;
        Player_SetState_80064268(0x24);
        return 0;
    case 11:
        break;
    }

    o = Collision_GetShape_800721D0((u16)c->contact & 0xFFF);
    m = &D_800E6990_cameraCtl;
    s5 = o->flags;
    s6 = o->unk24;

    if (m->radarView == 1) {
        Camera_EndRadarView_80048768();
    }

    if (m->slingshotAim == 1) {
        Camera_EndSlingshotAim_8004B530();
    }

    if (m->lookMode == 1) {
        Camera_ExitLook_80048450();
    }

    switch (s6 & 0xFF00) {
    case 0x600:
        Player_SetState_80064268(0x2F);
        Sound_PlaySE_800878D0(0x4A);
        Pad_Vibrate_8001418C(0, 1, 5);
        goto r2;
    case 0xA00:
        if ((c->stateFlags & 0xF0) == 0xD0 || c->state == 0x4C) {
            return 1;
        }

        c->squashTimer = 0x3C;
        Player_Damage_8005E720(1);
        Pad_Vibrate_8001418C(1, 0xF0, 5);

        switch (D_800EC410_game.playerMode) {
        case 6:
            if (c->cookies <= 0) {
                PlayerAct_SegmentLetGo_80066494();
            }

            PlayerAct_StartBlink_80066078();
            Player_PlaySE_800689CC(8);
            goto r2;
        case 5:
            if (c->cookies <= 0) {
                PlayerAct_ClimbJumpOff_800663B8();
            }

            PlayerAct_StartBlink_80066078();
            Player_PlaySE_800689CC(8);
            goto r2;
        }

        Player_GroundImpact_8006BFE4();
        Player_SetState_80064268(0x4B);
        Sound_PlaySE_800878D0(0x42);
        Player_PlaySE_800689CC(9);
        goto r1;
    case 0xB00:
        Player_SetMode_8007B3D4(7);
    r1:
        return 1;
    }

    if ((s5 & 0x3FFF) != 0x100) {
        Player_HitFlash_8006C320();
    }

    c = &D_800EC2A0_player;
    if (c->hurtLatch == 0) {
        Player_Damage_8005E720(s6 & 0xF);
    }

    if ((k = c->state) < 0x1D) {
        if (k >= 0x1B) {
            if (c->knockbackHits++ >= 6) {
                s5 = 0x202;
            }
        } else {
            D_800EC38F_playerKnockbackHits = 0;
        }
    } else {
        D_800EC38F_playerKnockbackHits = 0;
    }

    switch (s6 & 0xFF00) {
    case 0x300:
        Player_StartHurtEffect_8006C348(1);
        Player_PlaySE_800689CC(0xB);
        Sound_PlaySE_800878D0(0x34);
        break;
    case 0x200:
        Player_StartHurtEffect_8006C348(2);
        Player_PlaySE_800689CC(0xB);
        Sound_PlaySE_800878D0(0x33);
        break;
    case 0x400:
        Player_StartHurtEffect_8006C348(3);
        Sound_PlaySE_800878D0(0x35);
        break;
    }

    {
    Player *cc = &D_800EC2A0_player;
    scr->v18.vx = o->x - cc->posX;
    scr->v18.vy = 0;
    scr->v18.vz = o->z - cc->posZ;
    }

    if (scr->v18.vx != 0 || scr->v18.vz != 0) {
        VectorNormalS(&scr->v18, &scr->v10);
    }

    switch (D_800EC410_game.playerMode) {
    case 6:
        if (D_800EC388_playerCookies <= 0) {
            PlayerAct_SegmentLetGo_80066494();
        }

        PlayerAct_StartBlink_80066078();
        Player_PlaySE_800689CC(8);
        break;
    case 5:
        if (D_800EC388_playerCookies <= 0) {
            PlayerAct_ClimbJumpOff_800663B8();
        }

        PlayerAct_StartBlink_80066078();
        Player_PlaySE_800689CC(8);
        break;
    default:
        switch (s5 & 0x3F00) {
        case 0x100: {
            Player *cc;
            { s32 *t = D_800B0344_contactVelScale;
            k2 = s5 & 0xFF;
            s3 = t[k2]; }
            cc = &D_800EC2A0_player;
            if ((cc->stateFlags & 0xF0) == 0xC0) {
                Player_SetState_80064268(0x4C);
                Player_SpawnSwimKnockbackEffect_8006C264();
                a_g2 = -(scr->v10.vx << 4);
                b_g2 = -(scr->v10.vz << 4);
                cc->prevVelX = a_g2;
                cc->velX = a_g2;
                cc->prevVelZ = b_g2;
                cc->velZ = b_g2;
                PlayerAct_StartBlink_80066078();

                if (s6 & 0xF) {
                    Player_PlaySE_800689CC(8);
                }
            } else {
                if (k2 < 2) {
                    Player_SetState_80064268(0x1C);
                } else {
                    Player_SetState_80064268(0x1B);
                    Player_PlaySE_800689CC(8);
                }

                a_g3 = -scr->v10.vx * s3;
                b_g3 = -scr->v10.vz * s3;
                D_800EC2A0_player.prevVelX = a_g3;
                D_800EC2A0_player.velX = a_g3;
                D_800EC2A0_player.prevVelZ = b_g3;
                D_800EC2A0_player.velZ = b_g3;
            }

            D_800EC2A0_player.dir.vx = scr->v10.vx;
            D_800EC2A0_player.dir.vz = scr->v10.vz;

            if (s3 == 0) {
                Sound_PlaySE_800878D0(0x5B);
            }
            break;
        }
        case 0x400:
            s1 = D_800B0330_contactKnockback[s5 & 0xFF].angle;
            s2 = D_800B0330_contactKnockback[s5 & 0xFF].speed;
            a = scr->v10.vx * rcos(s1);
            c = &D_800EC2A0_player;
            c->prevVelX = -(a / 4096) * s2;
            c->prevVelZ = -(scr->v10.vz * rcos(s1) / 4096) * s2;
            a_g4 = -s2 * rsin(s1);
            c->velX = c->prevVelX;
            c->velZ = c->prevVelZ;
            {
            s16 x = -scr->v10.vx;
            s16 z = -scr->v10.vz;
            c->dir.vx = x;
            c->dir.vz = z;
            }

            c->prevVelY = a_g4;
            c->velY = a_g4;
            Player_SetState_80064268(0x2B);
            Sound_PlaySE_800878D0(0x5F);
            break;
        default:
            c = &D_800EC2A0_player;
            if ((c->stateFlags & 0xF0) == 0xC0) {
                Player_SetState_80064268(0x4C);
                Player_SpawnSwimKnockbackEffect_8006C264();
                a_g5 = -(scr->v10.vx << 4);
                b_g5 = -(scr->v10.vz << 4);
                c->prevVelX = a_g5;
                c->velX = a_g5;
                c->prevVelZ = b_g5;
                c->velZ = b_g5;
                PlayerAct_StartBlink_80066078();
            } else {
                s1 = D_800B0330_contactKnockback[s5 & 0xFF].angle;
                s2 = D_800B0330_contactKnockback[s5 & 0xFF].speed;
                c->prevVelX = -(scr->v10.vx * rcos(s1) / 4096) * s2;
                c->prevVelZ = -(scr->v10.vz * rcos(s1) / 4096) * s2;
                a_g6 = -s2 * rsin(s1);
                {
                s32 t1 = c->prevVelX;
                s32 t2 = c->prevVelZ;
                s16 x = scr->v10.vx;
                s16 z = scr->v10.vz;
                c->velX = t1;
                c->velZ = t2;
                c->dir.vx = x;
                c->dir.vz = z;
                }

                c->prevVelY = a_g6;
                c->velY = a_g6;
                Player_SetState_80064268(0x1D);
                Sound_PlaySE_800878D0(0x5F);
            }

            Player_PlaySE_800689CC(9);
            break;
        }
        break;
    }

    Pad_Vibrate_8001418C(1, 0xF0, 5);
    Camera_Shake_80048A20(0);
    // the remaining goto r1 / r2 / ret0 choose which shared return block a path jumps to;
    // plain return statements change the branch targets; needed for the byte match
r2:
    return 1;
ret0:
    return 0;
}
