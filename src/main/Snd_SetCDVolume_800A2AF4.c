#include "ctx.h"

typedef struct Unk800E1934 {
    u8 pad0[0x1B0];
    s16 unk1B0;
    s16 unk1B2;
} Unk800E1934;

extern u16 D_800F76B2_sndMono;
extern Unk800E1934 *D_800E1934_spuRegs;
extern s16 Snd_MonoMix_800A1254(s16, s16);

void Snd_SetCDVolume_800A2AF4(s16 arg0, s16 arg1) {
    s16 var_a2;
    s16 var_v1;

    var_a2 = arg0 << 8;
    var_v1 = arg1 << 8;
    if (D_800F76B2_sndMono != 0) {
        var_v1 = Snd_MonoMix_800A1254((s8) arg0 << 8, (s8) arg1 << 8);
        var_a2 = var_v1;
    }
    D_800E1934_spuRegs->unk1B0 = var_a2;
    D_800E1934_spuRegs->unk1B2 = var_v1;
}
