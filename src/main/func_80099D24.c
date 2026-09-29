#include "ctx.h"

typedef struct UnkArgSub {
    s8 unk0[4];
    u16 unk4;
} UnkArgSub;

typedef struct UnkArg80039E70 {
    UnkArgSub *unk0;
    s8 unk4[12];
} UnkArg80039E70;

typedef struct UnkE9D20 {
    s32 unk0[8];
} UnkE9D20;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct UnkEC410 {
    s8 unk0[12];
    s32 unkC;
    s8 unk10[112];
    UnkEC410Entry entries[1];
} UnkEC410;

typedef struct UnkEC2A0 {
    s8 unk0[242];
    s8 unkF2;
} UnkEC2A0;

extern UnkArg80039E70 D_800EC120[];
extern UnkEC2A0 D_800EC2A0_player;
extern UnkE9D20 D_800E9D20[];
extern UnkE9D20 D_800F47F0[];
extern s32 D_800E7DC0;
extern UnkEC410 D_800EC410;

extern void func_800161E0(UnkArg80039E70 *, UnkE9D20 *, s32 *);
extern void func_8006D01C(UnkE9D20 *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, UnkArg80039E70 *);

void func_80099D24(void) {
    func_800161E0(&D_800EC120[D_800EC2A0_player.unkF2],
                  &D_800E9D20[D_800EC120[D_800EC2A0_player.unkF2].unk0->unk4],
                  &D_800E7DC0);
    func_8006D01C(&D_800F47F0[D_800EC120[D_800EC2A0_player.unkF2].unk0->unk4]);
    Model_Draw_80017CF4(&D_800EC410.entries[D_800EC410.unkC], &D_800E7DC0,
                  &D_800EC120[D_800EC2A0_player.unkF2]);
}
