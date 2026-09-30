#include "ctx.h"
#include "sound.h"

typedef struct Adsr {
    u8 pad0[6];
    u16 unk6;
    u16 unk8;
} Adsr;

typedef struct Voice {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Voice;

typedef struct SpuRegs {
    Voice voice[24];
} SpuRegs;

extern SndSeq D_8017EBB8_sndSeqs[];
extern Adsr *D_80180704_sndTone;
extern SndVoice D_8017DB30_sndVoices[];
extern SpuRegs *D_8017EBB4_spuRegs;
extern void Snd_SetReverbType_80133808(u8);
extern void Snd_SetReverbDepth_801338CC(u8, u8);
extern void Snd_SetReverbFeedback_80133A04(u8);
extern void Snd_SetReverbDelay_8013395C(u8);

void Snd_CtlDataEntry_801312B8(u8 arg0) {
    SndSeq *p;
    SndVoice *e;
    s16 i;

    p = D_8017EBB8_sndSeqs;
    p = &p[arg0];
    switch (p->nrpnParam) {
    case 0:
        p->nrpnParam = 0;
        p->dataEntry = p->data2;
        goto end;
    case 4:
        D_80180704_sndTone->unk6 &= 0xFF;
        D_80180704_sndTone->unk6 |= (0x7F - p->data2) << 8;
        break;
    case 5:
        D_80180704_sndTone->unk6 &= 0xFF;
        D_80180704_sndTone->unk6 = D_80180704_sndTone->unk6 | ((0x7F - p->data2) << 8) | 0x8000;
        break;
    case 6:
        D_80180704_sndTone->unk6 &= 0xFF0F;
        D_80180704_sndTone->unk6 |= ((0x7F - p->data2) >> 3) << 4;
        break;
    case 7:
        D_80180704_sndTone->unk6 &= 0xFFF0;
        D_80180704_sndTone->unk6 |= p->data2 >> 3;
        break;
    case 8:
        D_80180704_sndTone->unk8 &= 0x3F;
        D_80180704_sndTone->unk8 |= (0x7F - p->data2) << 6;
        D_80180704_sndTone->unk8 |= 0x4000 - p->susDir;
        break;
    case 9:
        D_80180704_sndTone->unk8 &= 0x3F;
        D_80180704_sndTone->unk8 |= ((0x7F - p->data2) << 6);
        D_80180704_sndTone->unk8 |= 0x8000;
        D_80180704_sndTone->unk8 |= 0x4000 - p->susDir;
        break;
    case 10:
        D_80180704_sndTone->unk8 &= 0xFFC0;
        D_80180704_sndTone->unk8 |= (0x7F - p->data2) >> 2;
        break;
    case 11:
        D_80180704_sndTone->unk8 &= 0xFFC0;
        D_80180704_sndTone->unk8 = D_80180704_sndTone->unk8 | ((0x7F - p->data2) >> 2) | 0x20;
        break;
    case 12:
        if (p->data2 > 0x40) {
            p->susDir = 0x4000;
        } else {
            p->susDir = 0;
        }
        break;
    case 15:
        Snd_SetReverbType_80133808(p->data2);
        goto end;
    case 16:
        Snd_SetReverbDepth_801338CC(p->data2, p->data2);
        goto end;
    case 17:
        Snd_SetReverbFeedback_80133A04(p->data2);
        goto end;
    case 18:
    case 19:
        Snd_SetReverbDelay_8013395C(p->data2);
        goto end;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30_sndVoices[i];
        if (e->note == 1 && e->midiCh == (p->status & 0xF) && e->isSE == 0 && e->seq == arg0 &&
            (p->nrpnTone == 0xFF || e->tone == p->nrpnTone)) {
            D_8017EBB4_spuRegs->voice[i].unk8 = D_80180704_sndTone->unk6;
            D_8017EBB4_spuRegs->voice[i].unkA = D_80180704_sndTone->unk8;
        }
    }
end:
    p->pos += 3;
}

