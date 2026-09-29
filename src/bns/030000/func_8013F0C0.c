#include "ctx.h"

typedef struct {
    unsigned char pad0[0x24];
    int x, y, z;
} Player;

extern Player D_800EC2A0_player;
extern unsigned short D_800AE9D0, D_800AE9D2;
extern unsigned char D_8013F248[];
extern void Effect_SpawnFrom_8006974C(int, SVECTOR *, void *, int);

void func_8013F0C0(void)
{
    int i;
    SVECTOR position;
    for (i = 0; i < (((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 7) + 3; i++) {
        position.vx = D_800EC2A0_player.x + (((D_800AE9D2 = D_800AE9D2 * 5 + 1) >> 8) & 127) - 64;
        position.vy = D_800EC2A0_player.y;
        position.vz = D_800EC2A0_player.z + (((D_800AE9D2 = D_800AE9D2 * 5 + 1) >> 8) & 127) - 64;
    }
    Effect_SpawnFrom_8006974C(200, &position, D_8013F248, 0);
}
