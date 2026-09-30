#include "ctx.h"

typedef struct Unk8016F3F4 {
    s8 pad0[0x180];
    s16 unk180;
    s16 unk182;
} Unk8016F3F4;

extern Unk8016F3F4 *D_8016F3F4_spuRegs;

void Snd_SetMasterVolume_80128098(s32 arg0, s32 arg1) {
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
    D_8016F3F4_spuRegs->unk180 = var_a0;
    D_8016F3F4_spuRegs->unk182 = var_v1;
}
