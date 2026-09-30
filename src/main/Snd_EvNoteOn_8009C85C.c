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

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern SndCtl D_800F7680_sndCtl;
extern Out *D_800E1934_spuRegs;
extern u8 *D_800B4EA8_sndProgram;
extern Rec *D_800B4EB0_sndTone;
extern SndChannel *D_800B4EA0_sndChannel;
extern u8 *D_800E1920_sndVelocityTable;
extern u8 D_800B4250_panTable[][2];
extern Tbl D_800E1240_sndBanks[];

extern void Snd_EvNoteOff_8009E3BC(u8);
extern s32 Snd_ToneKeyInRange_8009E614(u8, u8, u8);
extern u8 Snd_AllocVoice_8009DB94(void);
extern u8 Snd_CalcPan_8009E864(u8, u8);
extern u16 Snd_CalcNoteVolume_8009E794(u8, u32, u8);
extern s16 Snd_CalcPitch_8009E674(s32, s32, s32, s32, s32);
extern s16 Snd_MonoMix_800A1254(s16, s16);
extern void Snd_SetKeyOnBit_8009E514(u8, u8);

static inline void setvol(s16 val, s16 ch) {
    Out *o = &D_800E1934_spuRegs[ch];
    o->unk4 = val;
}

void Snd_EvNoteOn_8009C85C(u8 seq) {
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

    c = D_800F5B80_sndSeqs;
    c += seq;
    g = &D_800F7680_sndCtl;
    if (c->data2 == 0) {
        Snd_EvNoteOff_8009E3BC(seq);
        return;
    }
    if (D_800B4EA0_sndChannel->volume != 0) {
        m = D_800B4EA8_sndProgram[0];
        if (m == 0xFF) {
            c->toneLo = c->toneHi = c->data1 - D_800B4EA8_sndProgram[6];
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
            if ((u8)Snd_ToneKeyInRange_8009E614(D_800B4EA8_sndProgram[0], i, c->data1) == 0) {
                continue;
            }
            id = Snd_AllocVoice_8009DB94();
            if (id == 0xFF) {
                break;
            }
            D_800B4EB0_sndTone += i;
            if (D_800B4EB0_sndTone->unkF & 1) {
                D_800E08B0_sndVoices[id].released = 0;
                D_800E08B0_sndVoices[id].sustain = 1;
            } else {
                D_800E08B0_sndVoices[id].released = 1;
                D_800E08B0_sndVoices[id].sustain = 0;
            }
            v = &D_800E08B0_sndVoices[id];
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
            v->volChan = D_800B4EA0_sndChannel->outVol;
            v->volProg = D_800B4EA8_sndProgram[1];
            v->volVel = D_800E1920_sndVelocityTable[c->data2 + 2];
            v->volTone = D_800B4EB0_sndTone->unkB;
            v->panL = D_800B4250_panTable[Snd_CalcPan_8009E864(0, 0) >> 2][0];
            v->panR = D_800B4250_panTable[Snd_CalcPan_8009E864(0, 0) >> 2][1];
            q = D_800B4EA0_sndChannel;
            p = D_800B4EB0_sndTone;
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
            if ((D_800B4EB0_sndTone->unkF & 0x20) && D_800B4EA0_sndChannel->modulation) {
                if (D_800B4EB0_sndTone->unkF & 0x40) {
                    v->vibWave = D_800B4EA8_sndProgram[5];
                } else {
                    v->vibWave = D_800B4EB0_sndTone->unkE;
                }
                D_800E08B0_sndVoices[id].vibOn = 1;
                D_800E08B0_sndVoices[id].vibDepth = D_800B4EA0_sndChannel->modulation;
            } else {
                D_800E08B0_sndVoices[id].vibOn = 0;
                D_800E08B0_sndVoices[id].vibDepth = 0;
            }
            if (D_800B4EB0_sndTone->unkF & 0x10) {
                t = D_800B4EA8_sndProgram[4];
            } else {
                t = D_800B4EB0_sndTone->unkD;
            }
            setvol(Snd_CalcPitch_8009E674(D_800B4EB0_sndTone->unk2, c->data1, (s8)D_800B4EB0_sndTone->unk3, D_800B4EA0_sndChannel->bend, t), id);
            l = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(0, 0), 0);
            r = Snd_CalcNoteVolume_8009E794(seq, Snd_CalcPan_8009E864(0, 0), 1);
            if (g->mono) {
                l = r = Snd_MonoMix_800A1254(l, r);
            }
            k = id;
            o = &D_800E1934_spuRegs[k];
            o->unk0 = l;
            o->unk2 = r;
            o->unk6 = D_800B4EB0_sndTone->unk4 + D_800E1240_sndBanks[c->bank].unk8;
            o->unk8 = D_800B4EB0_sndTone->unk6;
            o->unkA = D_800B4EB0_sndTone->unk8;
            Snd_SetKeyOnBit_8009E514(seq, id);
            if (D_800B4EB0_sndTone->unkF & 0x80) {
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
            D_800B4EB0_sndTone -= i;
            if (g->singleTone) {
                g->singleTone = 0;
                break;
            }
        }
    }
    c->pos += 3;
}
