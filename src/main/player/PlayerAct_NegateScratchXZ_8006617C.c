#include "ctx.h"

typedef struct {
    u16 moveDiffX;             // 0x00 moveDiff.vx
    u16 pad1;
    u16 moveDiffZ;             // 0x04 moveDiff.vz
    u16 pad2;
    u16 newDirX;               // 0x08 newDir.vx
    u16 newDirY;               // 0x0A newDir.vy (cleared)
    u16 newDirZ;               // 0x0C newDir.vz
} ScratchXZ;

// Player action 10: scratch 0x1F800008 = -(scratch 0x1F800000) (reverses the blocked-movement vector). Walk/run -> 0x26 on cond 21.
void PlayerAct_NegateScratchXZ_8006617C(void) {
    ScratchXZ *reg = (ScratchXZ *)0x1F800000;
    u16 v1 = reg->moveDiffX;
    u16 a0 = reg->moveDiffZ;
    reg->newDirY = 0;
    v1 = -v1;
    a0 = -a0;
    reg->newDirX = v1;
    reg->newDirZ = a0;
}
