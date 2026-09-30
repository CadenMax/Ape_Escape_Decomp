#include "ctx.h"
#include "sound.h"

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
} Hdr;

typedef struct E1240 {
    s32 unk0;
    Hdr *unk4;
    s32 unk8;
} E1240;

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
    u8 pad180[0xC];
    u16 unk18C;
    u16 unk18E;
} SpuRegs;

typedef struct Prog {
    u8 pad0[9];
    u8 unk9;
    u8 padA[6];
} Prog;

extern SndSeq D_800F5B80_sndSeqs[];
extern E1240 D_800E1240_sndBanks[];
extern Hdr *D_800E1930_sndBankHeader;
extern SndVoice D_800E08B0_sndVoices[];
extern SpuRegs *D_800E1934_spuRegs;
extern Prog *D_800B4EA0_sndChannel;
extern void Snd_SetKeyOffBit_8009E5B8(u8, u8);
extern void Snd_SpinDelay_8009D87C(s32);

void Snd_StopSeq_800A2C4C(s16 ch, s16 mode) {
    SndSeq *p;
    SndVoice *e;
    u16 flag;
    u16 i;
    s32 t;

    flag = 0;
    p = D_800F5B80_sndSeqs;
    p = &p[ch];
    D_800E1930_sndBankHeader = D_800E1240_sndBanks[p->bank].unk4;
    if (p->loaded != 1) {
        return;
    }
    if (D_800E1930_sndBankHeader->unk10 == -1) {
        return;
    }
    if ((t = D_800E1240_sndBanks[p->bank].unk0) != 1) {
        return;
    }
    switch (mode) {
    case 1:
        flag = 1;
    case 0:
        do {
            p->pos = 0x110;
            p->playing = 0;
            p->stopped = t;
            p->paused = 0;
        } while (0);
        p->loopCount = 0;
        break;
    case 2:
        if (p->playing != 0) {
            p->playing = 0;
            p->paused = 1;
            break;
        }
        if (p->stopped == 1) {
            break;
        }
        p->playing = 1;
        p->paused = 0;
        return;
    case 3:
        if (p->playing == 0) {
            if (p->stopped == 1) {
                return;
            }
            p->playing = 1;
            p->paused = 0;
            return;
        }
        p->playing = 0;
        p->paused = 1;
        return;
    default:
        return;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0_sndVoices[i];
        if (e->seq == ch && e->isSE == 0) {
            e->active = 0;
            e->released = 1;
            e->bend = 0x40;
            e->vibOn = 0;
            e->vibDepth = 0;
            Snd_SetKeyOffBit_8009E5B8(ch, i);
            if (flag) {
                D_800E1934_spuRegs->voice[i].unk8 = 0;
                D_800E1934_spuRegs->voice[i].unkA = 0;
            }
        }
    }
    D_800B4EA0_sndChannel = (Prog *)(p->data + 0x10);
    for (i = 0; i < 0x10; i++) {
        D_800B4EA0_sndChannel->unk9 = 0;
        D_800B4EA0_sndChannel++;
    }
    D_800E1934_spuRegs->unk18C = p->keyOffLo;
    Snd_SpinDelay_8009D87C(2);
    D_800E1934_spuRegs->unk18E = p->keyOffHi;
    p->keyOffHi = 0;
    p->keyOffLo = 0;
}
