#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad[0x18];
    u16 flyT;
    u8 pad2[0x1C];
    s32 tobjp;
} Struct_800EC0D0;

extern Struct_800EC0D0 D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Starts flying: resets the fly counter (+0x100) and sets vertical velocity
// from tobjp.
void PlayerAct_FlyStartJump_80066028(void) {
    D_800EC2A0_player.flyTimer = D_800EC0D0_kakeruParams.flyT;
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.tobjp << 5;
}
