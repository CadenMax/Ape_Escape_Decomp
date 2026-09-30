#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad[0x19C];
    s16 unk19C;
    s16 pad2;
    s16 unk1A0;
} Struct800E53E0;

extern Player D_800EC2A0_player;
extern Struct800E53E0 D_800E53E0;
extern void func_80066088(Player *arg0);

void func_80066658(void) {
    D_800EC2A0_player.unk74.vy = 0;
    D_800EC2A0_player.unk74.vx = -D_800E53E0.unk1A0;
    D_800EC2A0_player.unk74.vz = D_800E53E0.unk19C;
    func_80066088(&D_800EC2A0_player);
}
