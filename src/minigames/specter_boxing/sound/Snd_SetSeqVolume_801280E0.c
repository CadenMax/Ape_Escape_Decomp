#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern u8 *D_80170F48_sndCurData;
extern SndChannel *D_80170F4C_sndChannel;

extern void Snd_UpdateVoiceVolume_801265A0(u8);
extern s16 Snd_StartFade_80126A54(s16, s16, u16, s16);

s16 Snd_SetSeqVolume_801280E0(s16 seq, s16 vol) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    s16 ret;
    s16 i;

    if (seq < 0x18 && vol < 0x80) {
        p += seq;
        if (p->loaded != 0) {
            D_80170F48_sndCurData = p->data;
            ret = *D_80170F48_sndCurData;
            *D_80170F48_sndCurData = vol;
            D_80170F4C_sndChannel = (SndChannel *)(p->data + 0x10);

            for (i = 0; i < 0x10; i++) {
                D_80170F4C_sndChannel->outVol = (D_80170F4C_sndChannel->volume * vol) >> 7;
                D_80170F4C_sndChannel++;
            }

            for (i = 0; i < 0x18; i++) {
                if (D_8016E370_sndVoices[i].active == 1 && D_8016E370_sndVoices[i].bank == p->bank &&
                    D_8016E370_sndVoices[i].isSE == 0 && D_8016E370_sndVoices[i].seq == seq) {
                    Snd_UpdateVoiceVolume_801265A0(i);
                }
            }
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }

    return ret;
}

s16 func_8012828C(s16 seq, s16 ch, s16 target, s16 len) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    s16 ret;

    p += seq;
    if (p->loaded != 0) {
        ret = Snd_StartFade_80126A54(seq, len, ch, target);
    } else {
        ret = -1;
    }

    return ret;
}
