#include "ctx.h"

typedef struct {
    char pad0[0x18];
    u16 unk18;
    char pad1[0x3C - 0x1A];
    s32 unk3C;
} Struct_800EC0D0;

typedef struct {
    char pad0[0x100];
    u16 unk100;
    char pad1[0x124 - 0x102];
    s32 unk124;
} Struct_800EC2A0;

extern Struct_800EC0D0 D_800EC0D0;
extern Struct_800EC2A0 D_800EC2A0_player;

void func_80066050(void) {
    D_800EC2A0_player.unk100 = D_800EC0D0.unk18;
    D_800EC2A0_player.unk124 = D_800EC0D0.unk3C << 5;
}
