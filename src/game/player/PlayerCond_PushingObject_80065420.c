#include "ctx.h"
#include "player.h"

typedef struct ScratchPad {
    s16 moveDiffX;                      // 0x00 x of Player_Update's moveDiff (scratch +0x00 SVECTOR)
    s16 unk2;
    u16 moveDiffZ;                      // 0x04 z of moveDiff
} ScratchPad;

extern Player D_800EC2A0_player;

// Player condition 21: touching a contact of kind 0xA (sub-kinds 3 and 9 excluded) while moveDiff (scratch 0x1F800000: moveX/Z - prevVelX/Z, normalised) points within about 30 degrees of straight against the facing (dot < -0xDDB000). Walk/run states 3/4/5/7 -> 0x26 with action 10.
s32 PlayerCond_PushingObject_80065420(void) {
    ScratchPad *sp;
    u32 val;

    sp = (ScratchPad *)0x1F800000;
    val = D_800EC2A0_player.contact;
    return ((val >> 28) == 0xA) && ((val & 0xF000) != 0x3000) &&
           ((val & 0xF000) != 0x9000) &&
           (((sp->moveDiffX * D_800EC2A0_player.dir.vx) +
             ((s16)sp->moveDiffZ * D_800EC2A0_player.dir.vz)) < (s32)0xFF225000);
}
