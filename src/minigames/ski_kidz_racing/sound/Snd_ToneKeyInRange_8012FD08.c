#include "ctx.h"
#include "sound.h"

extern SndTone *D_80180704_sndTone;

u8 Snd_ToneKeyInRange_8012FD08(u8 arg0, u8 tone, u8 key) {
    if (arg0 == 0xFF) {
        arg0 = 1;
    } else {
        D_80180704_sndTone += tone;
        arg0 = 0;

        if (key >= D_80180704_sndTone->keyLo) {
            arg0 = (D_80180704_sndTone->keyHi < key) ^ 1;
        }

        D_80180704_sndTone -= tone;
    }

    return arg0;
}
