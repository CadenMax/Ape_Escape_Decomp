#include "ctx.h"
#include "player.h"

typedef struct {
    u8 unk0[0x19C];
    SVECTOR unk19C;
} Struct800E53E0;

extern Player D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;
extern void func_8007B3D4(s32 arg0);

void func_800663B8(void) {
    D_800EC2A0_player.posX -= D_800EC2A0_player.dir.vx / 32;
    D_800EC2A0_player.posZ -= D_800EC2A0_player.dir.vz / 32;
    D_800EC2A0_player.unk120 = -D_800EC2A0_player.dir.vx * 16;
    D_800EC2A0_player.unk128 = -D_800EC2A0_player.dir.vz * 16;
    D_800EC2A0_player.velY = 0xFFFE2000;
    D_800EC2A0_player.unk74 = D_800E53E0.unk19C;
    D_800EC2A0_player.dir = D_800EC2A0_player.unk74;
    func_8007B3D4(0);
}
