#include "ctx.h"

typedef struct Unk8013E5E8 {
    char pad0[0x1E];
    u16 unk1E;
    char pad20[0x4];
    s16 unk24;
    char pad26[0x6];
    s16 unk2C;
    char pad2E[0x86];
    s32 unkB4;
} Unk8013E5E8;

extern s32 func_80058240(Unk8013E5E8 *, s32, s32, s32, s32, s32, s32);

void func_8013E5E8(Unk8013E5E8 *arg0) {
    arg0->unkB4 = func_80058240(arg0, 0xAA, arg0->unk24, (s16)(arg0->unk1E - 0x78), arg0->unk2C, 1, 0x202);
}
