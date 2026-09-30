#include "ctx.h"

typedef struct UnkEBB4 {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
} UnkEBB4;

extern UnkEBB4 *D_8017EBB4_spuRegs;

void Snd_SetMasterVolume_80133BB8(s32 left, s32 right) {
    s32 x;
    s16 y;

    if (left & 0x80) {
        x = (left << 7) + 0x7FFF;
    } else {
        x = left << 7;
    }
    if (right & 0x80) {
        y = (right << 7) + 0x7FFF;
    } else {
        y = right << 7;
    }
    D_8017EBB4_spuRegs->unk180 = x;
    D_8017EBB4_spuRegs->unk182 = y;
}
