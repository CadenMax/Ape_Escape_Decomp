#include "ctx.h"

typedef struct Unk801416DC {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x08];
    s16 unk5C;
    char pad5E[0x21];
    u8 unk7F;
    char pad80[0x08];
    u16 *unk88;
    char pad8C[0x41];
    u8 unkCD;
    u8 unkCE;
    char padCF[0x11];
    u32 unkE0;
} Unk801416DC;

extern void func_80052600(Unk801416DC *);
extern void func_80052884(Unk801416DC *);

s32 func_801416DC(Unk801416DC *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        arg0->unkE0 &= 0xFF3FFFFF;
        arg0->unkCE = arg0->unk7F;
        arg0->unk7F = arg0->unkCD;
        arg0->unk5C = arg0->unk88[arg0->unk7F * 2];
        func_80052600(arg0);
        func_80052884(arg0);
        return 1;
    }
    return 0;
}
