#include "ctx.h"

typedef struct S_sub {
    u8 pad[0xA];
    u16 unkA;
} S_sub;

typedef struct S_80053CD4 {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    S_sub *unk88;
    u8 pad8C[3];
    u8 unk8F;
    u8 pad90[0x18];
    u16 unkA8;
    u16 unkAA;
    u8 padAC[6];
    u16 unkB2;
} S_80053CD4;

void func_80053CD4(S_80053CD4 *arg0) {
    u16 temp;
    arg0->unk80 = 3;
    arg0->unk7F = 2;
    temp = arg0->unk88->unkA;
    arg0->unkB2 = 0;
    arg0->unkA8 = 0;
    arg0->unk8F = 0;
    arg0->unkAA = 0;
    arg0->unk5C = temp - 1;
}
