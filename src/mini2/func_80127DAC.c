#include "ctx.h"

typedef struct {
    u8 unk00[0x30];
    u16 unk30;
    u16 unk32;
} UnkStruct80170F00;

typedef struct {
    u8 unk000[0x184];
    s16 mvolL;
    s16 mvolR;
} SpuRegs;

extern UnkStruct80170F00 D_80170F00;
extern s16 func_80126E00(s16, s16);

void func_80127DAC(s16 arg0, s16 arg1) {
    volatile SpuRegs *spu = (volatile SpuRegs *)0x1F801C00;
    s16 l;
    s16 r;

    if (D_80170F00.unk30 != 0 && arg0 < 0x80 && arg1 < 0x80) {
        l = arg0 << 8;
        r = arg1 << 8;
        if (D_80170F00.unk32 != 0) {
            r = func_80126E00((s16)(arg0 << 8), (s16)(arg1 << 8));
            l = r;
        }
        spu->mvolL = l;
        spu->mvolR = r;
    }
}
