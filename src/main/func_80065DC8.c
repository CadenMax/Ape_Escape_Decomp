#include "ctx.h"

typedef struct {
    char pad0[0x10];
    s32 unk10;
    char pad14[0x1C];
    s32 unk30;
} UnkC0D0;

typedef struct {
    char pad0[0x114];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
} UnkC2A0;

extern UnkC2A0 D_800EC2A0_player;
extern UnkC0D0 D_800EC0D0;

void func_80065DC8(void) {
    D_800EC2A0_player.unk124 = D_800EC0D0.unk10 << 7;
    D_800EC2A0_player.unk114 = (D_800EC2A0_player.unk114 * D_800EC0D0.unk30) / 100;
    D_800EC2A0_player.unk11C = (D_800EC2A0_player.unk11C * D_800EC0D0.unk30) / 100;
}
