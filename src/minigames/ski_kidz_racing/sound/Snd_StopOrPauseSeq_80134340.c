#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndBank D_8017E4C0_sndBanks[];
extern SndBankHdr *D_8017EBB0_sndBankHeader;
extern SndVoice D_8017DB30_sndVoices[];
extern SpuRegs *D_8017EBB4_spuRegs;
extern SndChannel *D_8018070C_sndChannel;
extern void Snd_SetKeyOffBit_8012FCAC(s32, s32);
extern void Snd_SpinDelay_8012EFB0(s32);

void Snd_StopOrPauseSeq_80134340(s16 seq, s16 mode) {
    SndSeq *p;
    u8 flag;
    u8 i;
    SndVoice *v;

    flag = 0;
    p = D_8017EBB8_sndSeqs;
    p = &p[seq];
    D_8017EBB0_sndBankHeader = D_8017E4C0_sndBanks[p->bank].hdr;
    if (p->loaded != 1 || D_8017EBB0_sndBankHeader->progOff == -1 || D_8017E4C0_sndBanks[p->bank].used != 1) {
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
        v = &D_8017DB30_sndVoices[i];
        if (v->seq == seq && v->isSE == 0) {
            v->released = 1;
            v->active = 0;
            v->bend = 0x40;
            v->vibOn = 0;
            v->vibDepth = 0;
            Snd_SetKeyOffBit_8012FCAC((u8)seq, i);

            if (flag) {
                { SpuVoiceRegs *a = &D_8017EBB4_spuRegs->voice[i]; a->adsr1 = 0; a->adsr2 = 0; }
            }
        }
    }

    D_8018070C_sndChannel = ((SndChannel *)p->data) + 1;

    for (i = 0; i < 16; i++) {
        D_8018070C_sndChannel->modulation = 0;
        D_8018070C_sndChannel++;
    }

    D_8017EBB4_spuRegs->keyOffLo = p->keyOffLo;
    Snd_SpinDelay_8012EFB0(2);
    D_8017EBB4_spuRegs->keyOffHi = p->keyOffHi;
    p->keyOffHi = 0;
    p->keyOffLo = 0;
}
