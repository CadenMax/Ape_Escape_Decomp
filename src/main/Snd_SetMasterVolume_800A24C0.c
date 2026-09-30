#include "ctx.h"

typedef struct Unk800E1934 {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
} Unk800E1934;

extern Unk800E1934 *D_800E1934_spuRegs;

void Snd_SetMasterVolume_800A24C0(s32 arg0, s32 arg1) {
    s32 var_a0;
    s16 var_v1;

    if (arg0 & 0x80) {
        var_a0 = (arg0 << 7) + 0x7FFF;
    } else {
        var_a0 = arg0 << 7;
    }
    if (arg1 & 0x80) {
        var_v1 = (arg1 << 7) + 0x7FFF;
    } else {
        var_v1 = arg1 << 7;
    }
    D_800E1934_spuRegs->unk180 = var_a0;
    D_800E1934_spuRegs->unk182 = var_v1;
}
