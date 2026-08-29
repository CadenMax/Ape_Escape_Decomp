#include "ctx.h"

typedef struct Unk8013FC08 {
    char pad0[0x94];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xE0 - 0x9A];
    s32 unkE0;
} Unk8013FC08;

void func_8013FC08(Unk8013FC08 *arg0, s16 arg1, s16 arg2) {
    arg0->unk96 = -0x2D;
    arg0->unk94 = arg1;
    arg0->unk98 = arg2;
    arg0->unkE0 = (arg0->unkE0 & ~0x20) | 0x400;
}
