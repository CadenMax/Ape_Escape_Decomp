#include "ctx.h"
#include "sound.h"

typedef struct Out {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[4];
} Out;

typedef struct Rec {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Rec;

typedef struct Tbl {
    u8 pad0[8];
    u16 unk8;
    u8 padA[2];
} Tbl;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern Out *D_8016F3F4_spuRegs;
extern u8 *D_80170F40_sndProgram;
extern Rec *D_80170F44_sndTone;
extern SndChannel *D_80170F4C_sndChannel;
extern u8 *D_8016F3E0_sndVelocityTable;
extern u8 D_801358CC_panTable[][2];
extern Tbl D_8016ED00_sndBanks[];

extern u8 Snd_SENoteOff_80123DD8(u8);
extern s32 Snd_AllocSEVoice_80123964(u8, u8);
extern u8 Snd_CalcPan_80124438(u8, u8);
extern u16 Snd_CalcNoteVolume_80124368(u8, u32, u8);
extern s16 Snd_CalcPitch_80124248(s32, s32, s32, s32, s32);
extern s16 Snd_ApplyVolScale_80126E88(u16, s32);
extern s16 Snd_MonoMix_80126E00(s16, s16);
extern void Snd_SetKeyOnBit_801240E8(u8, u8);
extern void Snd_SetNoiseBit_80124144(s32, u32);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_8016F3F4_spuRegs[ch];
    o->unk4 = val;
}

void Snd_EvSENoteOn_80121CE4(u8 seq) {
    SndSeq *c;
    SndCtl *g;
    SndVoice *v;
    Out *o;
    s32 d;
    s16 n;
    s16 id;
    s16 l;
    s16 r;
    u16 a;
    u16 b;
    s32 t;
    s32 k;
    Rec *p;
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
    id = (u8)Snd_AllocSEVoice_80123964(D_80170F44_sndTone->unk0, D_80170F44_sndTone->unk1);
    if (id == 0xFF) {
        c->pos += 4;
        g->eventOk = 0;
        return;
    }
    if (D_80170F44_sndTone->unkF & 1) {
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
    v->unk1C = 4;
    v->sePriority = D_80170F44_sndTone->unk1;
    v->seGroup = D_80170F44_sndTone->unk0;
    v->bank = c->bank;
    v->seProg = c->seProg;
    v->seKey = c->seKey;
    v->volChan = D_80170F4C_sndChannel->outVol;
    v->volProg = D_80170F40_sndProgram[1];
    v->volVel = D_8016F3E0_sndVelocityTable[c->data2 + 2];
    v->volTone = D_80170F44_sndTone->unkB;
    v->panL = D_801358CC_panTable[Snd_CalcPan_80124438(4, 0) >> 2][0];
    v->panR = D_801358CC_panTable[Snd_CalcPan_80124438(4, 0) >> 2][1];
    q = D_80170F4C_sndChannel;
    p = D_80170F44_sndTone;
    v->unk34 = q->volume;
    v->fine = p->unk3;
    v->bend = q->bend;
    v->bendRange = p->unkD;
    v->vibRate = q->vibRate;
    v->tag = c->data3;
    v->root = p->unk2;
    v->portaOn = 0;
    v->volMode = D_80170F44_sndTone->unkA;
    v->pan = D_80170F44_sndTone->unkC;
    v->pitchNote = 0x78;
    v->portaLeft = 0;
    g->voices += g->voices < 0x18;
    if (D_80170F44_sndTone->unkF & 0x20) {
        if (D_80170F44_sndTone->unkF & 0x40) {
            v->vibWave = D_80170F40_sndProgram[5];
        } else {
            v->vibWave = D_80170F44_sndTone->unkE;
        }
        D_8016E370_sndVoices[id].vibOn = 1;
        D_8016E370_sndVoices[id].vibDepth = 0x7F;
    } else {
        v->vibOn = 0;
    }
    a = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(4, 0), 0);
    b = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(4, 0), 1);
    if (D_80170F44_sndTone->unkF & 0x10) {
        t = D_80170F40_sndProgram[4];
    } else {
        t = D_80170F44_sndTone->unkD;
    }
    if (c->seScaled) {
        s16 ch = id;
        s32 m = (u16)Snd_CalcPitch_80124248(D_80170F44_sndTone->unk2, c->data1, (s8)D_80170F44_sndTone->unk3, D_80170F4C_sndChannel->bend, t) * c->pitchScale;
        Out *o2 = &D_8016F3F4_spuRegs[ch];

        o2->unk4 = m >> 12;
        l = Snd_ApplyVolScale_80126E88(a, c->volScaleL);
        r = Snd_ApplyVolScale_80126E88(b, c->volScaleR);
        D_8016E370_sndVoices[id].useScale = 1;
    } else {
        setvol(Snd_CalcPitch_80124248(D_80170F44_sndTone->unk2, c->data1, (s8)D_80170F44_sndTone->unk3, D_80170F4C_sndChannel->bend, t), id);
        l = Snd_ApplyVolScale_80126E88(a, 0x1000);
        r = Snd_ApplyVolScale_80126E88(b, 0x1000);
        D_8016E370_sndVoices[id].useScale = 0;
    }
    if (g->mono) {
        l = r = Snd_MonoMix_80126E00(l, r);
    }
    o = &D_8016F3F4_spuRegs[id];
    k = id;
    o->unk0 = l;
    o->unk2 = r;
    o->unk6 = D_80170F44_sndTone->unk4 + D_8016ED00_sndBanks[c->bank].unk8;
    o->unk8 = D_80170F44_sndTone->unk6;
    o->unkA = D_80170F44_sndTone->unk8;
    Snd_SetKeyOnBit_801240E8(seq, id);
    if (c->seReverb) {
        if (k < 0x10) {
            g->reverbOnLo |= 1 << k;
        } else {
            g->reverbOnHi |= 1 << (k - 0x10);
        }
    } else if (D_80170F44_sndTone->unkF & 0x80) {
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
    if (D_80170F44_sndTone->unkF & 2) {
        Snd_SetNoiseBit_80124144(seq, id);
        ((u16 *)D_8016F3F4_spuRegs)[0x1AA / 2] = (((u16 *)D_8016F3F4_spuRegs)[0x1AA / 2] & 0xC0FF) | (D_80170F44_sndTone->unk2 << 8);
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
