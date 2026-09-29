#include "ctx.h"

typedef struct Struct800530F0Sub {
    char unk00[0x10];
    u16 unk10;
} Struct800530F0Sub;

typedef struct Struct800530F0 {
    char unk00[0x44];
    s16 unk44;
    s16 unk46;
    char unk48[0x5C - 0x48];
    u16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char unk81[0x88 - 0x81];
    Struct800530F0Sub *unk88;
    char unk8C[0xE0 - 0x8C];
    u32 unkE0;
} Struct800530F0;

extern void func_800571E4(Struct800530F0 *);
extern void Obj_PlaySE_80055424(Struct800530F0 *, s32);
extern void func_80057524(Struct800530F0 *, s32, s32, s32, s32);

void func_800530F0(Struct800530F0 *arg0) {
    arg0->unk80 = 0xB;
    arg0->unk7F = 4;
    arg0->unk5C = arg0->unk88->unk10;
    func_800571E4(arg0);
    Obj_PlaySE_80055424(arg0, 0x68);
    arg0->unkE0 &= ~1;
    func_80057524(arg0, 4, 0, 0, 0);
    arg0->unk44 = 0x2D;
    arg0->unk46 = 0x72;
}
