#include "ctx.h"
#include "player.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern Player D_800EC2A0_player;
extern u8 D_800B1F54_twoStepJumpRing[];

extern void memset(void *a0, s32 a1, s32 a2);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// 2-step jump burst: emitter D_800B1F54_twoStepJumpRing moving with Spike plus two each of effects 4 and 3, all 0x50 above his position (posY - 0x50). Called by PlayerCond_TwoStepJumpPressed when it fires.
void Player_TwoStepJumpBurst_8006C5EC(void) {
    Vec8 pos;
    Vec8 sp20;
    Vec8 move;
    s32 i;

    memset(&sp20, 0, 8);
    sp20.vx = D_800EC2A0_player.posX;
    sp20.vy = D_800EC2A0_player.posY - 0x50;
    sp20.vz = D_800EC2A0_player.posZ;
    pos = sp20;
    memset(&move, 0, 8);
    move.vx = D_800EC2A0_player.moveX;
    move.vy = D_800EC2A0_player.moveY;
    move.vz = D_800EC2A0_player.moveZ;
    sp20 = move;
    Effect_SpawnRings_800702E4(&pos, D_800B1F54_twoStepJumpRing, 1, 0, &sp20);
    i = 0;
    do {
        Effect_Spawn_80069918(4, &pos);
        Effect_Spawn_80069918(3, &pos);
        i++;
    } while (i < 2);
}
