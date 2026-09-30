#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];

s16 Snd_CloseSeq_80133714(s16 arg0) {
    SndSeq *p;
    s16 ret;

    p = D_8017EBB8_sndSeqs;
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
