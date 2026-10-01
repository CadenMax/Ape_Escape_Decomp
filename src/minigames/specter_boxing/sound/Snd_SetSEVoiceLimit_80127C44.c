#include "ctx.h"
#include "sound.h"

extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;

s16 Snd_SetSEVoiceLimit_80127C44(s16 limit) {
    SndCtl *p;
    u8 count;
    u8 i;
    s16 ret;

    ret = limit;
    count = 0;
    p = &D_80170F00_sndCtl;
    if (limit >= 0x19) {
        goto fail;
    }
    for (i = 0; i < 0x18; i++) {
        if (D_8016E370_sndVoices[i].isSE != 0) {
            count++;
        }
    }
    if (count > ret) {
        goto fail;
    }
    p->seVoiceMax = ret;
    ret = 0;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}
