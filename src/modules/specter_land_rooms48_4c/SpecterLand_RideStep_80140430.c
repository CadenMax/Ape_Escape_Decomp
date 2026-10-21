#include "ctx.h"
#include "specterride.h"
#include "ridecar.h"
#include "game.h"

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
    s16 duration;                       // path node duration (<= 0 ends the counted run / the branch)
    s16 next;                           // path node: index of the next node
} Node;

typedef struct {
    s16 prevPitch;                      // pitch of SE 0x50AD set last frame
    s16 pitch;                          // pitch of SE 0x50AD (0..0x1FFF), passed to Sound_SetSEPitch_80087D00
} Vol;

typedef struct {
    u8 pad0[0x22];
    s16 node;                           // 0x22 RoomObj.unk22, kind 13: current path node
    u8 pad24[0xE];
    u16 nodeCounter;                    // 0x32 RoomObj.unk32, kind 13: ride node counter (+1 per node, 0 at a node with duration <= 0)
    u8 pad34[2];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode (4 = runs empty)
} Obj;

extern Game D_800EC410_game;
extern RideCar D_800E7940_rideCar;
extern s16 D_80142C3C_vibeStrength;
extern s16 D_80142C3E_vibeLength;
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern Vol D_800B4E70_rideSEPitch;
extern s32 D_800EC2D4_playerMoveY;
extern s16 D_801434D2_noHop;

extern s32 SquareRoot0(s32);
extern void Sound_SetSEPitch_80087D00(s32, s32, s32);
extern s16 Sound_PlayLoopedAddSlot_80088590(s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopLoop_800881A8(s32, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);

// One node per frame. An R1/R2 press while riding (moveY < 0, set by RidePlayerUpdate) hops the car unless noHop is set or the car runs empty (mode 4): y offset -0x80 then gravity 0x10/frame, loops 0x50AD/0x50AE stop in the air and restart on landing (SE 0x19, Camera_Shake). Being in the air while the node counter is within branchStart..branchStart+15 (the 'P' marker) takes the branch track, whose end returns to the marker's branchReturn node.
s32 SpecterLand_RideStep_80140430(Obj *o) {
    Node *cur;
    Node *nxt;
    s32 d;
    s32 n;
    s32 i;

    if (D_80142C3E_vibeLength == 0) {
        D_80142C3C_vibeStrength = 0x6E;
        D_80142C3E_vibeLength = 2;
    } else {
        D_80142C3C_vibeStrength = 0;
        D_80142C3E_vibeLength--;
    }

    i = o->node;
    cur = &((Node *)D_800EC410_game.pathNodes)[i];
    nxt = &((Node *)D_800EC410_game.pathNodes)[o->node = cur->next];
    o->nodeCounter++;

    if (D_800E7940_rideCar.branchState == -1) {
        if (nxt->duration <= 0) {
            o->nodeCounter = 0;
        } else if ((s16)o->nodeCounter >= D_800E7940_rideCar.branchStart && D_800E7940_rideCar.branchStart + 15 >= (s16)o->nodeCounter &&
                   D_800E7940_rideCar.branchStart >= 0 && D_800E7940_rideCar.offY != 0) {
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
            o->node = D_800E7940_rideCar.branchNode;
            D_800E7940_rideCar.branchState = 0;
        }
    } else if (nxt->duration <= 0) {
        D_80142C3C_vibeStrength = 0xF0;
        o->node = D_800E7940_rideCar.branchReturn;
        D_800E7940_rideCar.branchState = -1;
        D_80142C3E_vibeLength = 5;
        d = (s16)(((Node *)D_800EC410_game.pathNodes)[o->node].y - ((Node *)D_800EC410_game.pathNodes)[i].y);
        if (d > 0) {
            D_800E7940_rideCar.offY -= d;
        }
    }

    if (D_801434C0_rideLoopSE_50AD.active != 0 && D_800E7940_rideCar.offY == 0) {
        n = SquareRoot0((cur->x - nxt->x) * (cur->x - nxt->x) + (cur->y - nxt->y) * (cur->y - nxt->y) +
                          (cur->z - nxt->z) * (cur->z - nxt->z));
        D_800E7940_rideCar.dist = n;
        D_800B4E70_rideSEPitch.pitch = D_800B4E70_rideSEPitch.prevPitch + (n - D_800E7940_rideCar.prevDist) * 12;
        if (D_800B4E70_rideSEPitch.pitch >= 0x2000) {
            D_800B4E70_rideSEPitch.pitch = 0x1FFF;
        }

        if (D_800B4E70_rideSEPitch.pitch < 0) {
            D_800B4E70_rideSEPitch.pitch = 0;
        }

        if (D_800B4E70_rideSEPitch.prevPitch != D_800B4E70_rideSEPitch.pitch) {
            Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rideLoopSE_50AD.handle, D_800B4E70_rideSEPitch.pitch);
        }

        D_800E7940_rideCar.prevDist = D_800E7940_rideCar.dist;
        D_800B4E70_rideSEPitch.prevPitch = D_800B4E70_rideSEPitch.pitch;
    }

    if (D_800E7940_rideCar.offY < 0) {
        D_80142C3C_vibeStrength = 0;
        D_800E7940_rideCar.velY += 0x10;
        D_800E7940_rideCar.offY += D_800E7940_rideCar.velY;
        if (D_800E7940_rideCar.offY >= 0) {
            D_800E7940_rideCar.offY = 0;
            D_800E7940_rideCar.velY = 0;

            if (D_801434C0_rideLoopSE_50AD.active == 0) {
                D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
                Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rideLoopSE_50AD.handle, D_800B4E70_rideSEPitch.pitch);
                D_801434C0_rideLoopSE_50AD.active = 1;
                D_800B4E70_rideSEPitch.prevPitch = 0x1000;
                D_800B4E70_rideSEPitch.pitch = 0x1000;
                D_800E7940_rideCar.prevDist = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active == 0) {
                D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
                D_801434C4_rideLoopSE_50AE.active = 1;
            }

            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x19);
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
        }
    } else if (D_800EC2D4_playerMoveY < 0 && D_801434D2_noHop == 0 && o->rideMode != 4) {
        D_800E7940_rideCar.velY = -0x80;
        D_800E7940_rideCar.offY = -0x80;

        if (D_801434C0_rideLoopSE_50AD.active != 0) {
            Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
            D_801434C0_rideLoopSE_50AD.active = 0;
        }

        if (D_801434C4_rideLoopSE_50AE.active != 0) {
            Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
            D_801434C4_rideLoopSE_50AE.active = 0;
        }
    } else {
        D_800E7940_rideCar.offY = 0;
    }

    if (D_80142C3C_vibeStrength > 0 && D_800EC410_game.playerMode == 2) {
        Pad_Vibrate_8001418C(1, D_80142C3C_vibeStrength, D_80142C3E_vibeLength);
    }

    if (o->rideMode != 4) {
        D_800EC2D4_playerMoveY = 0;
    }

    return 0;
}
