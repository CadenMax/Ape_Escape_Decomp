#include "ctx.h"

typedef struct UnkStruct801806C0 {
    u8 pad0[0x30];
    u16 unk30;
    u16 unk32;
} UnkStruct801806C0;

typedef struct SpuRegs {
    u8 pad0[0x184];
    s16 mvolL;
    s16 mvolR;
} SpuRegs;

extern UnkStruct801806C0 D_801806C0;
extern s16 func_80132920(s16 arg0, s16 arg1);

void func_801338CC(s16 arg0, s16 arg1) {
    SpuRegs *spu = (SpuRegs *)0x1F801C00;
    s16 l;
    s16 r;

    if (D_801806C0.unk30 != 0 && arg0 < 0x80 && arg1 < 0x80) {
        l = arg0 << 8;
        r = arg1 << 8;
        if (D_801806C0.unk32 != 0) {
            r = func_80132920(l, r);
            l = r;
        }
        spu->mvolL = l;
        spu->mvolR = r;
    }
}
