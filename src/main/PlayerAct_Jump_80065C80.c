#include "ctx.h"
#include "player.h"

typedef struct {
    s32 unk0;
    s32 gravt;
    s32 jump1;
    u8 padC[0x28 - 0xC];
    s32 jusp1;
} StructEC0D0;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} StructF51E0;

extern Player D_800EC2A0_player;
extern StructEC0D0 D_800EC0D0_kakeruParams;
extern StructF51E0 D_800F51E0_gadgets;

extern void Camera_ExitLook_80048450(void);

// Player action 1 (D_800B048C_playerActions[1]). Starts a jump (checked in
// PCSX-Redux: the R1 jump's velocity matches): vertical velocity (player +0x124) = (gravt + jump1) << 7,
// horizontal velocity (velX/velZ +0x120 / +0x128, and prevVelX/prevVelZ) scaled by jusp1 percent.
void PlayerAct_Jump_80065C80(void) {
    s32 x, z, m;
    if (D_800EC2A0_player.heldGadget == 4) {
        if (D_800F51E0_gadgets.unk4 == 1) {
            D_800EC2A0_player.prevVelX >>= 1;
            D_800EC2A0_player.prevVelZ >>= 1;
        }
        D_800F51E0_gadgets.unk4 = 0;
        D_800F51E0_gadgets.unk8 = 0;
    }
    Camera_ExitLook_80048450();
    x = D_800EC2A0_player.prevVelX * D_800EC0D0_kakeruParams.jusp1 / 100;
    m = D_800EC0D0_kakeruParams.jump1;
    z = D_800EC2A0_player.prevVelZ * D_800EC0D0_kakeruParams.jusp1 / 100;
    D_800EC2A0_player.velY = (D_800EC0D0_kakeruParams.gravt + m) << 7;
    D_800EC2A0_player.prevVelX = x;
    D_800EC2A0_player.velX = x;
    D_800EC2A0_player.prevVelZ = z;
    D_800EC2A0_player.velZ = z;
}
