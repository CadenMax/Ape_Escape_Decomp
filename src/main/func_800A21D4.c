#include "ctx.h"

typedef struct {
    u8 pad0[0x30];
    u16 unk30;
    u16 unk32;
} UnkStruct800F7680;

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
} SpuRegs;

extern UnkStruct800F7680 D_800F7680;
extern s16 func_800A1254(s16, s16);

void func_800A21D4(s16 arg0, s16 arg1) {
    SpuRegs *spu;
    s16 left;
    s16 right;

    spu = (SpuRegs *)0x1F801C00;
    if (D_800F7680.unk30 != 0) {
        if (arg0 < 0x80) {
            if (arg1 < 0x80) {
                left = arg0 << 8;
                right = arg1 << 8;
                if (D_800F7680.unk32 != 0) {
                    right = func_800A1254(arg0 << 8, arg1 << 8);
                    left = right;
                }
                spu->unk184 = left;
                spu->unk186 = right;
            }
        }
    }
}
