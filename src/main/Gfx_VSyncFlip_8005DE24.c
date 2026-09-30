#include "ctx.h"

typedef struct Unk800B9880 {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
} Unk800B9880;

extern Unk800B9880 D_800B9880_vsyncFlip;

extern void func_80028F1C(s32);
extern void func_80028D50(s32);
extern void func_80028CE0(s32);

void Gfx_VSyncFlip_8005DE24(void) {
    s32 var_a0;

    var_a0 = D_800B9880_vsyncFlip.unk00 + 1;
    if (D_800B9880_vsyncFlip.unk02 == 0) {
        D_800B9880_vsyncFlip.unk00 = var_a0;
        return;
    }
    if (var_a0 >= 2) {
        func_80028F1C(D_800B9880_vsyncFlip.unk08);
        func_80028D50(D_800B9880_vsyncFlip.unk04);
        func_80028CE0(D_800B9880_vsyncFlip.unk0C);
        if (D_800B9880_vsyncFlip.unk10 != 0) {
            func_80028CE0(D_800B9880_vsyncFlip.unk10);
        }
        var_a0 = 0;
        D_800B9880_vsyncFlip.unk02 = 0;
    }
    D_800B9880_vsyncFlip.unk00 = var_a0;
}
