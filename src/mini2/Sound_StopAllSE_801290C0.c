#include "ctx.h"
#include "sound.h"

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    u8 pad_C[4];
} SubF3F4; /* 0x10 */

typedef struct {
    SubF3F4 unk0[0x18];
    u8 pad_180[0xC];
    s16 unk18C;
    s16 unk18E;
} StructF3F4;

extern s32 Snd_WaitTickIdle_80127024(void);
extern void Snd_SpinDelay_80123490(s32);
extern SndVoice D_8016E370_sndVoices[];
extern StructF3F4 *D_8016F3F4_spuRegs;
extern SndSeq D_8016F3F8_sndSeqs[];

void Sound_StopAllSE_801290C0(s16 immediate) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    u8 i;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return;
    }
    for (i = 0; i < 0x18; i++, p++) {
        if (D_8016E370_sndVoices[i].isSE != 0) {
            D_8016E370_sndVoices[i].released = 1;
            if (immediate != 0) {
                D_8016F3F4_spuRegs->unk0[i].unk8 = 0;
                D_8016F3F4_spuRegs->unk0[i].unkA = 0;
            }
            if (i < 0x10) {
                D_8016F3F4_spuRegs->unk18C = 1 << i;
            } else {
                D_8016F3F4_spuRegs->unk18E = 1 << (i - 0x10);
            }
            Snd_SpinDelay_80123490(2);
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
