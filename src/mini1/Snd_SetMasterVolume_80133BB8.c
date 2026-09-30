#include "ctx.h"

typedef struct UnkEBB4 {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
} UnkEBB4;

extern UnkEBB4 *D_8017EBB4_spuRegs;

void Snd_SetMasterVolume_80133BB8(s32 arg0, s32 arg1) {
    s32 x;
    s16 y;

    if (arg0 & 0x80) {
        x = (arg0 << 7) + 0x7FFF;
    } else {
        x = arg0 << 7;
    }
    if (arg1 & 0x80) {
        y = (arg1 << 7) + 0x7FFF;
    } else {
        y = arg1 << 7;
    }
    D_8017EBB4_spuRegs->unk180 = x;
    D_8017EBB4_spuRegs->unk182 = y;
}
