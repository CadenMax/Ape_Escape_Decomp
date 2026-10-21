#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern SpuRegs *D_800E1934_spuRegs;
extern s32 Snd_WaitTickIdle_800A1478(void);
extern void Snd_SpinDelay_8009D87C(s32);

void Snd_StopSE_800A337C(s16 seq) {
    SndSeq *p;
    SndVoice *e;
    u32 base;
    s32 idx;
    s32 id;
    s32 flag;
    u16 i;

    p = D_800F5B80_sndSeqs;

    if (Snd_WaitTickIdle_800A1478() == 0) {
        if (((s32) seq & 0x7FFF) < 0x18 && seq < 0x18) {
            p = &p[(s32) seq & 0x7FFF];
            if (p->seActive != 0) {
                p->wait = 0;
                p->sePlaying = 0;
                p->seActive = 0;
                p->seDone = 0;
                p->volScaleOn = 0;
                p->pitchScaleOn = 0;
                p->seLoop = 0;
                p->loopCount = 0;
                p->loopJump = 0;
            }

            i = 0;
            base = (u32) D_800E08B0_sndVoices;
            idx = (s32) seq & 0x7FFF;
            id = seq;
            flag = id & 0x8000;

            for (; i < 0x18; i++) {
                e = (SndVoice *) (i * sizeof(SndVoice) + base);
                if (e->isSE != 0 && (e->seq == id || e->seq == idx)) {
                    if (flag != 0) {
                        D_800E1934_spuRegs->voice[i].adsr1 = 0;
                        D_800E1934_spuRegs->voice[i].adsr2 = 0;
                        e->active = 0;
                    }

                    e->released = 1;

                    if (i < 0x10) {
                        D_800E1934_spuRegs->keyOffLo = 1 << i;
                    } else {
                        D_800E1934_spuRegs->keyOffHi = 1 << (i - 0x10);
                    }

                    Snd_SpinDelay_8009D87C(2);
                }
            }
        }
    }
}
