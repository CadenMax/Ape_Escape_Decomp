#include "ctx.h"

typedef struct {
    char pad0[0x114];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} UnkD_800EC2A0;

extern UnkD_800EC2A0 D_800EC2A0_player;
extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);

s32 func_80066B3C(s32 arg0) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0_player.unk120 - D_800EC2A0_player.unk114) / 64;
    dy = (D_800EC2A0_player.unk124 - D_800EC2A0_player.unk118) / 64;
    dz = (D_800EC2A0_player.unk128 - D_800EC2A0_player.unk11C) / 64;
    len = func_80046638(dx, dy, dz) * 64;
    if (arg0 < len) {
        D_800EC2A0_player.unk120 = D_800EC2A0_player.unk114 + (dx * arg0) / (len / 64);
        D_800EC2A0_player.unk124 = D_800EC2A0_player.unk118 + (dy * arg0) / (len / 64);
        D_800EC2A0_player.unk128 = D_800EC2A0_player.unk11C + (dz * arg0) / (len / 64);
        return len;
    }
    return 0;
}
