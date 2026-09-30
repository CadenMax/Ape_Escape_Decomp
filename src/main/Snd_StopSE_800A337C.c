#include "ctx.h"
#include "sound.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct1934Entry;

typedef struct {
    Struct1934Entry entries[0x18];
    u8 pad180[0xC];
    s16 unk18C;
    s16 unk18E;
} Struct1934;

extern SndSeq D_800F5B80_sndSeqs[];
extern SndVoice D_800E08B0_sndVoices[];
extern Struct1934 *D_800E1934_spuRegs;
extern s32 Snd_WaitTickIdle_800A1478(void);
extern void Snd_SpinDelay_8009D87C(s32);

void Snd_StopSE_800A337C(s16 arg0) {
    SndSeq *p;
    SndVoice *e;
    u32 base;
    s32 idx;
    s32 id;
    s32 flag;
    u16 i;

    p = D_800F5B80_sndSeqs;
    if (Snd_WaitTickIdle_800A1478() == 0) {
        if (((s32) arg0 & 0x7FFF) < 0x18 && arg0 < 0x18) {
            p = &p[(s32) arg0 & 0x7FFF];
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
            idx = (s32) arg0 & 0x7FFF;
            id = arg0;
            flag = id & 0x8000;
            for (; i < 0x18; i++) {
                e = (SndVoice *) (i * sizeof(SndVoice) + base);
                if (e->isSE != 0 && (e->seq == id || e->seq == idx)) {
                    if (flag != 0) {
                        D_800E1934_spuRegs->entries[i].unk8 = 0;
                        D_800E1934_spuRegs->entries[i].unkA = 0;
                        e->active = 0;
                    }
                    e->released = 1;
                    if (i < 0x10) {
                        D_800E1934_spuRegs->unk18C = 1 << i;
                    } else {
                        D_800E1934_spuRegs->unk18E = 1 << (i - 0x10);
                    }
                    Snd_SpinDelay_8009D87C(2);
                }
            }
        }
    }
}
