#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;
extern void Snd_FadeSeqTo_800A3034(s32 arg0, s32 arg1, s32 arg2);

// Fades the music (handle D_800BF730_sound+6) to silence over 0x5A frames and sets startedBgmSeq to -1
// (e.g. when the title's idle timer starts the attract demo).
s32 Sound_FadeOutBGM_800876E4(void) {
    if (D_800BF730_sound.bgmSeq >= 0) {
        Snd_FadeSeqTo_800A3034(D_800BF730_sound.bgmSeq, 0x5A, 0);
        D_800BF730_sound.startedBgmSeq = -1;
    }

    return 0;
}
