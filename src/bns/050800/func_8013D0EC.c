#include "ctx.h"

typedef struct Struct8013D0EC {
    u8 pad0[0x1E];
    u16 unk1E;
    u8 pad20[0x4];
    s16 unk24;
    u8 pad26[0x6];
    s16 unk2C;
    u8 pad2E[0x86];
    s32 unkB4;
} Struct8013D0EC;

extern s32 func_80058240(Struct8013D0EC *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_8013D0EC(Struct8013D0EC *arg0) {
    arg0->unkB4 = func_80058240(arg0, 0xAA, arg0->unk24, (s16) (arg0->unk1E - 0x78), arg0->unk2C, 1, 0x202);
}
