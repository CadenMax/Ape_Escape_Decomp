#include "ctx.h"
#include "sound.h"

extern SndVoice D_800E08B0_sndVoices[];
extern SndCtl D_800F7680_sndCtl;

s16 Snd_SetSEVoiceLimit_800A206C(s16 limit) {
    SndCtl *p;
    u16 i;
    u16 count;

    p = &D_800F7680_sndCtl;
    count = 0;

    if (limit < 0x19) {
        for (i = 0; i < 0x18; i++) {
            if (D_800E08B0_sndVoices[i].isSE != 0) {
                count++;
            }
        }

        if (count > limit) {
            limit = -1;
        } else {
            p->seVoiceMax = limit;
            limit = 0;
        }
    } else {
        limit = -1;
    }

    return limit;
}
