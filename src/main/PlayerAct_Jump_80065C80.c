#include "ctx.h"

typedef struct {
    u8 pad0[0xF2];
    s8 unkF2;
    u8 padF3[0x114 - 0xF3];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} StructEC2A0;

typedef struct {
    s32 unk0;
    s32 gravt;
    s32 jump1;
    u8 padC[0x28 - 0xC];
    s32 jusp1;
} StructEC0D0;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} StructF51E0;

extern StructEC2A0 D_800EC2A0_player;
extern StructEC0D0 D_800EC0D0_kakeruParams;
extern StructF51E0 D_800F51E0_gadgets;

extern void func_80048450(void);

// Player action 1 (D_800B048C_playerActions[1]). Starts a jump (checked in
// PCSX-Redux: the R1 jump's velocity matches): vertical velocity (player +0x124) = (gravt + jump1) << 7,
// horizontal velocity (+0x114 / +0x11C) scaled by jusp1 percent.
void PlayerAct_Jump_80065C80(void) {
    s32 x, z, m;
    if (D_800EC2A0_player.unkF2 == 4) {
        if (D_800F51E0_gadgets.unk4 == 1) {
            D_800EC2A0_player.unk114 >>= 1;
            D_800EC2A0_player.unk11C >>= 1;
        }
        D_800F51E0_gadgets.unk4 = 0;
        D_800F51E0_gadgets.unk8 = 0;
    }
    func_80048450();
    x = D_800EC2A0_player.unk114 * D_800EC0D0_kakeruParams.jusp1 / 100;
    m = D_800EC0D0_kakeruParams.jump1;
    z = D_800EC2A0_player.unk11C * D_800EC0D0_kakeruParams.jusp1 / 100;
    D_800EC2A0_player.unk124 = (D_800EC0D0_kakeruParams.gravt + m) << 7;
    D_800EC2A0_player.unk114 = x;
    D_800EC2A0_player.unk120 = x;
    D_800EC2A0_player.unk11C = z;
    D_800EC2A0_player.unk128 = z;
}
