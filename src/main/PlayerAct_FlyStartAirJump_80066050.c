#include "ctx.h"
#include "player.h"

typedef struct {
    char pad0[0x18];
    u16 flyT;
    char pad1[0x3C - 0x1A];
    s32 tobnp;
} Struct_800EC0D0;

extern Struct_800EC0D0 D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Like PlayerAct_FlyStartJump_80066028 but with tobnp.
void PlayerAct_FlyStartAirJump_80066050(void) {
    D_800EC2A0_player.flyTimer = D_800EC0D0_kakeruParams.flyT;
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.tobnp << 5;
}
