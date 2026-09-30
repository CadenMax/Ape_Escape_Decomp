#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndCtl D_800F7680_sndCtl;
extern s16 Snd_StartFade_800A0E90(s16, s16, u16, s16);

s16 Snd_FadeSeqTo_800A3034(s16 ch, s16 note, s16 vel) {
    SndSeq *p;
    s16 ret;

    p = D_800F5B80_sndSeqs;
    p = &p[ch];
    if (note >= 0x100) {
        goto fail;
    }
    if (vel >= 0x80) {
        goto fail;
    }
    if (p->playing == 0) {
        goto fail;
    }
    if (vel == 0) {
        p->fadeStop = 1;
    }
    ret = Snd_StartFade_800A0E90(ch, note, 0xFFFF, vel);
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

