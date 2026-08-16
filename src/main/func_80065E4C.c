#include "ctx.h"

typedef struct {
    char pad[0x114];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Struct_800EC2A0;

extern Struct_800EC2A0 D_800EC2A0;
extern s32 D_800EC0E4;

void func_80065E4C(void) {
    D_800EC2A0.unk120 = 0;
    D_800EC2A0.unk114 = 0;
    D_800EC2A0.unk128 = 0;
    D_800EC2A0.unk11C = 0;
    D_800EC2A0.unk124 = D_800EC0E4 << 7;
}
