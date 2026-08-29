#include "ctx.h"

typedef struct Unk8013D4F0 {
    char unk00[0x48];
    s16 unk48;
    s16 unk4A;
    char unk4C[0x8F - 0x4C];
    u8 unk8F;
    char unk90[0x94 - 0x90];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    char unk9A[0xB4 - 0x9A];
    s32 unkB4;
    char unkB8[0xBC - 0xB8];
    u16 unkBC;
    u16 unkBE;
    u16 unkC0;
} Unk8013D4F0;

extern void func_8006D5C8(SVECTOR *);
extern s32 func_80058240(Unk8013D4F0 *, s32, s32, s32, s32, s32, s32);

void func_8013D4F0(Unk8013D4F0 *arg0) {
    SVECTOR sp20;

    if (arg0->unk8F != 0) {
        arg0->unk8F = arg0->unk8F + 1;
        arg0->unkBC = arg0->unkBC + arg0->unk94;
        arg0->unkBE = arg0->unkBE + arg0->unk96;
        arg0->unkC0 = arg0->unkC0 + arg0->unk98;
        sp20.vx = arg0->unkBC;
        sp20.vy = arg0->unkBE;
        sp20.vz = arg0->unkC0;
        func_8006D5C8(&sp20);
        arg0->unkB4 = func_80058240(arg0, 0x50, sp20.vx, sp20.vy, sp20.vz, arg0->unk48, arg0->unk4A);
        if (arg0->unk8F >= 0x33) {
            arg0->unk8F = 0;
        }
    }
}
