#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 *D_800B4EA4_sndCurData;

s16 Snd_StartFade_800A0E90(s16 seq, s16 frames, u16 ch, s16 target) {
    SndSeq *p;
    u8 ret;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];

    if (ch == 0xFFFF) {
        D_800B4EA4_sndCurData = p->data;
        p->fade.f.mOn[0] = 1;
        p->fade.f.mTarget[0] = target;
        p->fade.f.mLeft[0] = frames;
        p->fade.f.mLen[0] = frames;
        p->fade.f.mFrom[0] = D_800B4EA4_sndCurData[0];
        ret = D_800B4EA4_sndCurData[0];
    } else {
        D_800B4EA0_sndChannel = (SndChannel *)(p->data + (ch * 0x10 + 0x10));
        p->fade.f.on[ch] = 1;
        p->fade.f.target[ch] = target;
        p->fade.f.left[ch] = frames;
        p->fade.f.len[ch] = frames;
        p->fade.f.from[ch] = D_800B4EA0_sndChannel->volume;
        ret = D_800B4EA0_sndChannel->volume;
    }

    p->fading = 1;
    return ret;
}
