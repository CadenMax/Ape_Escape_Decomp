#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;
extern void Snd_SetBankSEVolume_800A2720(s16, s16);
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_ResetVolume_80086500(s32 apply) {
    D_800BF730_sound.bgmVol = 0x4B;
    D_800BF730_sound.seVol = 0x7F;

    if (apply != 0) {
        if (D_800BF730_sound.bank[0] >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.bank[0], 0x7F);
        }

        if (D_800BF730_sound.bank[2] >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.bank[2], D_800BF730_sound.seVol);
        }

        if (D_800BF730_sound.bgmSeq < 0) {
            return 0;
        }

        Snd_SetSeqVolume_800A2508(D_800BF730_sound.bgmSeq, D_800BF730_sound.bgmVol);
    }

    return 0;
}
