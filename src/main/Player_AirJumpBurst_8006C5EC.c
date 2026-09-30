#include "ctx.h"
#include "player.h"

typedef struct Vec8 {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern Player D_800EC2A0_player;
extern u8 D_800B1F54[];

extern void func_800A3820(void *a0, s32 a1, s32 a2);
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Air-jump burst: emitter D_800B1F54 moving with Spike plus effects 4 and 3 at his chest. Called by PlayerCond_AirJumpPressed when it fires.
void Player_AirJumpBurst_8006C5EC(void) {
    Vec8 sp18;
    Vec8 sp20;
    Vec8 sp28;
    s32 i;

    func_800A3820(&sp20, 0, 8);
    sp20.vx = D_800EC2A0_player.posX;
    sp20.vy = D_800EC2A0_player.posY - 0x50;
    sp20.vz = D_800EC2A0_player.posZ;
    sp18 = sp20;
    func_800A3820(&sp28, 0, 8);
    sp28.vx = D_800EC2A0_player.moveX;
    sp28.vy = D_800EC2A0_player.moveY;
    sp28.vz = D_800EC2A0_player.moveZ;
    sp20 = sp28;
    Effect_SpawnRings_800702E4(&sp18, D_800B1F54, 1, 0, &sp20);
    i = 0;
    do {
        Effect_Spawn_80069918(4, &sp18);
        Effect_Spawn_80069918(3, &sp18);
        i++;
    } while (i < 2);
}
