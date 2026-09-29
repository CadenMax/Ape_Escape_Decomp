#include "ctx.h"

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkEC410 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s8 unk10[0x70];
    UnkEC410Entry entries[1];
} UnkEC410;

typedef struct UnkArgSub {
    s8 unk0[4];
    u16 unk4;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
} UnkArg80039E70;

extern UnkE9D20 D_800E9D20[];
extern s32 D_800E7DC0;
extern UnkEC410 D_800EC410;

extern void func_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);

void func_80039E70(UnkArg80039E70 *arg0) {
    func_800161E0(arg0, &D_800E9D20[arg0->unk0->unk4], &D_800E7DC0);
    Model_Draw_80017CF4(&D_800EC410.entries[D_800EC410.unkC], &D_800E7DC0, arg0);
}
