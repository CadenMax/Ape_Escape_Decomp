#include "ctx.h"

typedef struct EntityB {
    char pad0[0x8F];
    u8 unk8F;
    char pad90[0xE0 - 0x90];
    u32 unkE0;
} EntityB;

extern u8 D_80145D40[];
extern void func_80070BD0(u8 *, s32, s32, s32);

void func_8014198C(EntityB *arg0) {
    if (((arg0->unkE0 >> 2) & 1) == 0) {
        func_80070BD0(&D_80145D40[arg0->unk8F * 0x10], 0, 0, 100);
    }
}
