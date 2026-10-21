#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern u8 *D_80170F48_sndCurData;
extern SndChannel *D_80170F4C_sndChannel;

s16 Snd_StartFade_80126A54(s16 seq, s16 len, u16 ch, s16 target) {
    SndSeq *p;
    u8 ret;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];

    if (ch == 0xFFFF) {
        D_80170F48_sndCurData = p->data;
        p->fade.f.mOn[0] = 1;
        p->fade.f.mTarget[0] = target;
        p->fade.f.mLeft[0] = len;
        p->fade.f.mLen[0] = len;
        p->fade.f.mFrom[0] = D_80170F48_sndCurData[0];
        ret = D_80170F48_sndCurData[0];
    } else {
        D_80170F4C_sndChannel = (SndChannel *)(p->data + (ch * 0x10 + 0x10));
        p->fade.f.on[ch] = 1;
        p->fade.f.target[ch] = target;
        p->fade.f.left[ch] = len;
        p->fade.f.len[ch] = len;
        p->fade.f.from[ch] = D_80170F4C_sndChannel->volume;
        ret = D_80170F4C_sndChannel->volume;
    }

    p->fading = 1;
    return ret;
}
