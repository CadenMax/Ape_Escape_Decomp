#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndBank D_800E1240_sndBanks[];
extern SndBankHdr *D_800E1930_sndBankHeader;
extern SndVoice D_800E08B0_sndVoices[];
extern SpuRegs *D_800E1934_spuRegs;
extern SndChannel *D_800B4EA0_sndChannel;
extern void Snd_SetKeyOffBit_8009E5B8(u8, u8);
extern void Snd_SpinDelay_8009D87C(s32);

void Snd_StopOrPauseSeq_800A2C4C(s16 seq, s16 mode) {
    SndSeq *p;
    SndVoice *e;
    u16 flag;
    u16 i;
    s32 t;

    flag = 0;
    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    D_800E1930_sndBankHeader = D_800E1240_sndBanks[p->bank].hdr;

    if (p->loaded != 1) {
        return;
    }

    if (D_800E1930_sndBankHeader->progOff == -1) {
        return;
    }

    if ((t = D_800E1240_sndBanks[p->bank].used) != 1) {
        return;
    }

    switch (mode) {
    case 1:
        flag = 1;
    case 0:
        // do/while(0): loop-depth weight gives p s1 ahead of i; needed for the byte match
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
        if (e->seq == seq && e->isSE == 0) {
            e->active = 0;
            e->released = 1;
            e->bend = 0x40;
            e->vibOn = 0;
            e->vibDepth = 0;
            Snd_SetKeyOffBit_8009E5B8(seq, i);

            if (flag) {
                D_800E1934_spuRegs->voice[i].adsr1 = 0;
                D_800E1934_spuRegs->voice[i].adsr2 = 0;
            }
        }
    }

    D_800B4EA0_sndChannel = (SndChannel *)(p->data + 0x10);

    for (i = 0; i < 0x10; i++) {
        D_800B4EA0_sndChannel->modulation = 0;
        D_800B4EA0_sndChannel++;
    }

    D_800E1934_spuRegs->keyOffLo = p->keyOffLo;
    Snd_SpinDelay_8009D87C(2);
    D_800E1934_spuRegs->keyOffHi = p->keyOffHi;
    p->keyOffHi = 0;
    p->keyOffLo = 0;
}
