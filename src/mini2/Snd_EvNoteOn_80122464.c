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

extern void Snd_EvNoteOff_80123F90(u8);
extern s32 Snd_ToneKeyInRange_801241E8(u8, u8, u8);
extern u8 Snd_AllocVoice_80123780(void);
extern u8 Snd_CalcPan_80124438(u8, u8);
extern u16 Snd_CalcNoteVolume_80124368(u8, u32, u8);
extern s16 Snd_CalcPitch_80124248(s32, s32, s32, s32, s32);
extern s16 Snd_MonoMix_80126E00(s16, s16);
extern void Snd_SetKeyOnBit_801240E8(u8, u8);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_8016F3F4_spuRegs[ch];
    o->unk4 = val;
}

void Snd_EvNoteOn_80122464(u8 seq) {
    SndSeq *c;
    SndCtl *g;
    SndVoice *v;
    Out *o;
    s16 i;
    s16 id;
    s16 l;
    s16 r;
    s32 t;
    s32 k;
    u8 m;
    Rec *p;
    SndChannel *q;

    c = D_8016F3F8_sndSeqs;
    c += seq;
    g = &D_80170F00_sndCtl;
    if (c->data2 == 0) {
        Snd_EvNoteOff_80123F90(seq);
        return;
    }
    if (D_80170F4C_sndChannel->volume != 0) {
        m = D_80170F40_sndProgram[0];
        if (m == 0xFF) {
            c->toneLo = c->toneHi = c->data1 - D_80170F40_sndProgram[6];
        } else {
            if (m & 0x80) {
                c->toneHi = m + 0x80;
                g->singleTone = 0;
            } else {
                c->toneHi = m;
                g->singleTone = 1;
            }
            c->toneLo = 0;
        }
        for (i = c->toneLo; i < c->toneHi + 1; i++) {
            if ((u8)Snd_ToneKeyInRange_801241E8(D_80170F40_sndProgram[0], i, c->data1) == 0) {
                continue;
            }
            id = Snd_AllocVoice_80123780();
            if (id == 0xFF) {
                break;
            }
            D_80170F44_sndTone += i;
            if (D_80170F44_sndTone->unkF & 1) {
                D_8016E370_sndVoices[id].released = 0;
                D_8016E370_sndVoices[id].sustain = 1;
            } else {
                D_8016E370_sndVoices[id].released = 1;
                D_8016E370_sndVoices[id].sustain = 0;
            }
            v = &D_8016E370_sndVoices[id];
            v->active = 1;
            v->note = c->data1;
            v->midiCh = c->status & 0xF;
            v->seq = seq;
            v->age = g->voices;
            v->tone = i;
            v->vibPhase = 0;
            v->isSE = 0;
            v->unk1C = 0;
            v->sePriority = 0;
            v->seGroup = 0;
            v->bank = c->bank;
            v->volChan = D_80170F4C_sndChannel->outVol;
            v->volProg = D_80170F40_sndProgram[1];
            v->volVel = D_8016F3E0_sndVelocityTable[c->data2 + 2];
            v->volTone = D_80170F44_sndTone->unkB;
            v->panL = D_801358CC_panTable[Snd_CalcPan_80124438(0, 0) >> 2][0];
            v->panR = D_801358CC_panTable[Snd_CalcPan_80124438(0, 0) >> 2][1];
            q = D_80170F4C_sndChannel;
            p = D_80170F44_sndTone;
            v->unk34 = q->volume;
            v->fine = p->unk3;
            v->bend = q->bend;
            v->bendRange = p->unkD;
            v->vibRate = q->vibRate;
            v->tag = c->data3;
            v->root = p->unk2;
            v->useScale = 0;
            v->portaOn = 0;
            v->volMode = p->unkA;
            v->pan = q->pan;
            v->pitchNote = 0x78;
            if (q->damper == 0x7F) {
                v->damperHeld = 1;
            }
            if ((D_80170F44_sndTone->unkF & 0x20) && D_80170F4C_sndChannel->modulation) {
                if (D_80170F44_sndTone->unkF & 0x40) {
                    v->vibWave = D_80170F40_sndProgram[5];
                } else {
                    v->vibWave = D_80170F44_sndTone->unkE;
                }
                D_8016E370_sndVoices[id].vibOn = 1;
                D_8016E370_sndVoices[id].vibDepth = D_80170F4C_sndChannel->modulation;
            } else {
                D_8016E370_sndVoices[id].vibOn = 0;
                D_8016E370_sndVoices[id].vibDepth = 0;
            }
            if (D_80170F44_sndTone->unkF & 0x10) {
                t = D_80170F40_sndProgram[4];
            } else {
                t = D_80170F44_sndTone->unkD;
            }
            setvol(Snd_CalcPitch_80124248(D_80170F44_sndTone->unk2, c->data1, (s8)D_80170F44_sndTone->unk3, D_80170F4C_sndChannel->bend, t), id);
            l = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(0, 0), 0);
            r = Snd_CalcNoteVolume_80124368(seq, Snd_CalcPan_80124438(0, 0), 1);
            if (g->mono) {
                l = r = Snd_MonoMix_80126E00(l, r);
            }
            k = id;
            o = &D_8016F3F4_spuRegs[k];
            o->unk0 = l;
            o->unk2 = r;
            o->unk6 = D_80170F44_sndTone->unk4 + D_8016ED00_sndBanks[c->bank].unk8;
            o->unk8 = D_80170F44_sndTone->unk6;
            o->unkA = D_80170F44_sndTone->unk8;
            Snd_SetKeyOnBit_801240E8(seq, id);
            if (D_80170F44_sndTone->unkF & 0x80) {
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
            if (id < 0x10) {
                g->noiseOnLo &= ~(1 << id);
            } else {
                g->noiseOnHi &= ~(1 << (id - 0x10));
            }
            g->voices += g->voices < 0x18;
            D_80170F44_sndTone -= i;
            if (g->singleTone) {
                g->singleTone = 0;
                break;
            }
        }
    }
    c->pos += 3;
}
