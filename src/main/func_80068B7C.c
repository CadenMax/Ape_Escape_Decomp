#include "ctx.h"

typedef struct UnkStruct_800EC2A0 {
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 unk3C[0x100 - 0x3C];
    s16 unk100;
} UnkStruct_800EC2A0;

extern UnkStruct_800EC2A0 D_800EC2A0_player;

extern void func_80068A50(void);
extern void func_8006CC88(void);

void func_80068B7C(void) {
    D_800EC2A0_player.unk38 = 0;
    D_800EC2A0_player.unk34 = 0;
    D_800EC2A0_player.unk30 = 0;
    func_80068A50();
    if (D_800EC2A0_player.unk100 < 0x10) {
        func_8006CC88();
    }
    D_800EC2A0_player.unk100++;
}
