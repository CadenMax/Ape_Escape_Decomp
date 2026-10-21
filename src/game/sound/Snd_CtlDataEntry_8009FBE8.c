#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndTone *D_800B4EB0_sndTone;
extern SndVoice D_800E08B0_sndVoices[];
extern SpuRegs *D_800E1934_spuRegs;
extern void Snd_SetReverbType_800A2110(u8);
extern void Snd_SetReverbDepth_800A21D4(u8, u8);
extern void Snd_SetReverbFeedback_800A230C(u8);
extern void Snd_SetReverbDelay_800A2264(u8);

void Snd_CtlDataEntry_8009FBE8(u8 seq) {
    SndSeq *p;
    SndVoice *e;
    u16 i;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    switch (p->nrpnParam) {
    case 0:
        p->nrpnParam = 0;
        p->dataEntry = p->data2;
        goto end;
    case 4:
        D_800B4EB0_sndTone->adsr1 &= 0xFF;
        D_800B4EB0_sndTone->adsr1 |= (0x7F - p->data2) << 8;
        break;
    case 5:
        D_800B4EB0_sndTone->adsr1 &= 0xFF;
        D_800B4EB0_sndTone->adsr1 = D_800B4EB0_sndTone->adsr1 | ((0x7F - p->data2) << 8) | 0x8000;
        break;
    case 6:
        D_800B4EB0_sndTone->adsr1 &= 0xFF0F;
        D_800B4EB0_sndTone->adsr1 |= ((0x7F - p->data2) >> 3) << 4;
        break;
    case 7:
        D_800B4EB0_sndTone->adsr1 &= 0xFFF0;
        D_800B4EB0_sndTone->adsr1 |= p->data2 >> 3;
        break;
    case 8:
        D_800B4EB0_sndTone->adsr2 &= 0x3F;
        D_800B4EB0_sndTone->adsr2 |= (0x7F - p->data2) << 6;
        D_800B4EB0_sndTone->adsr2 |= 0x4000 - p->susDir;
        break;
    case 9:
        D_800B4EB0_sndTone->adsr2 &= 0x3F;
        D_800B4EB0_sndTone->adsr2 |= ((0x7F - p->data2) << 6);
        D_800B4EB0_sndTone->adsr2 |= 0x8000;
        D_800B4EB0_sndTone->adsr2 |= 0x4000 - p->susDir;
        break;
    case 10:
        D_800B4EB0_sndTone->adsr2 &= 0xFFC0;
        D_800B4EB0_sndTone->adsr2 |= (0x7F - p->data2) >> 2;
        break;
    case 11:
        D_800B4EB0_sndTone->adsr2 &= 0xFFC0;
        D_800B4EB0_sndTone->adsr2 = D_800B4EB0_sndTone->adsr2 | ((0x7F - p->data2) >> 2) | 0x20;
        break;
    case 12:
        if (p->data2 > 0x40) {
            p->susDir = 0x4000;
        } else {
            p->susDir = 0;
        }
        break;
    case 15:
        Snd_SetReverbType_800A2110(p->data2);
        goto end;
    case 16:
        Snd_SetReverbDepth_800A21D4(p->data2, p->data2);
        goto end;
    case 17:
        Snd_SetReverbFeedback_800A230C(p->data2);
        goto end;
    case 18:
    case 19:
        Snd_SetReverbDelay_800A2264(p->data2);
        goto end;
    }

    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0_sndVoices[i];
        if (e->note == 1 && e->midiCh == (p->status & 0xF) && e->isSE == 0 && e->seq == seq &&
            (p->nrpnTone == 0xFF || e->tone == p->nrpnTone)) {
            D_800E1934_spuRegs->voice[i].adsr1 = D_800B4EB0_sndTone->adsr1;
            D_800E1934_spuRegs->voice[i].adsr2 = D_800B4EB0_sndTone->adsr2;
        }
    }
end:
    p->pos += 3;
}
