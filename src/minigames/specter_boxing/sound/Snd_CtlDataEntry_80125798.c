#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndTone *D_80170F44_sndTone;
extern SndVoice D_8016E370_sndVoices[];
extern SpuRegs *D_8016F3F4_spuRegs;
extern void Snd_SetReverbType_80127CE8(u8);
extern void Snd_SetReverbDepth_80127DAC(u8, u8);
extern void Snd_SetReverbFeedback_80127EE4(u8);
extern void Snd_SetReverbDelay_80127E3C(u8);

void Snd_CtlDataEntry_80125798(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    s16 i;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    switch (p->nrpnParam) {
    case 0:
        p->nrpnParam = 0;
        p->dataEntry = p->data2;
        goto end;
    case 4:
        D_80170F44_sndTone->adsr1 &= 0xFF;
        D_80170F44_sndTone->adsr1 |= (0x7F - p->data2) << 8;
        break;
    case 5:
        D_80170F44_sndTone->adsr1 &= 0xFF;
        D_80170F44_sndTone->adsr1 = D_80170F44_sndTone->adsr1 | ((0x7F - p->data2) << 8) | 0x8000;
        break;
    case 6:
        D_80170F44_sndTone->adsr1 &= 0xFF0F;
        D_80170F44_sndTone->adsr1 |= ((0x7F - p->data2) >> 3) << 4;
        break;
    case 7:
        D_80170F44_sndTone->adsr1 &= 0xFFF0;
        D_80170F44_sndTone->adsr1 |= p->data2 >> 3;
        break;
    case 8:
        D_80170F44_sndTone->adsr2 &= 0x3F;
        D_80170F44_sndTone->adsr2 |= (0x7F - p->data2) << 6;
        D_80170F44_sndTone->adsr2 |= 0x4000 - p->susDir;
        break;
    case 9:
        D_80170F44_sndTone->adsr2 &= 0x3F;
        D_80170F44_sndTone->adsr2 |= ((0x7F - p->data2) << 6);
        D_80170F44_sndTone->adsr2 |= 0x8000;
        D_80170F44_sndTone->adsr2 |= 0x4000 - p->susDir;
        break;
    case 10:
        D_80170F44_sndTone->adsr2 &= 0xFFC0;
        D_80170F44_sndTone->adsr2 |= (0x7F - p->data2) >> 2;
        break;
    case 11:
        D_80170F44_sndTone->adsr2 &= 0xFFC0;
        D_80170F44_sndTone->adsr2 = D_80170F44_sndTone->adsr2 | ((0x7F - p->data2) >> 2) | 0x20;
        break;
    case 12:
        if (p->data2 > 0x40) {
            p->susDir = 0x4000;
        } else {
            p->susDir = 0;
        }
        break;
    case 15:
        Snd_SetReverbType_80127CE8(p->data2);
        goto end;
    case 16:
        Snd_SetReverbDepth_80127DAC(p->data2, p->data2);
        goto end;
    case 17:
        Snd_SetReverbFeedback_80127EE4(p->data2);
        goto end;
    case 18:
    case 19:
        Snd_SetReverbDelay_80127E3C(p->data2);
        goto end;
    }

    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370_sndVoices[i];
        if (e->note == 1 && e->midiCh == (p->status & 0xF) && e->isSE == 0 && e->seq == seq &&
            (p->nrpnTone == 0xFF || e->tone == p->nrpnTone)) {
            D_8016F3F4_spuRegs->voice[i].adsr1 = D_80170F44_sndTone->adsr1;
            D_8016F3F4_spuRegs->voice[i].adsr2 = D_80170F44_sndTone->adsr2;
        }
    }
end:
    p->pos += 3;
}
