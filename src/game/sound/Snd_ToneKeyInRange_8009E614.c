#include "ctx.h"
#include "sound.h"

extern SndTone *D_800B4EB0_sndTone;

s32 Snd_ToneKeyInRange_8009E614(s32 arg0, u8 tone, u8 key) {
    SndTone *p;

    if ((arg0 & 0xFF) == 0xFF) {
        arg0 = 1;
    } else {
        p = D_800B4EB0_sndTone + (tone & 0xFF);
        D_800B4EB0_sndTone = p;
        arg0 = 0;

        if ((key & 0xFF) >= p->keyLo) {
            arg0 = (p->keyHi < (key & 0xFF)) ^ 1;
        }

        D_800B4EB0_sndTone = p - (tone & 0xFF);
    }

    return arg0 & 0xFF;
}
