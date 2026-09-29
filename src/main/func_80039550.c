#include "ctx.h"

typedef struct {
    char pad[0xC8];
    u16 unkC8;
    u16 unkCA;
} StructE55C0_16C;

typedef struct {
    char pad[0x16C];
    StructE55C0_16C *unk16C;
} StructE55C0;

extern StructE55C0 D_800E55C0_monkeys;

typedef struct {
    char pad[0x8248];
    s32 unk8248;
} StructEC410;

extern StructEC410 D_800EC410;

typedef struct {
    char pad[0x20];
    s32 unk20;
} StructB4DD4;

extern StructB4DD4 *D_800B4DD4;

void func_80039550(s32 *arg0, u16 *arg1, u16 *arg2) {
    *arg1 = D_800E55C0_monkeys.unk16C->unkC8;
    *arg2 = D_800E55C0_monkeys.unk16C->unkCA;
    *arg0 = D_800EC410.unk8248 + D_800B4DD4->unk20;
}
