#include "ctx.h"
#include "player.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} Vec8;

extern Player D_800EC2A0_player;
extern void memset(void *dst, s32 val, s32 len);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Effects 0x105 and 0x108 0x80 above Spike's position (y grows down), offset by his dir / 12. Only caller Mechanism_BreakableUpdate_8013E208 (Cryptic Relics).
void Effect_SpawnAtPlayer_8006AB70(void) {
    Vec8 pos;
    Vec8 v;

    memset(&v, 0, 8);
    v.vx = D_800EC2A0_player.posX + ((s16)D_800EC2A0_player.dir.vx / 12);
    v.vy = D_800EC2A0_player.posY - 0x80;
    v.vz = D_800EC2A0_player.posZ + ((s16)D_800EC2A0_player.dir.vz / 12);
    pos = v;
    Effect_Spawn_80069918(0x105, &pos);
    Effect_Spawn_80069918(0x108, &pos);
}
