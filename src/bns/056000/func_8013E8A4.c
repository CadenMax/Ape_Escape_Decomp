#include "ctx.h"

typedef struct Unk8013E8A4 {
    /* 0x00 */ u8 unk00[0x1E];
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u8 unk20[0x4];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 unk26[0x6];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ u8 unk2E[0x86];
    /* 0xB4 */ s32 unkB4;
} Unk8013E8A4;

extern s32 func_80058240(Unk8013E8A4 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_8013E8A4(Unk8013E8A4 *arg0) {
    arg0->unkB4 = func_80058240(arg0, 0xAA, arg0->unk24, (s16) (arg0->unk1E - 0x78), arg0->unk2C, 1, 0x202);
}
