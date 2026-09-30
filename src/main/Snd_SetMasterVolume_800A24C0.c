#include "ctx.h"

typedef struct Unk800E1934 {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
} Unk800E1934;

extern Unk800E1934 *D_800E1934_spuRegs;

void Snd_SetMasterVolume_800A24C0(s32 left, s32 right) {
    s32 volL;
    s16 volR;

    if (left & 0x80) {
        volL = (left << 7) + 0x7FFF;
    } else {
        volL = left << 7;
    }
    if (right & 0x80) {
        volR = (right << 7) + 0x7FFF;
    } else {
        volR = right << 7;
    }
    D_800E1934_spuRegs->unk180 = volL;
    D_800E1934_spuRegs->unk182 = volR;
}
