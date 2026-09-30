#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
} SpuRegs;

extern SndCtl D_800F7680_sndCtl;
extern s16 Snd_MonoMix_800A1254(s16, s16);

void Snd_SetReverbDepth_800A21D4(s16 arg0, s16 arg1) {
    SpuRegs *spu;
    s16 left;
    s16 right;

    spu = (SpuRegs *)0x1F801C00;
    if (D_800F7680_sndCtl.reverbType != 0) {
        if (arg0 < 0x80) {
            if (arg1 < 0x80) {
                left = arg0 << 8;
                right = arg1 << 8;
                if (D_800F7680_sndCtl.mono != 0) {
                    right = Snd_MonoMix_800A1254(arg0 << 8, arg1 << 8);
                    left = right;
                }
                spu->unk184 = left;
                spu->unk186 = right;
            }
        }
    }
}
