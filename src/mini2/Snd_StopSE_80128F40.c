#include "ctx.h"
#include "sound.h"

typedef struct StructF3F4Elem {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} StructF3F4Elem;

typedef struct StructF3F4 {
    /* 0x000 */ StructF3F4Elem unk0[0x18];
    /* 0x180 */ s16 unk180[6];
    /* 0x18C */ s16 unk18C;
    /* 0x18E */ s16 unk18E;
} StructF3F4;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern StructF3F4 *D_8016F3F4_spuRegs;

extern s32 Snd_WaitTickIdle_80127024(void);
extern void Snd_SpinDelay_80123490(s32);

void Snd_StopSE_80128F40(s16 arg0) {
    SndSeq *p = D_8016F3F8_sndSeqs;
    SndVoice *e;
    u8 i;

    if (Snd_WaitTickIdle_80127024() != 0) {
        return;
    }
    if ((arg0 & 0x7FFF) >= 0x18) {
        return;
    }
    if (arg0 >= 0x18) {
        return;
    }
    p += arg0 & 0x7FFF;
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
        e = &D_8016E370_sndVoices[i];
        if (e->isSE != 0 && (e->seq == arg0 || e->seq == (arg0 & 0x7FFF))) {
            if (arg0 & 0x8000) {
                D_8016F3F4_spuRegs->unk0[i].unk8 = 0;
                D_8016F3F4_spuRegs->unk0[i].unkA = 0;
                e->active = 0;
            }
            e->released = 1;
            if (i < 0x10) {
                D_8016F3F4_spuRegs->unk18C = 1 << i;
            } else {
                D_8016F3F4_spuRegs->unk18E = 1 << (i - 0x10);
            }
            Snd_SpinDelay_80123490(2);
        }
    }
}
