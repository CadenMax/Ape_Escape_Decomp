#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 padA[6];
} Trk;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Hd;

typedef struct {
    s32 unk0;
    Hd *unk4;
    s32 unk8;
} SeqTab;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 padC[4];
} Vattr;

typedef struct {
    u8 pad0[0x18C];
    u16 unk18C;
    u16 unk18E;
} Spu;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SeqTab D_8016ED00_sndBanks[];
extern Hd *D_8016F3F0_sndBankHeader;
extern SndVoice D_8016E370_sndVoices[];
extern Vattr *D_8016F3F4_spuRegs;
extern Trk *D_80170F4C_sndChannel;
extern void Snd_SetKeyOffBit_8012418C(s32, s32);
extern void Snd_SpinDelay_80123490(s32);

void Snd_StopSeq_80128820(s16 arg0, s16 mode) {
    SndSeq *p;
    u8 flag;
    u8 i;
    SndVoice *v;

    flag = 0;
    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    D_8016F3F0_sndBankHeader = D_8016ED00_sndBanks[p->bank].unk4;
    if (p->loaded != 1 || D_8016F3F0_sndBankHeader->unk10 == -1 || D_8016ED00_sndBanks[p->bank].unk0 != 1) {
        return;
    }
    switch (mode) {
    case 1:
        flag = 1;
        p->pos = 0x110;
        p->playing = 0;
        p->stopped = 1;
        p->paused = 0;
        p->loopCount = 0;
        break;
    case 0:
        p->pos = 0x110;
        p->playing = 0;
        p->stopped = 1;
        p->paused = 0;
        p->loopCount = 0;
        break;
    case 2:
        if (p->playing) {
            p->playing = 0;
            p->paused = 1;
        } else {
            if (p->stopped == 1) {
                break;
            }
            p->playing = 1;
            p->paused = 0;
            return;
        }
        break;
    case 3:
        if (!p->playing) {
            if (p->stopped != 1) {
                p->playing = 1;
                p->paused = 0;
            }
        } else {
            p->playing = 0;
            p->paused = 1;
        }
        return;
    default:
        return;
    }
    for (i = 0; i < 24; i++) {
        v = &D_8016E370_sndVoices[i];
        if (v->seq == arg0 && v->isSE == 0) {
            v->released = 1;
            v->active = 0;
            v->bend = 0x40;
            v->vibOn = 0;
            v->vibDepth = 0;
            Snd_SetKeyOffBit_8012418C((u8)arg0, i);
            if (flag) {
                { Vattr *a = &D_8016F3F4_spuRegs[i]; a->unk8 = 0; a->unkA = 0; }
            }
        }
    }
    D_80170F4C_sndChannel = (Trk *)p->data + 1;
    for (i = 0; i < 16; i++) {
        D_80170F4C_sndChannel->unk9 = 0;
        D_80170F4C_sndChannel++;
    }
    ((Spu *)D_8016F3F4_spuRegs)->unk18C = p->keyOffLo;
    Snd_SpinDelay_80123490(2);
    ((Spu *)D_8016F3F4_spuRegs)->unk18E = p->keyOffHi;
    p->keyOffHi = 0;
    p->keyOffLo = 0;
}
