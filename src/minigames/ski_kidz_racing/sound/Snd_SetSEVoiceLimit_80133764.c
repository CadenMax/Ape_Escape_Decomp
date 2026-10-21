#include "ctx.h"
#include "sound.h"

extern SndVoice D_8017DB30_sndVoices[];
extern SndCtl D_801806C0_sndCtl;

s16 Snd_SetSEVoiceLimit_80133764(s16 limit) {
    SndCtl *p;
    u8 count;
    u8 i;

    p = &D_801806C0_sndCtl;
    count = 0;

    if (limit < 0x19) {
        for (i = 0; i < 0x18; i++) {
            if (D_8017DB30_sndVoices[i].isSE != 0) {
                count++;
            }
        }

        if ((s32)count > limit) {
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
