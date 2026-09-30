#include "ctx.h"

typedef struct Struct800E1934 {
    char unk0[0x1B4];
    s16 unk1B4;
    s16 unk1B6;
} Struct800E1934;

extern Struct800E1934 *D_800E1934_spuRegs;
extern u16 D_800F76B2_sndMono;
extern s16 Snd_MonoMix_800A1254(s16, s16);

void Snd_SetExtVolume_800A2B50(s16 left, s16 right) {
    s16 volL;
    s16 volR;

    volL = left << 8;
    volR = right << 8;
    if (D_800F76B2_sndMono != 0) {
        volR = Snd_MonoMix_800A1254((s8) left << 8, (s8) right << 8);
        volL = volR;
    }
    D_800E1934_spuRegs->unk1B4 = volL;
    D_800E1934_spuRegs->unk1B6 = volR;
}
