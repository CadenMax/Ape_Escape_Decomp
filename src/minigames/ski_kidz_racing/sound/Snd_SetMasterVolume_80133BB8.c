#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_8017EBB4_spuRegs;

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

    D_8017EBB4_spuRegs->mainVolL = x;
    D_8017EBB4_spuRegs->mainVolR = y;
}
