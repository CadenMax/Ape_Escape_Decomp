#include "ctx.h"

typedef struct {
    u8 pad[0x18];
    u16 flyT;
    u8 pad2[0x1C];
    s32 tobjp;
} Struct_800EC0D0;

typedef struct {
    u8 pad[0x100];
    u16 unk100;
    u8 pad2[0x20];
    s32 unk124;
} Struct_800EC2A0;

extern Struct_800EC0D0 D_800EC0D0_kakeruParams;
extern Struct_800EC2A0 D_800EC2A0_player;

// Starts flying: resets the fly counter (+0x100) and sets vertical velocity
// from tobjp.
void func_80066028(void) {
    D_800EC2A0_player.unk100 = D_800EC0D0_kakeruParams.flyT;
    D_800EC2A0_player.unk124 = D_800EC0D0_kakeruParams.tobjp << 5;
}
