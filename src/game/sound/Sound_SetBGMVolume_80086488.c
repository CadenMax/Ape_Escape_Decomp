#include "ctx.h"

extern s16 D_800BF736_soundBgmSeq;
extern s16 D_800BF73E_soundBgmVolume;
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_SetBGMVolume_80086488(s32 mode, s32 vol) {
    s32 v;

    v = vol;

    if (mode != 0) {
        if (mode != 2) {
            v = 0x4B;
        }
    } else {
        v = D_800BF73E_soundBgmVolume;
    }

    if (D_800BF736_soundBgmSeq >= 0) {
        Snd_SetSeqVolume_800A2508(D_800BF736_soundBgmSeq, v);
    }

    return 0;
}
