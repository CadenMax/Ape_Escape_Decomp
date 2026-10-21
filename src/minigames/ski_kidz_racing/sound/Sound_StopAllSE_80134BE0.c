#include "ctx.h"
#include "sound.h"

extern s32 Snd_WaitTickIdle_80132B44(s32 arg0);
extern void Snd_SpinDelay_8012EFB0(s32 arg0);
extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern SpuRegs *D_8017EBB4_spuRegs;

void Sound_StopAllSE_80134BE0(s32 clear) {
    u8 i;
    SndSeq *p;
    SndVoice *q;

    p = D_8017EBB8_sndSeqs;

    if (Snd_WaitTickIdle_80132B44(clear) != 0) {
        return;
    }

    for (i = 0; i < 0x18; i++, p++) {
        q = &D_8017DB30_sndVoices[i];
        if (q->isSE != 0) {
            q->released = 1;

            if ((s16)clear != 0) {
                D_8017EBB4_spuRegs->voice[i].adsr1 = 0;
                D_8017EBB4_spuRegs->voice[i].adsr2 = 0;
            }

            if (i < 0x10) {
                D_8017EBB4_spuRegs->keyOffLo = 1 << i;
            } else {
                D_8017EBB4_spuRegs->keyOffHi = 1 << (i - 0x10);
            }

            Snd_SpinDelay_8012EFB0(2);
        }

        if (p->seActive != 0) {
            p->wait = 0;
            p->seActive = 0;
            p->sePlaying = 0;
            p->volScaleR = 0;
            p->volScaleL = 0;
            p->seScaled = 0;
            p->seDone = 0;
        }
    }
}
