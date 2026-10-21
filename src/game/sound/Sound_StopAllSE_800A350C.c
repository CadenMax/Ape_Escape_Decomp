#include "ctx.h"
#include "sound.h"

extern s32 Snd_WaitTickIdle_800A1478(void);
extern void Snd_SpinDelay_8009D87C(s32);
extern SndVoice D_800E08B0_sndVoices[];
extern SpuRegs *D_800E1934_spuRegs;
extern SndSeq D_800F5B80_sndSeqs[];

// Keys off every SE voice (of the 24 SPU voices) and clears the SE state of every sequence slot holding an
// SE. The Sound Test binds it to Select, labelled "Select  All Se Stop". A nonzero `clear` also zeroes those
// voices' ADSR and marks them inactive.
void Sound_StopAllSE_800A350C(s16 clear) {
    SndSeq *p = D_800F5B80_sndSeqs;
    u8 i;

    if (Snd_WaitTickIdle_800A1478() != 0) {
        return;
    }

    for (i = 0; i < 0x18; i++, p++) {
        if (D_800E08B0_sndVoices[i].isSE != 0) {
            D_800E08B0_sndVoices[i].released = 1;

            if (clear != 0) {
                D_800E1934_spuRegs->voice[i].adsr1 = 0;
                D_800E1934_spuRegs->voice[i].adsr2 = 0;
                D_800E08B0_sndVoices[i].active = 0;
            }

            if (i < 0x10) {
                D_800E1934_spuRegs->keyOffLo = 1 << i;
            } else {
                D_800E1934_spuRegs->keyOffHi = 1 << (i - 0x10);
            }

            Snd_SpinDelay_8009D87C(2);
        }

        if (p->seActive != 0) {
            p->wait = 0;
            p->seActive = 0;
            p->sePlaying = 0;
            p->volScaleOn = 0;
            p->pitchScaleOn = 0;
            p->volScaleR = 0;
            p->volScaleL = 0;
            p->seScaled = 0;
            p->seDone = 0;
        }
    }
}
