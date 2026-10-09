#include "ctx.h"
#include "hud.h"
#include "game.h"
#include "camera.h"
#include "player.h"
#include "stageobj.h"
#include "gadget.h"


typedef struct {
    u8 pad0[0x80];
    s32 file;                           // 0x80 the 0xA000-byte buffer the idle animation file is read into
    s16 savedGadget;                    // 0x84 heldGadget when mode 10 started; restored when it ends
} Unk4E30;

extern Game D_800EC410_game;
extern HudPanels D_800F4E70_hudPanels;
extern Player D_800EC2A0_player;
extern Gadgets D_800F51E0_gadgets;
extern StageObj *D_800B4E84_stageObj;
extern s16 D_800F5234_captureTimer;
extern Unk4E30 *D_800B4E30_idleAnim;
extern CameraCtl D_800E6990_cameraCtl;
extern s32 D_800F4E90_hudPanelFlags;
extern void (*D_800B4E90_tankIdleCb)(s32);
extern u8 D_800E69D6_camSlingshotAim;
extern s16 D_800EC32C_playerBlendTimer;
extern s16 D_800EC3A0_playerFlyTimer;

extern void Camera_CallStageObjHook_8004B5B0(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern void Player_GroundImpact_8006BFE4(void);
extern void Player_SetState_80064268(s32);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Math_Sqrt_800465A4(s32);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Player_SetIdleAnim_80032AFC(s32);
extern void Camera_ExitLook_80048450(void);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Game_Transition_8005D130(s32, s32, s32);
extern s32 Stage_CaptureGoalMet_80097B40(void);
extern void Hud_ShowMonkeyPanel_80095324(s32);
extern void Mem_Sfree_8008C144(void *);

void Player_SetMode_8007B3D4(s32 mode) {
    SVECTOR v;
    Player *c10;
    Player *c11;
    Player *c16;
    Player *c17;
    Player *c21;
    Player *c4;
    Player *c5;
    Player *c7;
    Player *c8;
    Player *c9;
    StageObj *e16;
    StageObj *e17;
    StageObj *e4;
    StageObj *e5;
    s32 d1;
    s32 d2;
    s32 t;

    if (mode == 0xB || mode == 0xE) {
        D_800EC410_game.inputLock = 0xB;
        D_800F4E70_hudPanels.flags &= ~0x10;
        if (mode == 0xB) {
            D_800EC410_game.freezeFlags = 0xE;
        }
        D_800EC2A0_player.moveX = 0;
        D_800EC2A0_player.moveY = 0;
        D_800EC2A0_player.moveZ = 0;
        if (D_800EC2A0_player.heldGadget == 4 && D_800F51E0_gadgets.u.dashHoop.dashing != 0) {
            D_800F51E0_gadgets.u.dashHoop.dashing = 0;
            D_800F51E0_gadgets.u.dashHoop.charge = 0;
        }
        return;
    }
    switch (D_800EC410_game.playerMode) {
    case 0:
    case 5:
    case 6:
        switch (mode) {
        case 1:
            e4 = D_800B4E84_stageObj;
            c4 = &D_800EC2A0_player;
            c4->posX = e4->posX;
            c4->posY = e4->posY;
            c4->posZ = e4->posZ;
            c4->dir = e4->dir;
            e4->roomObj->flags |= 0x8000;
            c4->moveX = 0;
            c4->moveY = 0;
            c4->moveZ = 0;
            D_800EC410_game.playerMode = 1;
            Camera_CallStageObjHook_8004B5B0(0, 0);
            if (D_800EC410_game.room != 0x52) {
                Sound_PlaySE_800878D0(0xAC);
            }
            Gadget_Switch_8007ACC4(9, c4->heldGadget);
            Player_GroundImpact_8006BFE4();
            break;
        case 3:
            e5 = D_800B4E84_stageObj;
            c5 = &D_800EC2A0_player;
            c5->posX = e5->posX;
            c5->posY = e5->posY;
            c5->posZ = e5->posZ;
            c5->dir = e5->dir;
            e5->roomObj->flags |= 0x8000;
            c5->moveX = 0;
            c5->moveY = 0;
            c5->moveZ = 0;
            D_800EC410_game.playerMode = 3;
            Sound_PlaySE_800878D0(0xAF);
            Gadget_Switch_8007ACC4(9, c5->heldGadget);
            break;
        case 8:
            D_800EC410_game.playerMode = 8;
            D_800F5234_captureTimer = 0x26;
            break;
        case 5:
            D_800EC410_game.playerMode = mode;
            Player_SetState_80064268(0x38);
            c7 = &D_800EC2A0_player;
            c7->targetDir.vy = 0;
            c7->targetDir.vx = c7->climbX - c7->posX;
            c7->targetDir.vz = c7->climbZ - c7->posZ;
            VectorNormalSS(&c7->targetDir, &c7->targetDir);
            break;
        case 6:
            D_800EC410_game.playerMode = mode;
            Player_SetState_80064268(0x3D);
            c8 = &D_800EC2A0_player;
            d1 = Vec_Length_80046638(c8->posX - c8->segAX, 0, c8->posZ - c8->segAZ);
            d2 = Vec_Length_80046638(c8->posX - c8->segBX, 0, c8->posZ - c8->segBZ);
            t = (d2 << 12) / (d1 + d2);
            v.vx = c8->segBX - c8->segAX;
            v.vy = c8->segBY - c8->segAY;
            v.vz = c8->segBZ - c8->segAZ;
            c8->segPos = t;
            c8->segLen = Math_Sqrt_800465A4(VectorNormalSS(&v, &c8->segDir));
            break;
        case 10:
            D_800EC410_game.playerMode = mode;
            c9 = &D_800EC2A0_player;
            D_800B4E30_idleAnim->savedGadget = c9->heldGadget;
            Gadget_Switch_8007ACC4(9, c9->heldGadget);
            c9->state = 0x80;
            c9->animFrame = 0;
            if (D_800E6990_cameraCtl.slingshotAim == 1) {
                Camera_EndSlingshotAim_8004B530();
            }
            if (D_800E6990_cameraCtl.lookMode == 1) {
                D_800E6990_cameraCtl.lookMode = 0;
            }
            Player_SetIdleAnim_80032AFC(D_800B4E30_idleAnim->file);
            break;
        case 9:
            D_800EC410_game.playerMode = mode;
            Player_SetState_80064268(0x48);
            c10 = &D_800EC2A0_player;
            c10->prevVelZ = 0;
            c10->prevVelX = 0;
            c10->moveZ = 0;
            c10->moveX = 0;
            D_800F4E90_hudPanelFlags = 0;
            Camera_EndSlingshotAim_8004B530();
            Camera_ExitLook_80048450();
            break;
        case 12:
            D_800EC410_game.playerMode = mode;
            c11 = &D_800EC2A0_player;
            c11->flyWarpTimer = 0x1E;
            c11->posY -= 0x200;
            Player_SetState_80064268(0x24);
            c11->blendTimer = 0;
            break;
        case 7:
            D_800EC410_game.playerMode = mode;
            Player_SetState_80064268(0x2E);
            break;
        case 0:
            D_800EC410_game.playerMode = mode;
            D_800EC410_game.inputLock = 0;
            D_800EC410_game.freezeFlags = 0;
            break;
        case 13:
            D_800EC410_game.playerMode = mode;
            D_800EC3A0_playerFlyTimer = 0;
            break;
        default:
            D_800EC410_game.playerMode = mode;
            break;
        }
        break;
    case 1:
        D_800EC410_game.playerMode = mode;
        e16 = D_800B4E84_stageObj;
        if (e16->hp <= 0) {
            Sound_PlaySE_800878D0(0x79);
            Effect_Explosion_8006B450(e16->rootTrans[0], e16->rootTrans[1], e16->rootTrans[2]);
            D_800B4E90_tankIdleCb(1);
        } else {
            e16->roomObj->flags &= 0x7FFF;
            e16->roomObj->x = D_800EC2A0_player.posX;
            e16->roomObj->y = D_800EC2A0_player.posY;
            e16->roomObj->z = D_800EC2A0_player.posZ;
            e16->dir = D_800EC2A0_player.dir;
            e16->yAxis = D_800EC2A0_player.yAxis;
        }
        e16->remountDelay = 10;
        Player_SetState_80064268(8);
        c16 = &D_800EC2A0_player;
        c16->moveY = -0x1E;
        c16->velY = 0xFFFE2000;
        c16->prevVelY = 0xFFFE2000;
        c16->flags = 0;
        c16->posY -= 0xA2;
        if (D_800E69D6_camSlingshotAim == 1) {
            Camera_EndSlingshotAim_8004B530();
        }
        Gadget_Switch_8007ACC4(c16->prevGadget, c16->heldGadget);
        break;
    case 3:
        D_800EC410_game.playerMode = mode;
        Player_SetState_80064268(8);
        e17 = D_800B4E84_stageObj;
        c17 = &D_800EC2A0_player;
        e17->roomObj->x = c17->posX;
        e17->roomObj->y = c17->posY + 0x80;
        e17->roomObj->z = c17->posZ;
        e17->dir = c17->dir;
        e17->roomObj->flags &= 0x7FFF;
        e17->remountDelay = 10;
        c17->moveY = -0x1E;
        c17->velY = 0xFFFE2000;
        c17->prevVelY = 0xFFFE2000;
        c17->flags = 0;
        c17->posY -= 2;
        c17->dir.vx = -c17->dir.vx;
        c17->dir.vz = -c17->dir.vz;
        Gadget_Switch_8007ACC4(c17->prevGadget, c17->heldGadget);
        break;
    case 8:
        switch (mode) {
        case 0:
        default:
            D_800EC410_game.freezeFlags = 0;
            if (D_800EC410_game.level == 0x20) {
                Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
                D_800EC410_game.playerMode = mode;
            } else if (Stage_CaptureGoalMet_80097B40() != 0) {
                Game_Transition_8005D130(0x12, D_800EC410_game.room, D_800EC410_game.entrance);
            } else {
                Game_Transition_8005D130(3, D_800EC410_game.room, D_800EC410_game.entrance);
                Hud_ShowMonkeyPanel_80095324(0);
                D_800EC410_game.playerMode = mode;
            }
            break;
        case 9:
            D_800EC410_game.playerMode = mode;
            Player_SetState_80064268(0x48);
            c21 = &D_800EC2A0_player;
            c21->prevVelZ = 0;
            c21->prevVelX = 0;
            c21->moveZ = 0;
            c21->moveX = 0;
            D_800F4E90_hudPanelFlags = 0;
            break;
        }
        break;
    case 10:
        D_800EC410_game.playerMode = mode;
        Gadget_Switch_8007ACC4(D_800B4E30_idleAnim->savedGadget, -1);
        Mem_Sfree_8008C144((void *)D_800B4E30_idleAnim->file);
        Mem_Sfree_8008C144(D_800B4E30_idleAnim);
        Player_SetIdleAnim_80032AFC(0);
        Player_SetState_80064268(0);
        D_800EC32C_playerBlendTimer = 0;
        break;
    default:
        if (mode == 0xD) {
            D_800EC410_game.playerMode = mode;
            D_800EC3A0_playerFlyTimer = 0;
        } else {
            D_800EC410_game.playerMode = mode;
        }
        break;
    }
}
