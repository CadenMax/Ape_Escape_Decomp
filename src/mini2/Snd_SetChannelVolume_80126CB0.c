#include "ctx.h"
#include "sound.h"

typedef struct Unk80170F48 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0xE - 0x4];
    s8 unkE;
    u8 unkF;
} Unk80170F48;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern Unk80170F48 *D_80170F48;
extern Unk80170F48 *D_80170F4C_sndChannel;
extern void Snd_UpdateVoiceVolume_801265A0(u8, SndVoice *);

void Snd_SetChannelVolume_80126CB0(s16 arg0, s16 arg1, s16 arg2) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    u8 i;

    p += arg0;
    D_80170F48 = (Unk80170F48 *)p->data;
    D_80170F4C_sndChannel = &((Unk80170F48 *)p->data)[arg1 + 1];
    D_80170F4C_sndChannel->unk3 = arg2;
    D_80170F4C_sndChannel->unkE = (arg2 * D_80170F48->unk0) >> 7;

    for (i = 0; i < 0x18; i++) {
        SndVoice *e = &D_8016E370_sndVoices[i];
        if ((e->active == 1) && (e->isSE == 0) && (e->bank == p->bank) &&
            (e->seq == arg0) && (e->midiCh == arg1)) {
            Snd_UpdateVoiceVolume_801265A0(i, e);
        }
    }
}
