#include "ctx.h"
#include "player.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern Player D_800EC2A0_player;
extern void func_800A3820(void *dst, s32 val, s32 len);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// // Effects 0x105 and 0x108 at Spike's chest, slightly in front of him (dir / 12). Only caller Gimmick_BreakableUpdate_8013E208.
void Effect_SpawnAtPlayer_8006AB70(void) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = D_800EC2A0_player.posX + ((s16)D_800EC2A0_player.dir.vx / 12);
    sp18.vy = D_800EC2A0_player.posY - 0x80;
    sp18.vz = D_800EC2A0_player.posZ + ((s16)D_800EC2A0_player.dir.vz / 12);
    sp10 = sp18;
    Effect_Spawn_80069918(0x105, &sp10);
    Effect_Spawn_80069918(0x108, &sp10);
}
