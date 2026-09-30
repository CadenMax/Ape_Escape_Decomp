#include "ctx.h"

extern s16 D_800BF736_soundBgmSeq;
extern s16 D_800BF73E_soundBgmVolume;
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_SetBGMVolume_80086488(s32 arg0, s32 arg1) {
    s32 var_a1;

    var_a1 = arg1;
    if (arg0 != 0) {
        if (arg0 != 2) {
            var_a1 = 0x4B;
        }
    } else {
        var_a1 = D_800BF73E_soundBgmVolume;
    }
    if (D_800BF736_soundBgmSeq >= 0) {
        Snd_SetSeqVolume_800A2508(D_800BF736_soundBgmSeq, var_a1);
    }
    return 0;
}
