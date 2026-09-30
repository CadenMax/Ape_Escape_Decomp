#include "ctx.h"

typedef struct Unk8016F3F4 {
    s8 pad0[0x180];
    s16 unk180;
    s16 unk182;
} Unk8016F3F4;

extern Unk8016F3F4 *D_8016F3F4_spuRegs;

void Snd_SetMasterVolume_80128098(s32 l, s32 r) {
    s32 volL;
    s16 volR;

    if (l & 0x80) {
        volL = (l << 7) + 0x7FFF;
    } else {
        volL = l << 7;
    }
    if (r & 0x80) {
        volR = (r << 7) + 0x7FFF;
    } else {
        volR = r << 7;
    }
    D_8016F3F4_spuRegs->unk180 = volL;
    D_8016F3F4_spuRegs->unk182 = volR;
}
