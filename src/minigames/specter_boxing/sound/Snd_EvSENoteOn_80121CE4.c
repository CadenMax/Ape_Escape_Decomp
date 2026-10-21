#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern SpuRegs *D_8016F3F4_spuRegs;
extern u8 *D_80170F40_sndProgram;
extern SndTone *D_80170F44_sndTone;
extern SndChannel *D_80170F4C_sndChannel;
extern u8 *D_8016F3E0_sndVelocityTable;
extern u8 D_801358CC_panTable[][2];
extern SndBank D_8016ED00_sndBanks[];

extern u8 Snd_SENoteOff_80123DD8(u8);
extern s32 Snd_AllocSEVoice_80123964(u8, u8);
extern u8 Snd_CalcPan_80124438(u8, u8);
extern u16 Snd_CalcNoteVolume_80124368(u8, u32, u8);
extern s16 Snd_CalcPitch_80124248(s32, s32, s32, s32, s32);
extern s16 Snd_ApplyVolScale_80126E88(u16, s32);
extern s16 Snd_MaxVolume_80126E00(s16, s16);
extern void Snd_SetKeyOnBit_801240E8(u8, u8);
extern void Snd_SetNoiseBit_80124144(s32, u32);

static inline void setvol(s16 val, s16 ch) {
    SpuVoiceRegs *o = &D_8016F3F4_spuRegs->voice[ch];
    o->pitch = val;
}

void Snd_EvSENoteOn_80121CE4(u8 seq) {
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

    c = D_8016F3F8_sndSeqs;
    c += seq;
    g = &D_80170F00_sndCtl;

    if (c->data2 == 0) {
        Snd_SENoteOff_80123DD8(seq);
        return;
    }

    n = c->data1 - D_80170F40_sndProgram[6];
    d = n;
    if (d < 0) {
        return;
    }

    D_80170F44_sndTone += d;
    D_80170F4C_sndChannel->bend = 0x40;
    id = (u8)Snd_AllocSEVoice_80123964(D_80170F44_sndTone->keyLo, D_80170F44_sndTone->keyHi);
    if (id == 0xFF) {
        c->pos += 4;
        g->eventOk = 0;
        return;
    }

    if (D_80170F44_sndTone->flags & 1) {
        D_8016E370_sndVoices[id].released = 0;
        D_8016E370_sndVoices[id].sustain = 1;
    } else {
        D_8016E370_sndVoices[id].released = 1;
        D_8016E370_sndVoices[id].sustain = 0;
    }

    {
        SndVoice *vb = D_8016E370_sndVoices;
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
    v->sePriority = D_80170F44_sndTone->keyHi;
    v->seGroup = D_80170F44_sndTone->keyLo;
    v->bank = c->bank;
    v->seProg = c->seProg;
    v->seKey = c->seKey;
    v->volChan = D_80170F4C_sndChannel->outVol;
    v->volProg = D_80170F40_sndProgram[1];
    v->volVel = D_8016F3E0_sndVelocityTable[c->data2 + 2];
    v->volTone = D_80170F44_sndTone->volume;
    v->panL = D_801358CC_panTable[Snd_CalcPan_80124438(4, 0) >> 2][0];
    v->panR = D_801358CC_panTable[Snd_CalcPan_80124438(4, 0) >> 2][1];
    q = D_80170F4C_sndChannel;
    p = D_80170F44_sndTone;
    v->chanVolume = q->volume;
    v->fine = p->fine;
    v->bend = q->bend;
    v->bendRange = p->bendRange;
    v->vibRate = q->vibRate;
    v->tag = c->data3;
    v->root = p->root;
    v->portaOn = 0;
    v->volMode = D_80170F44_sndTone->volMode;
    v->pan = D_80170F44_sndTone->pan;
    v->pitchNote = 0x78;
    v->portaLeft = 0;
    g->voices += g->voices < 0x18;

    if (D_80170F44_sndTone->flags & 0x20) {
        if (D_80170F44_sndTone->flags & 0x40) {
            v->vibWave = D_80170F40_sndProgram[5];
        } else {
            v->vibWave = D_80170F44_sndTone->vibWave;
        }

        D_8016E370_sndVoices[id].vibOn = 1;
        D_8016E370_sndVoices[id].vibDepth = 0x7F;
    } else {
        v->vibOn = 0;
    }

    a = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(4, 0), 0);
    b = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(4, 0), 1);

    if (D_80170F44_sndTone->flags & 0x10) {
        t = D_80170F40_sndProgram[4];
    } else {
        t = D_80170F44_sndTone->bendRange;
    }

    if (c->seScaled) {
        s16 ch = id;
        s32 m = (u16)Snd_CalcPitch_80124248(D_80170F44_sndTone->root, c->data1, (s8)D_80170F44_sndTone->fine, D_80170F4C_sndChannel->bend, t) * c->pitchScale;
        SpuVoiceRegs *o2 = &D_8016F3F4_spuRegs->voice[ch];

        o2->pitch = m >> 12;
        l = Snd_ApplyVolScale_80126E88(a, c->volScaleL);
        r = Snd_ApplyVolScale_80126E88(b, c->volScaleR);
        D_8016E370_sndVoices[id].useScale = 1;
    } else {
        setvol(Snd_CalcPitch_80124248(D_80170F44_sndTone->root, c->data1, (s8)D_80170F44_sndTone->fine, D_80170F4C_sndChannel->bend, t), id);
        l = Snd_ApplyVolScale_80126E88(a, 0x1000);
        r = Snd_ApplyVolScale_80126E88(b, 0x1000);
        D_8016E370_sndVoices[id].useScale = 0;
    }

    if (g->mono) {
        l = r = Snd_MaxVolume_80126E00(l, r);
    }

    o = &D_8016F3F4_spuRegs->voice[id];
    k = id;
    o->volL = l;
    o->volR = r;
    o->addr = D_80170F44_sndTone->addr + D_8016ED00_sndBanks[c->bank].spuAddr;
    o->adsr1 = D_80170F44_sndTone->adsr1;
    o->adsr2 = D_80170F44_sndTone->adsr2;
    Snd_SetKeyOnBit_801240E8(seq, id);

    if (c->seReverb) {
        if (k < 0x10) {
            g->reverbOnLo |= 1 << k;
        } else {
            g->reverbOnHi |= 1 << (k - 0x10);
        }
    } else if (D_80170F44_sndTone->flags & 0x80) {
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

    if (D_80170F44_sndTone->flags & 2) {
        Snd_SetNoiseBit_80124144(seq, id);
        D_8016F3F4_spuRegs->ctrl = (D_8016F3F4_spuRegs->ctrl & 0xC0FF) | (D_80170F44_sndTone->root << 8);
    } else {
        if (id < 0x10) {
            g->noiseOnLo &= ~(1 << id);
        } else {
            g->noiseOnHi &= ~(1 << (id - 0x10));
        }
    }

    D_80170F44_sndTone -= n;
    c->pos += 4;
}
