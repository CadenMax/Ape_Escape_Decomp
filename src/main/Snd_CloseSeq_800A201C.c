#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];

s16 Snd_CloseSeq_800A201C(s16 arg0) {
    SndSeq *p;
    s16 ret;

    p = D_800F5B80_sndSeqs;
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
