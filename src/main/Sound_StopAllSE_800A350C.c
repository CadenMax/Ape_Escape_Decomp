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

extern s32 Snd_WaitTickIdle_800A1478(void);
extern void Snd_SpinDelay_8009D87C(s32);
extern SndVoice D_800E08B0_sndVoices[];
extern StructF3F4 *D_800E1934_spuRegs;
extern SndSeq D_800F5B80_sndSeqs[];

// Stops every active voice (24 = SPU voice count). The Sound Test binds it to
// Select, labelled "Select  All Se Stop". A nonzero `clear` also clears state.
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
                D_800E1934_spuRegs->unk0[i].unk8 = 0;
                D_800E1934_spuRegs->unk0[i].unkA = 0;
                D_800E08B0_sndVoices[i].active = 0;
            }
            if (i < 0x10) {
                D_800E1934_spuRegs->unk18C = 1 << i;
            } else {
                D_800E1934_spuRegs->unk18E = 1 << (i - 0x10);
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
