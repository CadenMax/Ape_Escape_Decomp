#include "ctx.h"
#include "pad.h"
#include "player.h"
#include "game.h"
#include "camera.h"
#include "stageobj.h"
#include "gadget.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
    union {
        u32 w;
        u8 b[4];
    } unk4;
} Anim;

typedef struct Sub4 {
    u16 unk0;
    u16 unk2;
} Sub4;

typedef struct Struct10 {
    Sub4 unk0;
    u32 unk4;
    u8 unk8[0x10];
} Struct10;

typedef struct Struct28 {
    Sub4 unk0;
    s32 unk4;
    u32 unk8;
} Struct28;


typedef struct Scratch {
    SVECTOR unk0;
    SVECTOR unk8;
    SVECTOR unk10;
    u8 pad18[0x10];
    MATRIX unk28;
    Anim *unk48;
    s32 unk4C;
    s32 unk50;
    u32 unk54;
    u32 unk58;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    u16 unk64;
    u16 unk66;
    s32 unk68;
    s32 unk6C;
    u16 unk70;
    u16 unk72;
    u16 unk74;
    u16 unk76;
    u16 unk78;
    u16 unk7A;
    u16 unk7C;
    u16 unk7E;
    s32 unk80;
} Scratch;

typedef struct Tbl16 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Tbl16;

typedef struct Snd {
    u8 pad0[0x80];
    s32 unk80;
    u8 pad84[2];
    u16 unk86;
} Snd;

typedef struct GlobalD {
    u8 pad0[8];
    s32 unk8;
    u8 padC[4];
    s32 unk10;
    u8 pad14[0x44 - 0x14];
    u8 unk44[0x2C];
} GlobalD;

typedef struct St4E70 {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    u8 pad1C[2];
    s16 unk1E;
} St4E70;

typedef struct St5290 {
    u8 pad0[0x14];
    s16 unk14;
} St5290;

typedef struct Lim {
    s32 unk0;
    s32 unk4;
    u8 pad8[2];
    s16 unkA;
    u8 padC[2];
    s16 unkE;
} Lim;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Ptr2C {
    u8 pad0[0x2C];
    s32 unk2C;
} Ptr2C;

typedef struct Spad3D4 {
    u8 pad0[0xA];
    u16 unkA;
    u8 padC[4];
    u16 unk10;
} Spad3D4;

typedef struct Spad3F0 {
    u8 pad0[8];
    u16 unk8;
} Spad3F0;

typedef struct Unk721D0 {
    u16 unk0;
    u8 pad2[2];
    u16 unk4;
    u8 pad6[2];
    u16 unk8;
} Unk721D0;

extern int abs(int);
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern CameraCtl D_800E6990_cameraCtl;
extern Snd *D_800B4E30_idleAnim;
extern StageObj *D_800B4E84_stageObj;
extern void (*D_800B4E88_tankRiddenCb)(void);
extern void (*D_800B4E80_boatRiddenCb)(void);
extern GlobalD D_800E3950_cd;
extern Tbl16 D_800F4EA0_playerAnimSets[];
extern Gadgets D_800F51E0_gadgets;
extern St4E70 D_800F4E70_hudPanels;
extern s32 D_800EC0D4_gravt;
extern s32 D_800EC0F4_runsp;
extern s32 D_800EC0EC_tobim;
extern St5290 D_800F5290_swim;
extern Lim D_800AF040_surfaceGrip[];
extern s32 D_800F4EA8_playerTransitions;
extern void (*D_800B048C_playerActions[])(void);
extern MATRIX D_800AE820_rotY30Pos;
extern MATRIX D_800AE840_rotY30Neg;

extern u8 *Mem_Smalloc_8008C17C();
extern void Cd_FilePos_80012C0C(Struct10 *arg0, u16 arg1);
extern s32 func_80025D84(Struct10 *arg0);
extern void func_80025C80(s32, u8 *);
extern void Cd_Queue_80012360(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Mem_Sfree_8008C144(void *);
extern void Player_SetIdleAnim_80032AFC(s32);
extern s16 Ground_HeightAt_800433D0(s32 x, s32 y, s32 z, void *p);
extern Unk721D0 *Collision_GetShape_800721D0(s32 arg0);
extern s32 Game_NoQuitPending_8005DD14(void);
extern s32 PlayerCond_OnGround_80065344(void);
extern void Player_SetMode_8007B3D4(s32);
extern void func_80142808(void);
extern void Capture_Update_8007C300(void);
extern s32 Gadget_SwitchOnPress_800679D4(void);
extern void Player_UpdateClimb_80067D0C(void);
extern void Player_UpdateSegment_80068244(void);
extern void Player_UpdateGrabbed_80068694(void);
extern void Player_UpdateIdleAnim_80068838(void);
extern void Player_UpdateWarpIn_80068B3C(void);
extern void Player_UpdateWarpOut_80068B7C(void);
extern void Player_SetState_80064268(s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void Player_GroundImpact_8006BFE4(void);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void Player_Damage_8005E720(s32);
extern void Vec_TurnTowardXZ_80066CF0(void *, void *, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Matrix_FromDirXZ_80014824(void *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Player_SwapStateForGadget_80067A7C(void);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Player_SwimBoostWake_8006BF70(void);
extern void Player_LimitVelChange_80066B3C(s32);
extern s32 Player_LimitVelChangeXZ_800669FC(s32);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);
extern void Player_StartHurtEffect_8006C348(s32);
extern void Camera_ExitLook_80048450(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Player_PlaySE_800689CC(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void Player_StartSlide_80066900(SVECTOR *);
extern void Player_SpawnFootFx_8006B76C(void);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern s32 PlayerCond_EnterWater_80065850(void);
extern void PlayerAct_ResetAir_80066640(void);
extern void PlayerAct_DeathInWater_800660F4(void);
extern void Cd_PlayXA_80011F6C(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void Player_HandleContact_80067028(void);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Player_Draw_80063688(void);
extern void Player_RunStateScript_800644B4(s32, s32);

// Spike's per-frame update in stages and the Time Station, called by
// Game_InGame_8005BF90 unless D_800EC410_game+0x8100 bit 0 is set (then
// Player_Draw_80063688 runs instead). Works on D_800EC2A0_player (position +0x24/28/2C,
// cookies +0xE8) and the controller. When the held object's kind
// (D_800EC2A0_player.contact >> 28) is 8 and Game_NoQuitPending_8005DD14() agrees, it reports a
// capture: exit reason 16 (0x21 in room 0x57).
void Player_Update_800607E0(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR sv10;
    VECTOR pad18;
    Anim *e;
    u32 s2;
    s32 v;
    s32 a;
    s32 lim;
    s32 d;

    if (D_800EC410_game.playerMode == 0) {
        if (D_800EC410_game.unk815A != 0xB && D_800E53E0_pad.state.any == 0 &&
            !(D_800E53E0_pad.held & 0xEFF) && D_800EC2A0_player.posX == D_800EC2A0_player.lastPos[0] &&
            D_800EC2A0_player.posY == D_800EC2A0_player.lastPos[1] && D_800EC2A0_player.posZ == D_800EC2A0_player.lastPos[2] &&
            D_800E6990_cameraCtl.radarView != 1) {
            if (++D_800EC2A0_player.idleTimer >= 0x385 && D_800EC2A0_player.state < 2) {
                if (D_800EC2A0_player.idleAnimReady) {
                    Player_SetMode_8007B3D4(10);
                } else if (!D_800EC2A0_player.idleAnimQueued) {
                    Struct28 s28;
                    Struct10 s38;
                    u8 s50[8];
                    u8 *h;
                    s32 base;
                    s32 k;
                    h = Mem_Smalloc_8008C17C(0xA000);
                    D_800B4E30_idleAnim = (Snd *)Mem_Smalloc_8008C17C(0x88);
                    D_800B4E30_idleAnim->unk80 = (s32)h;
                    Cd_FilePos_80012C0C(&s38, 0x13);
                    base = func_80025D84(&s38);
                    do {} while (0);
                    k = D_800EC410_game.frame & 7;
                    if (D_800EC410_game.lastIdleAnim == k) {
                        k = (k + 1) % 8;
                    }
                    D_800EC410_game.lastIdleAnim = k;
                    D_800B4E30_idleAnim->unk86 = k;
                    func_80025C80(base + k * 20, (u8 *)&s28);
                    s50[0] = 0x80;
                    Cd_Queue_80012360(0xE, s50, D_800E3950_cd.unk44, 0);
                    s28.unk4 = D_800B4E30_idleAnim->unk80;
                    s28.unk8 = 0x14;
                    Cd_Queue_80012360(2, &s28, D_800E3950_cd.unk44, 0);
                    Cd_Queue_80012360(0x20, &s28, D_800E3950_cd.unk44, (s32)&D_800EC2A0_player.idleAnimReady);
                    D_800EC2A0_player.idleAnimQueued = 1;
                    Game_Transition_8005D130(3, 0, 0);
                    D_800E3950_cd.unk8 = 0;
                    D_800E3950_cd.unk10 = -1;
                }
            }
        } else {
            D_800EC2A0_player.idleTimer = 0;
            if (D_800EC2A0_player.idleAnimReady) {
                Mem_Sfree_8008C144((void *)D_800B4E30_idleAnim->unk80);
                Mem_Sfree_8008C144(D_800B4E30_idleAnim);
                Player_SetIdleAnim_80032AFC(0);
            }
        }
    }

    if (D_800E6990_cameraCtl.lookMode == 1 || D_800E6990_cameraCtl.radarView == 1 || D_800E6990_cameraCtl.slingshotAim == 1 ||
        D_800EC410_game.unk815A == 0xB || D_800EC2A0_player.cookies == 0) {
        if (D_800EC410_game.unk815A == 0xB || D_800EC2A0_player.cookies == 0) {
            sc->unk54 = 0;
            sc->unk58 = 0;
        } else {
            if (D_800E6990_cameraCtl.lookMode == 1) {
                sc->unk54 = D_800E53E0_pad.held & 0xFA;
                sc->unk58 = D_800E53E0_pad.changed;
            }
            if (D_800E6990_cameraCtl.radarView == 1 || D_800E6990_cameraCtl.slingshotAim == 1) {
                sc->unk54 = D_800E53E0_pad.held & 0x2F0;
                sc->unk58 = D_800E53E0_pad.changed;
            }
        }
        sc->unk5C = 0;
        sc->unk64 = 0;
        if (D_800E6990_cameraCtl.slingshotAim == 1 && D_800EC410_game.unk815A != 0xB) {
            sc->unk5E = D_800E53E0_pad.state.s.right;
            sc->unk66 = D_800E53E0_pad.rightMag;
        } else {
            sc->unk5E = 0;
            sc->unk66 = 0;
        }
        sc->unk70 = 0x1000;
        sc->unk74 = 0x1000;
        sc->unk60 = 0;
        sc->unk62 = 0;
        sc->unk68 = 0;
        sc->unk6C = 0;
        sc->unk72 = 0;
        sc->unk76 = 0;
        sc->unk78 = 0;
        sc->unk7A = 0;
        sc->unk7C = 0;
        sc->unk7E = 0;
        sc->unk80 = 1;
    } else {
        sc->unk54 = D_800E53E0_pad.held;
        sc->unk58 = D_800E53E0_pad.changed;
        sc->unk5C = D_800E53E0_pad.state.s.left;
        sc->unk5E = D_800E53E0_pad.state.s.right;
        sc->unk60 = D_800E53E0_pad.unk17C;
        sc->unk62 = D_800E53E0_pad.rightFlick;
        sc->unk64 = D_800E53E0_pad.leftMag;
        sc->unk66 = D_800E53E0_pad.rightMag;
        sc->unk68 = D_800E53E0_pad.rightTurn;
        sc->unk6C = D_800E53E0_pad.leftTurn;
        sc->unk72 = D_800E53E0_pad.rightSide;
        sc->unk70 = D_800E53E0_pad.rightFwd;
        sc->unk76 = D_800E53E0_pad.leftSide;
        sc->unk74 = D_800E53E0_pad.leftFwd;
        sc->unk78 = D_800E53E0_pad.rightSpin;
        sc->unk7A = D_800E53E0_pad.unk1B6;
        sc->unk7C = D_800E53E0_pad.rightTravel;
        sc->unk80 = 0;
        sc->unk7E = D_800E53E0_pad.leftTravel;
    }

    sc->unk48 = (Anim *)(D_800EC2A0_player.state < 0x80 ? D_800F4EA0_playerAnimSets[0].unk4 : D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4);
    sc->unk4C = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk8;
    sc->unk50 = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unkC;
    D_800EC2A0_player.groundY = Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, &D_800EC2A0_player.slopeX);
    if ((*(u16 *)0x1F8003F8 & 0xF) == 1) {
        D_800EC2A0_player.onGround = 0;
    } else {
        D_800EC2A0_player.onGround = 1;
    }

    if (((u32)D_800EC2A0_player.contact >> 28) == 8) {
        SVECTOR s28;
        Unk721D0 *t = Collision_GetShape_800721D0((s16)D_800EC2A0_player.contact);
        s28.vx = t->unk0;
        s28.vy = t->unk4 - 0x80;
        s28.vz = t->unk8;
        if (Game_NoQuitPending_8005DD14()) {
            if (D_800EC410_game.room == 0x57) {
                Game_Transition_8005D130(0x21, D_800EC410_game.room, D_800EC410_game.entrance);
            } else {
                Game_Transition_8005D130(0x10, D_800EC410_game.room, D_800EC410_game.entrance);
            }
        }
        D_800EC2A0_player.contact = 0;
    } else if (D_800EC410_game.playerMode != 0xD && D_800EC2A0_player.cookies > 0) {
        if (D_800EC2A0_player.flags & 2) {
            if (PlayerCond_OnGround_80065344() == 0 || (D_800E53E0_pad.held & 0xA)) {
                Player_SetMode_8007B3D4(5);
            } else {
                D_800EC2A0_player.moveY = 0;
            }
        }
        if ((D_800EC2A0_player.flags & 4) && D_800EC410_game.playerMode != 6 && D_800EC2A0_player.moveY >= 0) {
            Player_SetMode_8007B3D4(6);
        }
        if ((D_800EC2A0_player.flags & 0x10) && D_800EC2A0_player.cookies > 0) {
            StageObj *s = D_800B4E84_stageObj;
            if (!(D_800EC2A0_player.prevFlags & 0x10)) {
                if (s->remountDelay >= 2) {
                    s->remountDelay--;
                } else if (D_800EC410_game.playerMode == 0) {
                    if (D_800F51E0_gadgets.stageObjFlags & 8) {
                        Player_SetMode_8007B3D4(3);
                    } else if ((D_800F51E0_gadgets.stageObjFlags & 4) && s->hp > 0) {
                        Player_SetMode_8007B3D4(1);
                    }
                }
            }
        }
    }

    D_800EC2A0_player.prevFlags = D_800EC2A0_player.flags;
    switch (D_800EC410_game.playerMode) {
    case 1:
        D_800B4E88_tankRiddenCb();
        return;
    case 3:
        D_800B4E80_boatRiddenCb();
        return;
    case 2:
        func_80142808();
        return;
    case 8:
        Capture_Update_8007C300();
        return;
    case 5:
        Gadget_SwitchOnPress_800679D4();
        Player_UpdateClimb_80067D0C();
        goto L62CC8;
    case 6:
        Gadget_SwitchOnPress_800679D4();
        Player_UpdateSegment_80068244();
        goto L62CC8;
    case 7:
        Gadget_SwitchOnPress_800679D4();
        Player_UpdateGrabbed_80068694();
        goto L62CC8;
    case 10:
        Player_UpdateIdleAnim_80068838();
        goto L62CC8;
    case 12:
        Player_UpdateWarpIn_80068B3C();
        return;
    case 13:
        Player_UpdateWarpOut_80068B7C();
        return;
    L610D8:
        D_800EC2A0_player.dir = D_800EC2A0_player.pushDir;
        D_800EC2A0_player.prevVelX = D_800EC2A0_player.pushDir.vx << 5;
        D_800EC2A0_player.prevVelZ = D_800EC2A0_player.pushDir.vz << 5;
        Player_SetState_80064268(6);
        Sound_PlaySE_800878D0(0x27);
        goto L613A0;
    L61128:
        D_800EC2A0_player.prevVelX = D_800E53E0_pad.leftWorld.vx * D_800E53E0_pad.leftMag >> 2;
        D_800EC2A0_player.prevVelZ = D_800E53E0_pad.leftWorld.vz * D_800E53E0_pad.leftMag >> 2;
        D_800EC2A0_player.targetDir = D_800E53E0_pad.leftWorld;
        goto L613A0;
    }

    sc->unk0.vy = 0;
    sc->unk0.vx = D_800EC2A0_player.moveX - D_800EC2A0_player.prevVelX;
    sc->unk0.vz = D_800EC2A0_player.moveZ - D_800EC2A0_player.prevVelZ;
    if (func_80030200(&sc->unk0, &sc->unk0) > 0x100) {
        D_800EC2A0_player.moveX /= 4;
        D_800EC2A0_player.moveZ /= 4;
    }
    if (D_800EC2A0_player.prevVelY - D_800EC2A0_player.moveY >= 8 && D_800EC2A0_player.moveY < 0) {
        D_800EC2A0_player.moveY = D_800EC2A0_player.prevVelY - 7;
    }
    do {
    if (D_800EC2A0_player.flags & 8) {
        goto L610D8;
    }
    if (D_800EC2A0_player.flags & 0x40) {
        v = D_800EC2A0_player.posY - 1;
        D_800EC2A0_player.moveY = -0x6E;
        D_800EC2A0_player.posY = v;
        Player_SetState_80064268(0x2C);
        Player_GroundImpact_8006BFE4();
        if (D_800E53E0_pad.state.s.left != 0) {
            goto L61128;
        }
        D_800EC2A0_player.targetDir = D_800EC2A0_player.dir;
        goto L613A4;
    }
    if (D_800EC2A0_player.flags & 0x20) {
        switch (D_800EC2A0_player.state) {
        case 0:
            v = D_800EC2A0_player.posY - 1;
            D_800EC2A0_player.moveY = -0x3C;
            D_800EC2A0_player.posY = v;
            Player_SetState_80064268(8);
            break;
        case 9:
            v = D_800EC2A0_player.moveY;
            if (abs(v) < 0x26) {
                D_800EC2A0_player.moveY = v - 0x14;
                D_800EC2A0_player.targetDir = D_800EC2A0_player.dir;
                Player_SetState_80064268(0x35);
            }
            break;
        case 0x36:
            Player_SetMode_8007B3D4(0xD);
            break;
        }
    } } while (0);
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.accelX;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.accelZ;
L613A0:
L613A4:
    D_800EC2A0_player.prevArea = D_800EC2A0_player.area;
    D_800EC2A0_player.area = Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    if ((D_800EC2A0_player.area >> 12) == 1) {
        Spad3D4 *q = (Spad3D4 *)0x1F8003D4;
        D_800EC2A0_player.unk13E = q->unkA;
        D_800EC2A0_player.waterY = q->unkA - q->unk10;
        if (D_800EC2A0_player.posY - D_800EC2A0_player.waterY < 0x100 && D_800EC2A0_player.cookies > 0) {
            St4E70 *r = &D_800F4E70_hudPanels;
            s32 t = r->unk18;
            if (t < 0x258) {
                t += 0xF;
                if (t > 0x258) {
                    t = 0x258;
                    Sound_PlaySE_800878D0(0x41);
                }
                if (t < 0x1C2 && r->unk1A != 0) {
                    Sound_PlaySE_800878D0(0x40);
                }
            }
            D_800F4E70_hudPanels.unk18 = t;
            D_800F4E70_hudPanels.unk1A = 0;
        } else if ((u16)(D_800EC2A0_player.state - 0x46) < 2) {
            s32 t = D_800F4E70_hudPanels.unk18 - 1;
            if (t < 0x96) {
                if (D_800EC410_game.frame == (u32)D_800EC410_game.frame / 10 * 10) {
                    Sound_PlaySE_800878D0(0x23);
                }
            } else if (t < 0x12C) {
                if (D_800EC410_game.frame == (u32)D_800EC410_game.frame / 25 * 25) {
                    Sound_PlaySE_800878D0(0x23);
                }
            }
            D_800F4E70_hudPanels.unk18 = t;
            D_800F4E70_hudPanels.unk1A = 1;
            if (t <= 0) {
                Player_Damage_8005E720(5);
            }
        }
    }

    switch (D_800EC2A0_player.state) {
    case 0x49:
    case 0x4A:
        D_800EC2A0_player.moveX = 0;
        D_800EC2A0_player.moveY = 0;
        D_800EC2A0_player.moveZ = 0;
        D_800EC2A0_player.accelY = 0;
        D_800EC2A0_player.prevVelX = 0;
        D_800EC2A0_player.prevVelZ = 0;
    case 0x46:
    case 0x47:
    case 0x4C:
        switch (D_800EC2A0_player.area & 0xF) {
        case 0:
            if (D_800EC2A0_player.state != 0x47) {
                D_800EC2A0_player.accelY -= 0x800;
            }
            break;
        case 1:
            D_800EC2A0_player.moveY /= 2;
            if (D_800EC2A0_player.posY - 0x9C < D_800EC2A0_player.waterY) {
                D_800EC2A0_player.accelY += 0x2000;
            }
            break;
        case 2:
            D_800EC2A0_player.accelY += 0x5000;
            break;
        }
        D_800EC2A0_player.moveY = D_800EC2A0_player.moveY < -0x10 ? -0x10 : (D_800EC2A0_player.moveY > 0x10 ? 0x10 : D_800EC2A0_player.moveY);
        break;
    case 0x4D:
        D_800EC2A0_player.moveX = 0;
        D_800EC2A0_player.moveY = 0;
        D_800EC2A0_player.moveZ = 0;
        break;
    default:
        D_800EC2A0_player.accelY += D_800EC0D4_gravt << 7;
        break;
    }
    D_800EC2A0_player.velY = D_800EC2A0_player.prevVelY = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.accelY;
    D_800EC2A0_player.accelX = D_800EC2A0_player.accelY = D_800EC2A0_player.accelZ = D_800EC2A0_player.velX = D_800EC2A0_player.velZ = 0;
    if (Gadget_SwitchOnPress_800679D4()) {
        sc->unk48 = (Anim *)(D_800EC2A0_player.state < 0x80 ? D_800F4EA0_playerAnimSets[0].unk4 : D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4);
        sc->unk4C = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk8;
        sc->unk50 = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unkC;
        if (D_800EC2A0_player.state >= 0x80) {
            Player_SetState_80064268(D_800EC2A0_player.groundY > D_800EC2A0_player.posY ? 0x24 : 0);
        }
    }
    a = sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.w & 0xF;
    sc->unk8 = D_800EC2A0_player.dir;
    if (D_800E6990_cameraCtl.slingshotAim != 1) {
        switch (a) {
        case 0:
            if (sc->unk5C) {
                sc->unk8 = D_800E53E0_pad.leftWorld;
                if (sc->unk8.vx == 0 && sc->unk8.vz == 0) {
                    sc->unk8 = D_800EC2A0_player.dir;
                }
            }
            break;
        case 1:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0_pad.leftWorld;
                Vec_TurnTowardXZ_80066CF0(&sc->unk10, &sc->unk8, 0x71);
            }
            break;
        case 2:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0_pad.leftWorld;
                Vec_TurnTowardXZ_80066CF0(&sc->unk10, &sc->unk8, 0x155);
            }
            break;
        case 4:
            if (sc->unk5C) {
                sc->unk10 = D_800E53E0_pad.leftWorld;
                Vec_TurnTowardXZ_80066CF0(&sc->unk10, &sc->unk8, 0x71);
            }
            {
            s32 t;
            t = 0;
            if (D_800E53E0_pad.state.s.left == 0) {
                if (D_800E53E0_pad.held & 0x200) {
                    t = 0x300;
                } else if (D_800E53E0_pad.held & 0xA) {
                    t = -0x300;
                }
            } else if (D_800E53E0_pad.held & 0x200) {
                t = 0x300;
            } else {
                t = D_800E53E0_pad.leftMag * 6 - 0x300;
            }
            if (D_800EC2A0_player.swimPitch - t > 0x20) {
                D_800EC2A0_player.swimPitch -= 0x20;
            } else if (D_800EC2A0_player.swimPitch - t < -0x20) {
                D_800EC2A0_player.swimPitch += 0x20;
            } else {
                D_800EC2A0_player.swimPitch = t;
            }
            }
            sc->unk10.vx = 0;
            sc->unk10.vy = func_8002FB70(D_800EC2A0_player.swimPitch);
            sc->unk10.vz = -func_8002FC40(D_800EC2A0_player.swimPitch);
            Matrix_FromDirXZ_80014824(&sc->unk8, &sc->unk28);
            func_800300D0(&sc->unk28, &sc->unk10, &D_800EC2A0_player.swimDir);
            break;
        case 5:
            if (!(D_800E53E0_pad.held & 0x200) && D_800E53E0_pad.state.s.right) {
                sc->unk10.vy = 0;
                sc->unk10.vx = -D_800E53E0_pad.rightWorld.vx;
                sc->unk10.vz = -D_800E53E0_pad.rightWorld.vz;
                Vec_TurnTowardXZ_80066CF0(&sc->unk10, &sc->unk8, 0x38);
            }
            break;
        case 6:
            if (sc->unk5E) {
                sc->unk10 = D_800E53E0_pad.rightWorld;
                Vec_TurnTowardXZ_80066CF0(&sc->unk10, &sc->unk8, 0x155);
            }
            break;
        case 7:
            Vec_TurnTowardXZ_80066CF0(&D_800EC2A0_player.targetDir, &D_800EC2A0_player.dir, 0x155);
            sc->unk8 = D_800EC2A0_player.dir;
            break;
        case 8:
            func_800300D0(&D_800AE820_rotY30Pos, &D_800EC2A0_player.dir, &sc->unk8);
            break;
        case 9:
            func_800300D0(&D_800AE840_rotY30Neg, &D_800EC2A0_player.dir, &sc->unk8);
            break;
        case 10:
            if (sc->unk8.vx >= 0x800) {
                sc->unk8.vx = 0x1000;
            } else if (sc->unk8.vx < -0x7FF) {
                sc->unk8.vx = -0x1000;
            } else {
                sc->unk8.vx = 0;
            }
            if (sc->unk8.vz >= 0x800) {
                sc->unk8.vz = 0x1000;
            } else if (sc->unk8.vz < -0x7FF) {
                sc->unk8.vz = -0x1000;
            } else {
                sc->unk8.vz = 0;
            }
            func_80030200(&sc->unk8, &sc->unk8);
            break;
        }
    }
    func_80030200(&sc->unk8, &D_800EC2A0_player.dir);
    Player_SwapStateForGadget_80067A7C();
    if (D_800E6990_cameraCtl.slingshotAim == 1) {
        D_800EC2A0_player.velZ = 0;
        D_800EC2A0_player.velX = 0;
        D_800EC2A0_player.animFrame++;
    } else {
        switch (sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.b[1]) {
        case 0:
            D_800EC2A0_player.velZ = 0;
            D_800EC2A0_player.velX = 0;
            D_800EC2A0_player.animFrame++;
            break;
        case 1:
            D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX * 4000 / 4096;
            D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ * 4000 / 4096;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.animFrame++;
            break;
        case 2:
            D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx / 2 * sc->unk64 >> 2;
            D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz / 2 * sc->unk64 >> 2;
            D_800EC2A0_player.animFrame++;
            break;
        case 3:
            if (D_800E53E0_pad.state.s.left != 0) {
                if (D_800E53E0_pad.leftFwd > 0) {
                    D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx * sc->unk64 / 8;
                    D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz * sc->unk64 / 8;
                } else {
                    D_800EC2A0_player.velX = 0;
                    D_800EC2A0_player.velZ = 0;
                }
            } else {
                D_800EC2A0_player.velZ = 0;
                D_800EC2A0_player.velX = 0;
            }
            D_800EC2A0_player.animFrac += D_800E53E0_pad.leftMag << 5;
            if (D_800EC2A0_player.animFrac >= 0x1000) {
                D_800EC2A0_player.animFrac -= 0x1000;
                D_800EC2A0_player.animFrame++;
            }
            break;
        case 4:
            D_800EC2A0_player.velX = (D_800EC2A0_player.dir.vx * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.velZ = (D_800EC2A0_player.dir.vz * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.animFrame++;
            break;
        case 5:
            D_800EC2A0_player.velX = sc->unk64 * D_800E53E0_pad.leftWorld.vx * D_800EC0EC_tobim >> 10;
            D_800EC2A0_player.velZ = sc->unk64 * D_800E53E0_pad.leftWorld.vz * D_800EC0EC_tobim >> 10;
            D_800EC2A0_player.animFrame++;
            break;
        case 6:
            D_800EC2A0_player.animFrac += D_800EC2A0_player.animSpeed;
            D_800EC2A0_player.velX = 0;
            D_800EC2A0_player.velZ = 0;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.blendTimer = 0xFFFF;
            D_800EC2A0_player.animFrame += D_800EC2A0_player.animFrac / 4096;
            D_800EC2A0_player.animFrac %= 4096;
            break;
        case 7:
            D_800EC2A0_player.velX = (D_800E53E0_pad.leftWorld.vx * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.velZ = (D_800E53E0_pad.leftWorld.vz * sc->unk64 >> 7) * D_800EC0F4_runsp >> 5;
            D_800EC2A0_player.animFrame++;
            break;
        case 8:
            D_800EC2A0_player.velX = 0;
            D_800EC2A0_player.velZ = 0;
            D_800EC2A0_player.unkEE = 0;
            D_800EC2A0_player.animFrame++;
            break;
        case 9:
            D_800EC2A0_player.velX = 0;
            D_800EC2A0_player.velY = 0;
            D_800EC2A0_player.velZ = 0;
            D_800EC2A0_player.animFrame++;
            break;
        case 10:
            D_800EC2A0_player.velX = D_800E53E0_pad.leftWorld.vx << 3;
            D_800EC2A0_player.velZ = D_800E53E0_pad.leftWorld.vz << 3;
            D_800EC2A0_player.animFrame++;
            break;
        case 11:
            if (D_800E53E0_pad.state.s.left != 0) {
                D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx * sc->unk64 / 8;
                D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz * sc->unk64 / 8;
            } else {
                D_800EC2A0_player.velZ = 0;
                D_800EC2A0_player.velX = 0;
            }
            D_800EC2A0_player.animFrame++;
            break;
        case 12:
            if (D_800EC2A0_player.state == 0x46) {
                D_800EC2A0_player.velX = 0;
                D_800EC2A0_player.velY = -0xA000;
                D_800EC2A0_player.velZ = 0;
                if ((sc->unk58 & 0xA) && D_800F5290_swim.unk14 == 0) {
                    D_800F5290_swim.unk14 = 0x1E;
                }
            } else if (sc->unk54 & 0xA) {
                D_800EC2A0_player.velX = D_800EC2A0_player.swimDir.vx << 5;
                D_800EC2A0_player.velY = D_800EC2A0_player.swimDir.vy << 5;
                D_800EC2A0_player.velZ = D_800EC2A0_player.swimDir.vz << 5;
                D_800EC2A0_player.animFrame++;
                if ((sc->unk58 & 0xA) && D_800F5290_swim.unk14 == 0) {
                    D_800F5290_swim.unk14 = 0x1E;
                } else {
                    Pad_Vibrate_8001418C(1, 0x4A, 2);
                }
            } else {
                D_800EC2A0_player.velX = D_800EC2A0_player.swimDir.vx * 21;
                D_800EC2A0_player.velY = D_800EC2A0_player.swimDir.vy * 21;
                D_800EC2A0_player.velZ = D_800EC2A0_player.swimDir.vz * 21;
            }
            {
                St5290 *r = &D_800F5290_swim;
                s32 t = r->unk14;
                if (t > 0) {
                    Pad_Vibrate_8001418C(1, t * 8, 1);
                    if (t == 0x1C) {
                        Sound_PlaySE_800878D0(0x3E);
                    }
                    if (t >= 0xB) {
                        Player_SwimBoostWake_8006BF70();
                    }
                    r->unk14 = t - 1;
                }
            }
            Player_LimitVelChange_80066B3C(0x1000);
            D_800EC2A0_player.animFrame++;
            break;
        case 14:
            D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX * 3800 / 4096;
            D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ * 3800 / 4096;
            D_800EC2A0_player.velY = D_800EC2A0_player.velY * 3800 / 4096;
            D_800EC2A0_player.animFrame++;
            break;
        case 15:
            D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx * D_800EC0F4_runsp >> 3;
            D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz * D_800EC0F4_runsp >> 3;
            Player_LimitVelChangeXZ_800669FC(0x6000);
            D_800EC2A0_player.animFrame++;
            break;
        case 16:
            D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx * D_800EC0F4_runsp >> 4;
            D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz * D_800EC0F4_runsp >> 4;
            if (D_800F51E0_gadgets.u.dashHoop.dashStart != 0) {
                D_800EC2A0_player.prevVelX = D_800EC2A0_player.velX;
                D_800EC2A0_player.prevVelZ = D_800EC2A0_player.velZ;
                D_800F51E0_gadgets.u.dashHoop.dashStart = 0;
                Sound_PlaySE_800878D0(0x27);
            }
            D_800EC2A0_player.animFrame++;
            break;
        }
    }
    if (D_800EC2A0_player.cookies > 0) {
        sv10.vy = 0x200;
        sv10.vx = -D_800EC2A0_player.slopeX;
        sv10.vz = -D_800EC2A0_player.slopeZ;
        func_80030200(&sv10, &sv10);
        if (D_800EC2A0_player.posY >= D_800EC2A0_player.groundY) {
            volatile Spad3F0 *q = (volatile Spad3F0 *)0x1F8003F0;
            SVECTOR b;
            s2 = (q->unk8 >> 1) & 7;
            v = Vec_Length_80046638(D_800EC2A0_player.slopeX, 0x200, 0);
            if (v) {
                D_800EC2A0_player.velX = (D_800EC2A0_player.velX << 9) / v;
            }
            v = Vec_Length_80046638(D_800EC2A0_player.slopeZ, 0x200, 0);
            if (v) {
                D_800EC2A0_player.velZ = (D_800EC2A0_player.velZ << 9) / v;
            }
            if (q->unk8 & 1) {
                if (s2 != 0) {
                    if (s2 < 4 && D_800EC2A0_player.state != 0x4D) {
                        Player_SetState_80064268(0x4D);
                        Player_StartHurtEffect_8006C348(s2);
                        Pad_Vibrate_8001418C(1, 0x96, 0xC);
                        D_800EC2A0_player.hazardTimer = 0xF;
                        Player_Damage_8005E720(1);
                        if (D_800E6990_cameraCtl.lookMode == 1) {
                            Camera_ExitLook_80048450();
                        }
                        if (D_800E6990_cameraCtl.slingshotAim == 1) {
                            Camera_EndSlingshotAim_8004B530();
                        }
                        switch (s2) {
                        case 1:
                            Sound_PlaySE_800878D0(0x34);
                            break;
                        case 2:
                            Sound_PlaySE_800878D0(0x33);
                            break;
                        case 3:
                            Sound_PlaySE_800878D0(0x35);
                            break;
                        }
                    }
                } else {
                    Player_Damage_8005E720(5);
                    Player_SetState_80064268(0x2D);
                    Player_PlaySE_800689CC(10);
                    if (D_800EC2A0_player.heldGadget == 4) {
                        Gadget_Switch_8007ACC4(4, 4);
                    }
                    goto L62CC8;
                }
            } else if (s2 < 8) {
                if (s2 >= 6) {
                    Player_LimitVelChangeXZ_800669FC(0);
                    if ((D_800EC2A0_player.stateFlags & 0xF0) != 0xA0) {
                        Player_StartSlide_80066900(&sv10);
                    }
                    if (D_800EC2A0_player.moveY < 0) {
                        D_800EC2A0_player.prevVelX = D_800EC2A0_player.velX >> 1;
                        D_800EC2A0_player.prevVelZ = D_800EC2A0_player.velZ >> 1;
                    }
                    D_800EC2A0_player.velX += D_800EC2A0_player.slopeX * 56;
                    D_800EC2A0_player.velZ += D_800EC2A0_player.slopeZ * 56;
                    Player_LimitVelChangeXZ_800669FC(0x4000);
                } else {
                    goto lim_block;
                }
            } else {
            lim_block:
                lim = D_800AF040_surfaceGrip[s2].unkE;
                if (!D_800EC2A0_player.unkEE || D_800EC2A0_player.slopeX > lim || D_800EC2A0_player.slopeX < -lim ||
                    D_800EC2A0_player.slopeZ > lim || D_800EC2A0_player.slopeZ < -lim) {
                    Player_LimitVelChangeXZ_800669FC(D_800AF040_surfaceGrip[s2].unk4);
                    D_800EC2A0_player.unkEE = 0;
                    D_800EC2A0_player.velX += D_800EC2A0_player.slopeX * 56;
                    D_800EC2A0_player.velZ += D_800EC2A0_player.slopeZ * 56;
                }
                if ((D_800EC2A0_player.flags & 0x4000000) || D_800EC2A0_player.surface == -1) {
                    s32 t = D_800EC2A0_player.stateFlags & 0xF0;
                    if (t != 0xA0 && t != 0xC0) {
                        lim = D_800AF040_surfaceGrip[s2].unkA;
                        if (lim < abs(D_800EC2A0_player.slopeX) || lim < abs(D_800EC2A0_player.slopeZ)) {
                            Player_StartSlide_80066900(&sv10);
                        }
                    }
                }
                if (D_800EC2A0_player.unkEE) {
                    if (Player_LimitVelChangeXZ_800669FC(D_800AF040_surfaceGrip[s2].unk0)) {
                        D_800EC2A0_player.unkEE = 0;
                        if (s2 == 5 && (D_800EC2A0_player.stateFlags & 0xF0) == 0x30 && (D_800EC410_game.frame & 0x20)) {
                            Sound_PlaySE_800878D0(0x83);
                        }
                    }
                } else {
                    Player_SpawnFootFx_8006B76C();
                    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xA0 && D_800EC2A0_player.moveY < 0) {
                        D_800EC2A0_player.prevVelX = D_800EC2A0_player.velX >> 1;
                        D_800EC2A0_player.prevVelZ = D_800EC2A0_player.velZ >> 1;
                    }
                    if (Player_LimitVelChangeXZ_800669FC(D_800AF040_surfaceGrip[s2].unk4) == 0) {
                        D_800EC2A0_player.unkEE = 1;
                    }
                }
            }
            if (D_800EC2A0_player.state == 0x2F) {
                s32 x = D_800EC2A0_player.moveX;
                s32 z = D_800EC2A0_player.moveZ;
                if ((abs(x) + abs(z)) / 2 >= 0xB) {
                    SVECTOR c;
                    func_800A3820(&c, 0, 8);
                    c.vx = D_800EC2A0_player.posX;
                    c.vy = D_800EC2A0_player.posY;
                    c.vz = D_800EC2A0_player.posZ;
                    b = c;
                    Effect_Spawn_80069918(4, &b);
                }
            }
            if (D_800EC2A0_player.state == 0x48 && D_800EC2A0_player.animFrame % 5 == 0) {
                SVECTOR b2;
                SVECTOR c2;
                func_800A3820(&c2, 0, 8);
                c2.vx = D_800EC2A0_player.posX + func_8002FB70(D_800EC410_game.frame * 360) / 32;
                c2.vy = D_800EC2A0_player.posY - func_8002FB70(D_800EC410_game.frame * 360) / 32 - 0x80;
                c2.vz = D_800EC2A0_player.posZ + func_8002FC40(D_800EC410_game.frame * 360) / 32;
                b2 = c2;
                Effect_Spawn_80069918(0x103, &b2);
            }
            D_800EC2A0_player.surface = s2;
        } else {
            D_800EC2A0_player.surface = -1;
            Player_LimitVelChangeXZ_800669FC(D_800EC2A0_player.state == 0x2B ? 0x3000 : 0x1000);
        }
        if (PlayerCond_EnterWater_80065850()) {
            Player_SetState_80064268(0x46);
            PlayerAct_ResetAir_80066640();
            switch (D_800EC2A0_player.heldGadget) {
            case 4:
                D_800F51E0_gadgets.u.dashHoop.dashing = 0;
                D_800F51E0_gadgets.u.dashHoop.charge = 0;
                D_800F51E0_gadgets.u.dashHoop.hoops[0] = 0;
                D_800F51E0_gadgets.u.dashHoop.hoops[1] = 0;
                D_800F51E0_gadgets.u.dashHoop.hoops[2] = 0;
                break;
            case 3:
                D_800F51E0_gadgets.u.slingshot.pouchSet = 0;
                break;
            }
        }
    } else if ((D_800EC2A0_player.stateFlags & 0xF0) != 0xE0) {
        Player_SetState_80064268(0x22);
        PlayerAct_DeathInWater_800660F4();
        Cd_PlayXA_80011F6C((D_800EC410_game.frame & 1) ? 0xD : 0xF);
    }
    Player_CheckTransitions_80064A38(D_800F4EA8_playerTransitions);
    if (D_800EC2A0_player.heldGadget != 9) {
        Player_CheckTransitions_80064A38(sc->unk4C);
    }
    if (sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.b[2]) {
        D_800B048C_playerActions[sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.b[2]]();
    }
L62CC8:
    Player_HandleContact_80067028();
    if (D_800EC410_game.playerMode == 0xA) {
        D_800EC2A0_player.stateFlags = 0x12;
    } else {
        u32 w = sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.w;
        D_800EC2A0_player.stateFlags = ((w >> 24) & 0xF) | ((w >> 28) << 4);
    }
    if (D_800EC2A0_player.unk102 != 0) {
        D_800EC2A0_player.stateFlags &= 0xF0;
    }
    v = sc->unk48[D_800EC2A0_player.state & 0x7F].unk4.b[0];
    switch ((u32)v >> 4) {
    case 0:
        D_800EC2A0_player.up.vz = 0;
        D_800EC2A0_player.up.vx = 0;
        D_800EC2A0_player.up.vy = 0x1000;
        break;
    case 1:
        sv10.vx /= 4;
        sv10.vz /= 4;
        sv10.vx = (sv10.vx + D_800EC2A0_player.up.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.up.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.up);
        break;
    case 2:
        sv10.vx /= 2;
        sv10.vz /= 2;
        sv10.vx = (sv10.vx + D_800EC2A0_player.up.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.up.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.up);
        break;
    case 3:
        sv10.vx = (sv10.vx + D_800EC2A0_player.up.vx) >> 1;
        sv10.vz = (sv10.vz + D_800EC2A0_player.up.vz) >> 1;
        func_80030200(&sv10, &D_800EC2A0_player.up);
        break;
    case 4:
        sv10.vy = 0x1000;
        D_800EC2A0_player.up.vy = 0x1000;
        if (D_800EC2A0_player.state == 0x46) {
            sv10.vx = 0;
            sv10.vz = 0;
        } else {
            sv10.vx = -(D_800E53E0_pad.rightWorld.vx * D_800E53E0_pad.rightMag) >> 8;
            sv10.vz = -(D_800E53E0_pad.rightWorld.vz * D_800E53E0_pad.rightMag) >> 8;
        }
        { u32 dd;
        v = sv10.vx - (dd = D_800EC2A0_player.up.vx);
        if (abs(v) > 0x80) {
            if (v > 0) {
                D_800EC2A0_player.up.vx = dd + 0x80;
            } else {
                D_800EC2A0_player.up.vx = dd - 0x80;
            }
        } else {
            D_800EC2A0_player.up.vx = sv10.vx;
        } }
        { u32 dd;
        v = sv10.vz - (dd = D_800EC2A0_player.up.vz);
        if (abs(v) > 0x80) {
            if (v > 0) {
                D_800EC2A0_player.up.vz = dd + 0x80;
            } else {
                D_800EC2A0_player.up.vz = dd - 0x80;
            }
        } else {
            D_800EC2A0_player.up.vz = sv10.vz;
        } }
        break;
    }
    D_800EC2A0_player.prevDir = D_800EC2A0_player.dir;
    if (D_800EC2A0_player.heldGadget == 1 && D_800EC2A0_player.state == 0x81) {
        u16 t;
        D_800EC2A0_player.blendTimer = 0xFFFE;
        if (D_800E53E0_pad.rightSide < 0) {
            t = sc->unk48[2].unk0;
        } else {
            t = sc->unk48[2].unk2;
        }
        if (D_800EC2A0_player.blendFrame != t) {
            D_800EC2A0_player.blendFrame = t;
            D_800EC2A0_player.animFrac = 0;
        }
        {
            s32 t;
            v = abs(D_800E53E0_pad.rightSide * 4);
            v = v < 0 ? 0 : (v > 0x1000 ? 0x1000 : v);
            if (v - D_800EC2A0_player.animFrac > 0x80) {
                D_800EC2A0_player.animFrac += 0x80;
            } else if (v - D_800EC2A0_player.animFrac < -0x80) {
                D_800EC2A0_player.animFrac -= 0x80;
            } else {
                D_800EC2A0_player.animFrac = v;
            }
        }
        if (D_800EC410_game.unk815A != 0xB) {
            if (D_800EC2A0_player.cookies > 0 && (D_800EC2A0_player.groundY > D_800EC2A0_player.posY || D_800E53E0_pad.rightTravel >= 0x29)) {
                Eff *f = Collision_AllocShape_80072280();
                if (f) {
                    f->unk18 = D_800EC2A0_player.dir;
                    f->unk0 = D_800F51E0_gadgets.netPos.vx;
                    f->unk4 = D_800F51E0_gadgets.netPos.vy;
                    f->unk8 = D_800F51E0_gadgets.netPos.vz;
                    f->unk20 = 0x80;
                    Collision_Set_80071EA4(8, f, &D_800EC2A0_player);
                    f->unk24 = 0x100;
                    f->unk26 = 0;
                }
            }
        }
    }
    if (D_800EC2A0_player.heldGadget == 0) {
        if (D_800F51E0_gadgets.u.stunClub.hitA && ((Ptr2C *)D_800F51E0_gadgets.u.stunClub.hitA)->unk2C) {
            Pad_Vibrate_8001418C(0, 1, 1);
        }
        if (D_800F51E0_gadgets.u.stunClub.hitB && ((Ptr2C *)D_800F51E0_gadgets.u.stunClub.hitB)->unk2C) {
            Pad_Vibrate_8001418C(0, 1, 1);
        }
        D_800F51E0_gadgets.u.stunClub.hitA = 0;
        D_800F51E0_gadgets.u.stunClub.hitB = 0;
    }
    {
        if (D_800EC2A0_player.heldGadget == 6 && D_800EC2A0_player.state == 0x84 && D_800EC2A0_player.moveY < -7) {
            Eff *f = Collision_AllocShape_80072280();
            if (f) {
                f->unk18.vx = 0;
                f->unk18.vy = -0x1000;
                f->unk18.vz = 0;
                f->unk0 = D_800EC2A0_player.posX;
                f->unk4 = D_800EC2A0_player.posY - 0x100;
                f->unk8 = D_800EC2A0_player.posZ;
                f->unk20 = 0x80;
                Collision_Set_80071EA4(6, f, &D_800EC2A0_player);
                f->unk24 = 0x12;
                f->unk26 = 0x201;
            }
        }
    }
    if (D_800EC2A0_player.heldGadget == 7 && D_800EC410_game.unk815A != 0xB &&
        (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x400)) {
        Gadget_Switch_8007ACC4(7, 7);
    }
    D_800EC2A0_player.velX += D_800EC2A0_player.accelX;
    D_800EC2A0_player.velY += D_800EC2A0_player.accelY;
    D_800EC2A0_player.velZ += D_800EC2A0_player.accelZ;
    D_800EC2A0_player.velX = D_800EC2A0_player.velX < -0x40000 ? -0x40000 : (D_800EC2A0_player.velX > 0x40000 ? 0x40000 : D_800EC2A0_player.velX);
    D_800EC2A0_player.velZ = D_800EC2A0_player.velZ < -0x40000 ? -0x40000 : (D_800EC2A0_player.velZ > 0x40000 ? 0x40000 : D_800EC2A0_player.velZ);
    D_800EC2A0_player.velY = D_800EC2A0_player.velY < -0x80000 ? -0x80000 : (D_800EC2A0_player.velY > 0x80000 ? 0x80000 : D_800EC2A0_player.velY);
    if (D_800EC2A0_player.velY == 0x80000) {
        D_800EC2A0_player.fallFrames++;
    } else {
        D_800EC2A0_player.fallFrames = 0;
    }
    D_800EC2A0_player.flags = 0;
    Player_Draw_80063688();
    {
        s32 x;
        s32 y;
        s32 z;
        D_800EC2A0_player.moveX = x = D_800EC2A0_player.velX / 4096;
        D_800EC2A0_player.moveY = y = D_800EC2A0_player.velY / 4096;
        D_800EC2A0_player.moveZ = z = D_800EC2A0_player.velZ / 4096;
        D_800EC2A0_player.accelX = D_800EC2A0_player.velX - (x << 12);
        D_800EC2A0_player.accelY = D_800EC2A0_player.velY - (y << 12);
        D_800EC2A0_player.accelZ = D_800EC2A0_player.velZ - (z << 12);
        D_800EC2A0_player.prevVelX = x;
        D_800EC2A0_player.prevVelZ = z;
        D_800EC2A0_player.prevVelY = y;
    }
    D_800EC2A0_player.lastPos[0] = D_800EC2A0_player.posX;
    D_800EC2A0_player.lastPos[1] = D_800EC2A0_player.posY;
    D_800EC2A0_player.lastPos[2] = D_800EC2A0_player.posZ;
    sc->unk48 = (Anim *)(D_800EC2A0_player.state < 0x80 ? D_800F4EA0_playerAnimSets[0].unk4 : D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unk4);
    sc->unk50 = D_800F4EA0_playerAnimSets[D_800EC2A0_player.heldGadget + 1].unkC;
    Player_RunStateScript_800644B4((s32)sc->unk48, D_800F4EA0_playerAnimSets[0].unkC);
    if (D_800EC2A0_player.heldGadget != 9) {
        Player_RunStateScript_800644B4((s32)sc->unk48, sc->unk50);
    }
    if (D_800EC2A0_player.blendTimer > 0xFFFD) {
        D_800EC2A0_player.blendTimer = 0;
    } else if (D_800EC2A0_player.blendTimer != 0) {
        D_800EC2A0_player.blendTimer--;
    }
    if (D_800EC2A0_player.squashTimer > 0) {
        D_800EC2A0_player.squashTimer--;
    }
    if (D_800F4E70_hudPanels.unk1E > 0) {
        D_800F4E70_hudPanels.unk1E--;
    }
    if (D_800EC410_game.playerMode == 0xA) {
        if (D_800E53E0_pad.state.any != 0 || (D_800E53E0_pad.held & 0xFFF) || D_800EC2A0_player.idleTimer == 0) {
            Player_SetMode_8007B3D4(0);
        } else {
            D_800EC2A0_player.idleTimer--;
        }
    }
}
