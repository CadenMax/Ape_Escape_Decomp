#include "ctx.h"

typedef struct {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    volatile u8 unk7F;
    volatile u8 unk80;
    u8 pad81[0x7];
    u8 *volatile unk88;
    u8 pad8C[0x42];
    volatile u8 unkCE;
} S_80056E70;

void func_80056E70(S_80056E70 *arg0, u8 arg1, u8 arg2) {
    u32 temp;
    u8 *tbl;

    temp = *((u8 *)arg0 + 0x7F);
    tbl = arg0->unk88;
    arg0->unk80 = arg1;
    arg0->unk7F = arg2;
    arg0->unkCE = temp;
    temp = arg2;
    arg0->unk5C = *(u16 *)(tbl + temp * 4);
}
