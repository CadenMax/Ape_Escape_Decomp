#include "ctx.h"

typedef struct S_80113710 {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x5];
    u8 unk35;
    u8 unk36;
} S_80113710;

void func_80113710(S_80113710 *arg0) {
    arg0->unk36 = 0x45;
    arg0->unk2C = 0;
    arg0->unk35 = 0;
}
