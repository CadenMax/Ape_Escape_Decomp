#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndBank D_8016ED00_sndBanks[];
extern SndBankHdr *D_8016F3F0_sndBankHeader;
extern SndVoice D_8016E370_sndVoices[];
extern SpuRegs *D_8016F3F4_spuRegs;
extern SndChannel *D_80170F4C_sndChannel;
extern void Snd_SetKeyOffBit_8012418C(s32, s32);
extern void Snd_SpinDelay_80123490(s32);

void Snd_StopOrPauseSeq_80128820(s16 seq, s16 mode) {
    SndSeq *p;
    u8 flag;
    u8 i;
    SndVoice *v;

    flag = 0;
    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    D_8016F3F0_sndBankHeader = D_8016ED00_sndBanks[p->bank].hdr;
    if (p->loaded != 1 || D_8016F3F0_sndBankHeader->progOff == -1 || D_8016ED00_sndBanks[p->bank].used != 1) {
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
        if (v->seq == seq && v->isSE == 0) {
            v->released = 1;
            v->active = 0;
            v->bend = 0x40;
            v->vibOn = 0;
            v->vibDepth = 0;
            Snd_SetKeyOffBit_8012418C((u8)seq, i);

            if (flag) {
                { SpuVoiceRegs *a = &D_8016F3F4_spuRegs->voice[i]; a->adsr1 = 0; a->adsr2 = 0; }
            }
        }
    }

    D_80170F4C_sndChannel = (SndChannel *)p->data + 1;

    for (i = 0; i < 16; i++) {
        D_80170F4C_sndChannel->modulation = 0;
        D_80170F4C_sndChannel++;
    }

    D_8016F3F4_spuRegs->keyOffLo = p->keyOffLo;
    Snd_SpinDelay_80123490(2);
    D_8016F3F4_spuRegs->keyOffHi = p->keyOffHi;
    p->keyOffHi = 0;
    p->keyOffLo = 0;
}
