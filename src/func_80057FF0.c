#include "ctx.h"

typedef struct Struct80051F3C {
    char unk00[0xE0];
    u32 unkE0;
} Struct80051F3C;

typedef struct Struct800E7860 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Struct800E7860;

typedef struct Struct800EC410 {
    char unk0[0x812E];
    u16 unk812E;
} Struct800EC410;

extern Struct800E7860 D_800E7860;
extern Struct800EC410 D_800EC410;
extern void func_80051EB8(Struct80051F3C *, s32);

void func_80057FF0(Struct80051F3C *arg0, s32 arg1, s32 arg2) {
    arg0->unkE0 |= 0x40000;
    switch (arg1) {
    case 0x6F:
        if (D_800EC410.unk812E == 0x4C) {
            func_80051EB8(arg0, 0);
        }
        break;
    case 0x23:
        D_800E7860.unk2 = arg2;
        D_800E7860.unk0 = 1;
        break;
    case 0x57:
        D_800E7860.unk2 = arg2;
        D_800E7860.unk0 = 4;
        break;
    case 0x2E:
    case 0x40:
    case 0x45:
        D_800E7860.unk2 = arg2;
        D_800E7860.unk0 = 2;
        break;
    case 0x3D:
        D_800E7860.unk2 = arg2;
        D_800E7860.unk0 = 3;
        break;
    case 0x1A:
        D_800E7860.unk1++;
        break;
    default:
        arg0->unkE0 &= 0xFFFBFFFF;
        break;
    }
}
