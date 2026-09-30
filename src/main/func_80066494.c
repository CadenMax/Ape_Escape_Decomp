#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x19C];
    SVECTOR unk19C;
} Struct800E53E0;

extern Player D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;
extern void func_8007B3D4(s32 arg0);

void func_80066494(void) {
    Struct800E53E0 *src = &D_800E53E0;

    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.unk118 = 0;
    D_800EC2A0_player.posY += 0x10;
    D_800EC2A0_player.unk120 = D_800EC2A0_player.dir.vx * 16;
    D_800EC2A0_player.unk128 = D_800EC2A0_player.dir.vz * 16;
    D_800EC2A0_player.unk74 = src->unk19C;
    D_800EC2A0_player.dir = D_800EC2A0_player.unk74;
    func_8007B3D4(0);
}
