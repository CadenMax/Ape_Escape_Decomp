#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;
extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_SetBankSEVolume_800A2720(s16, s16);

// Sets two volumes, each capped at 0x7F; the driver is called only for a changed value. bgmVol is the BGM volume: the Sound
// Test's "R1 bgm Mute on/off" toggles it between 0 and 0x30 (with seVol 0x7F).
// seVol is the sound-effect volume: it goes to the effect banks whose handles
// Sound_LoadBank stores at D_800BF730_sound +0 / +4.
s32 Sound_SetVolume_800863BC(s32 seVol, s32 bgmVol) {
    if (seVol >= 0x80) {
        seVol = 0x7F;
    }

    if (seVol != D_800BF730_sound.seVol) {
        D_800BF730_sound.seVol = seVol;

        if (D_800BF730_sound.bank[0] >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.bank[0], seVol);
        }

        if (D_800BF730_sound.bank[2] >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.bank[2], D_800BF730_sound.seVol);
        }
    }

    if (bgmVol >= 0x80) {
        bgmVol = 0x7F;
    }

    if (bgmVol == D_800BF730_sound.bgmVol) {
        return 0;
    }

    D_800BF730_sound.bgmVol = bgmVol;

    if (D_800BF730_sound.bgmSeq < 0) {
        return 0;
    }

    Snd_SetSeqVolume_800A2508(D_800BF730_sound.bgmSeq, bgmVol);
    return 0;
}
