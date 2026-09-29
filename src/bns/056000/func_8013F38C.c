#include "ctx.h"

typedef struct Foo {
    char unk00[0x14];
    s32 unk14;
    char unk18[0x70 - 0x18];
} Foo;

typedef struct Bar {
    char unk00[0xC];
    s32 unkC;
    char unk10[0x70];
} Bar;

extern Foo D_80141380[];
extern Bar D_800EC410;
extern s32 D_800E7DC0;

extern s32 func_80051430(void *, s32, s32);
extern void func_8001486C(void *, s32);
extern void func_80030E80(s32, void *);
extern void Model_PoseBones_800157A0(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void func_80016EDC(void *, void *, void *);

void func_8013F38C(s32 arg0, s32 arg1) {
    s32 sp10[3];
    Foo *s0;
    s32 v0;

    s0 = &D_80141380[arg0];
    if (func_80051430((void *)((u8 *)s0 + 0x24), 0, 0) == 0) {
        v0 = arg1 << 8;
        sp10[2] = v0;
        sp10[1] = v0;
        sp10[0] = v0;
        func_8001486C((void *)((u8 *)s0 + 0x60), s0->unk14);
        func_80030E80(s0->unk14, sp10);
        Model_PoseBones_800157A0(s0, 3);
        Model_ProjectVerts_80016A80(s0);
        func_80016EDC((void *)(((u8 *)&D_800EC410 + 0x80) + D_800EC410.unkC * 0x4078), &D_800E7DC0, s0);
    }
}
