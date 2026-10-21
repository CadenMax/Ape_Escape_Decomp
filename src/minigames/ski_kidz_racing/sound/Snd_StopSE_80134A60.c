#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern SpuRegs *D_8017EBB4_spuRegs;

extern s32 Snd_WaitTickIdle_80132B44(void);
extern void Snd_SpinDelay_8012EFB0(s32);

void Snd_StopSE_80134A60(s16 seq) {
    SndSeq *p = D_8017EBB8_sndSeqs;
    SndVoice *e;
    u8 i;

    if (Snd_WaitTickIdle_80132B44() != 0) {
        return;
    }

    if ((seq & 0x7FFF) >= 0x18) {
        return;
    }

    if (seq >= 0x18) {
        return;
    }

    p += seq & 0x7FFF;
    if (p->seActive != 0) {
        p->wait = 0;
        p->sePlaying = 0;
        p->seActive = 0;
        p->seDone = 0;
        p->seLoop = 0;
        p->loopCount = 0;
        p->loopJump = 0;
    }

    for (i = 0; i < 0x18; i++) {
        e = &D_8017DB30_sndVoices[i];
        if (e->isSE != 0 && (e->seq == seq || e->seq == (seq & 0x7FFF))) {
            if (seq & 0x8000) {
                D_8017EBB4_spuRegs->voice[i].adsr1 = 0;
                D_8017EBB4_spuRegs->voice[i].adsr2 = 0;
                e->active = 0;
            }

            e->released = 1;

            if (i < 0x10) {
                D_8017EBB4_spuRegs->keyOffLo = 1 << i;
            } else {
                D_8017EBB4_spuRegs->keyOffHi = 1 << (i - 0x10);
            }

            Snd_SpinDelay_8012EFB0(2);
        }
    }
}
