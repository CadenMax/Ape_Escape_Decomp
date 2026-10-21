#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern SndCtl D_800F7680_sndCtl;
extern SpuRegs *D_800E1934_spuRegs;
extern u8 *D_800B4EA8_sndProgram;
extern SndTone *D_800B4EB0_sndTone;
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 *D_800E1920_sndVelocityTable;
extern u8 D_800B4250_panTable[][2];
extern SndBank D_800E1240_sndBanks[];

extern u8 Snd_SENoteOff_8009E204(u8);
extern s32 Snd_AllocSEVoice_8009DD80(u8, u8);
extern u8 Snd_CalcPan_8009E864(u8, u8);
extern u16 Snd_CalcNoteVolume_8009E794(u8, u32, u8);
extern s16 Snd_CalcPitch_8009E674(s32, s32, s32, s32, s32);
extern s16 Snd_ApplyVolScale_800A12DC(u16, s32);
extern s16 Snd_MaxVolume_800A1254(s16, s16);
extern void Snd_SetKeyOnBit_8009E514(u8, u8);
extern void Snd_SetNoiseBit_8009E570(s32, u32);

static inline void setvol(s16 val, s16 ch) {
    SpuVoiceRegs *o = &D_800E1934_spuRegs->voice[ch];
    o->pitch = val;
}

void Snd_EvSENoteOn_8009C0DC(u8 seq) {
    SndSeq *c;
    SndCtl *g;
    SndVoice *v;
    SpuVoiceRegs *o;
    s32 d;
    s16 n;
    s16 id;
    s16 l;
    s16 r;
    u16 a;
    u16 b;
    s32 t;
    s32 k;
    SndTone *p;
    SndChannel *q;

    c = D_800F5B80_sndSeqs;
    c += seq;
    g = &D_800F7680_sndCtl;

    if (c->data2 == 0) {
        Snd_SENoteOff_8009E204(seq);
        return;
    }

    n = c->data1 - D_800B4EA8_sndProgram[6];
    d = n;
    if (d < 0) {
        return;
    }

    D_800B4EB0_sndTone += d;
    D_800B4EA0_sndChannel->bend = 0x40;
    id = (u8)Snd_AllocSEVoice_8009DD80(D_800B4EB0_sndTone->keyLo, D_800B4EB0_sndTone->keyHi);
    if (id == 0xFF) {
        c->pos += 4;
        g->eventOk = 0;
        return;
    }

    if (D_800B4EB0_sndTone->flags & 1) {
        D_800E08B0_sndVoices[id].released = 0;
        D_800E08B0_sndVoices[id].sustain = 1;
    } else {
        D_800E08B0_sndVoices[id].released = 1;
        D_800E08B0_sndVoices[id].sustain = 0;
    }

    {
        SndVoice *vb = D_800E08B0_sndVoices;
        v = &vb[id];
    }

    v->active = 1;
    v->note = c->data1;
    v->midiCh = c->status & 0xF;
    v->seq = seq;
    v->age = g->voices;
    v->tone = n;
    v->vibPhase = 0;
    v->damperHeld = 0;
    v->isSE = 1;
    v->noteKind = 4;
    v->sePriority = D_800B4EB0_sndTone->keyHi;
    v->seGroup = D_800B4EB0_sndTone->keyLo;
    v->bank = c->bank;
    v->seProg = c->seProg;
    v->seKey = c->seKey;
    v->volChan = D_800B4EA0_sndChannel->outVol;
    v->volProg = D_800B4EA8_sndProgram[1];
    v->volVel = D_800E1920_sndVelocityTable[c->data2 + 2];
    v->volTone = D_800B4EB0_sndTone->volume;
    v->panL = D_800B4250_panTable[Snd_CalcPan_8009E864(4, 0) >> 2][0];
    v->panR = D_800B4250_panTable[Snd_CalcPan_8009E864(4, 0) >> 2][1];
    q = D_800B4EA0_sndChannel;
    p = D_800B4EB0_sndTone;
    v->chanVolume = q->volume;
    v->fine = p->fine;
    v->bend = q->bend;
    v->bendRange = p->bendRange;
    v->vibRate = q->vibRate;
    v->tag = c->data3;
    v->root = p->root;
    v->portaOn = 0;
    v->volMode = D_800B4EB0_sndTone->volMode;
    v->pan = D_800B4EB0_sndTone->pan;
    v->pitchNote = 0x78;
    v->portaLeft = 0;
    g->voices += g->voices < 0x18;

    if (D_800B4EB0_sndTone->flags & 0x20) {
        if (D_800B4EB0_sndTone->flags & 0x40) {
            v->vibWave = D_800B4EA8_sndProgram[5];
        } else {
            v->vibWave = D_800B4EB0_sndTone->vibWave;
        }

        D_800E08B0_sndVoices[id].vibOn = 1;
        D_800E08B0_sndVoices[id].vibDepth = 0x7F;
    } else {
        v->vibOn = 0;
    }

    a = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(4, 0), 0);
    b = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(4, 0), 1);

    if (D_800B4EB0_sndTone->flags & 0x10) {
        t = D_800B4EA8_sndProgram[4];
    } else {
        t = D_800B4EB0_sndTone->bendRange;
    }

    if (c->seScaled) {
        s16 ch = id;
        s32 m = (u16)Snd_CalcPitch_8009E674(D_800B4EB0_sndTone->root, c->data1, (s8)D_800B4EB0_sndTone->fine, D_800B4EA0_sndChannel->bend, t) * c->pitchScale;
        SpuVoiceRegs *o2 = &D_800E1934_spuRegs->voice[ch];

        o2->pitch = m >> 12;
        l = Snd_ApplyVolScale_800A12DC(a, c->volScaleL);
        r = Snd_ApplyVolScale_800A12DC(b, c->volScaleR);
        D_800E08B0_sndVoices[id].useScale = 1;
    } else {
        setvol(Snd_CalcPitch_8009E674(D_800B4EB0_sndTone->root, c->data1, (s8)D_800B4EB0_sndTone->fine, D_800B4EA0_sndChannel->bend, t), id);
        l = Snd_ApplyVolScale_800A12DC(a, 0x1000);
        r = Snd_ApplyVolScale_800A12DC(b, 0x1000);
        D_800E08B0_sndVoices[id].useScale = 0;
    }

    if (g->mono) {
        l = r = Snd_MaxVolume_800A1254(l, r);
    }

    o = &D_800E1934_spuRegs->voice[id];
    k = id;
    o->volL = l;
    o->volR = r;
    o->addr = D_800B4EB0_sndTone->addr + D_800E1240_sndBanks[c->bank].spuAddr;
    o->adsr1 = D_800B4EB0_sndTone->adsr1;
    o->adsr2 = D_800B4EB0_sndTone->adsr2;
    Snd_SetKeyOnBit_8009E514(seq, id);

    if (c->seReverb) {
        if (k < 0x10) {
            g->reverbOnLo |= 1 << k;
        } else {
            g->reverbOnHi |= 1 << (k - 0x10);
        }
    } else if (D_800B4EB0_sndTone->flags & 0x80) {
        if (k < 0x10) {
            g->reverbOnLo |= 1 << k;
        } else {
            g->reverbOnHi |= 1 << (k - 0x10);
        }
    } else {
        if (k < 0x10) {
            g->reverbOnLo &= ~(1 << k);
        } else {
            g->reverbOnHi &= ~(1 << (k - 0x10));
        }
    }

    if (D_800B4EB0_sndTone->flags & 2) {
        Snd_SetNoiseBit_8009E570(seq, id);
        D_800E1934_spuRegs->ctrl = (D_800E1934_spuRegs->ctrl & 0xC0FF) | (D_800B4EB0_sndTone->root << 8);
    } else {
        if (id < 0x10) {
            g->noiseOnLo &= ~(1 << id);
        } else {
            g->noiseOnHi &= ~(1 << (id - 0x10));
        }
    }

    D_800B4EB0_sndTone -= n;
    c->pos += 4;
}
