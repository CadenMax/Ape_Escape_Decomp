#include "ctx.h"
#include "player.h"
#include "pad.h"

typedef struct {
    u8 unk0[0x64];
    u16 leftMag;                        // 0x64 copy of Pad.leftMag (0-127)
} Scratch;

extern Pad D_800E53E0_pad;
extern Player D_800EC2A0_player;
extern KakeruParams D_800EC0D0_kakeruParams;
extern s32 D_800EC0E0_jump3;

// Player action 19, the mid-air second jump (the game's help text calls it the "2-step jump", PAL .bin
// 0x2A0733): vertical velocity = jump3, and a
// horizontal velocity steered by the stick (x runsp x jusp3) that also sets targetDir; with the stick
// neutral it keeps the previous horizontal velocity and only sets targetDir to the current facing.
void PlayerAct_TwoStepJump_80066234(void) {
    Scratch *p;
    s16 x;
    s16 z;

    p = (Scratch *)0x1F800000;

    if (D_800E53E0_pad.state.s.left != 0) {
        x = D_800E53E0_pad.leftWorld.vx;
        z = D_800E53E0_pad.leftWorld.vz;
        D_800EC2A0_player.targetDir.vy = 0;
        D_800EC2A0_player.targetDir.vx = x;
        D_800EC2A0_player.targetDir.vz = z;
        D_800EC2A0_player.prevVelX = ((x * p->leftMag >> 7) * D_800EC0D0_kakeruParams.runsp * D_800EC0D0_kakeruParams.jusp3) >> 12;
        D_800EC2A0_player.prevVelZ = ((z * p->leftMag >> 7) * D_800EC0D0_kakeruParams.runsp * D_800EC0D0_kakeruParams.jusp3) >> 12;
    } else {
        D_800EC2A0_player.targetDir = D_800EC2A0_player.dir;
    }

    D_800EC2A0_player.velY = D_800EC0E0_jump3 << 7;
    D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX;
    D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ;
}
