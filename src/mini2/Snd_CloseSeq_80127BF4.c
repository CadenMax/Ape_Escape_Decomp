#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];

s16 Snd_CloseSeq_80127BF4(s16 arg0) {
    SndSeq *p;
    s16 ret;

    p = D_8016F3F8_sndSeqs;
    p += arg0;
    if (p->playing == 0) {
        goto zero;
    }
    ret = -1;
    goto end;
zero:
    p->loaded = 0;
    p->seActive = 0;
    ret = 0;
end:
    return ret;
}
