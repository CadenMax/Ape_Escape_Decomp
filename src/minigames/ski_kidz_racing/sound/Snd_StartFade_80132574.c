#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern u8 *D_80180708_sndCurData;
extern SndChannel *D_8018070C_sndChannel;

u8 Snd_StartFade_80132574(s16 seq, u8 frames, u16 ch, u8 target) {
    SndSeq *p;
    u8 ret;

    p = D_8017EBB8_sndSeqs;
    p += seq;

    if (ch == 0xFFFF) {
        D_80180708_sndCurData = p->data;
        p->fade.f.mOn[0] = 1;
        p->fade.f.mTarget[0] = target;
        p->fade.f.mLeft[0] = frames;
        p->fade.f.mLen[0] = frames;
        p->fade.f.mFrom[0] = D_80180708_sndCurData[0];
        ret = D_80180708_sndCurData[0];
    } else {
        D_8018070C_sndChannel = (SndChannel *)(p->data + (ch * 0x10 + 0x10));
        p->fade.f.on[ch] = 1;
        p->fade.f.target[ch] = target;
        p->fade.f.left[ch] = frames;
        p->fade.f.len[ch] = frames;
        p->fade.f.from[ch] = D_8018070C_sndChannel->volume;
        ret = D_8018070C_sndChannel->volume;
    }

    p->fading = 1;
    return ret;
}
