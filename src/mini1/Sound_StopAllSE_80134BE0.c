#include "ctx.h"
#include "sound.h"

typedef struct {
    s16 pad0[4];
    s16 unk8;
    s16 unkA;
    s16 padC[2];
} UnkStruct8017EBB4Entry;

typedef struct {
    UnkStruct8017EBB4Entry unk0[0x18];
    s16 pad180[6];
    s16 unk18C;
    s16 unk18E;
} UnkStruct8017EBB4;

extern s32 Snd_WaitTickIdle_80132B44(s32 arg0);
extern void Snd_SpinDelay_8012EFB0(s32 arg0);
extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern UnkStruct8017EBB4 *D_8017EBB4_spuRegs;

void Sound_StopAllSE_80134BE0(s32 arg0) {
    u8 i;
    SndSeq *p;
    SndVoice *q;

    p = D_8017EBB8_sndSeqs;
    if (Snd_WaitTickIdle_80132B44(arg0) != 0) {
        return;
    }

    for (i = 0; i < 0x18; i++, p++) {
        q = &D_8017DB30_sndVoices[i];
        if (q->isSE != 0) {
            q->released = 1;
            if ((s16)arg0 != 0) {
                D_8017EBB4_spuRegs->unk0[i].unk8 = 0;
                D_8017EBB4_spuRegs->unk0[i].unkA = 0;
            }
            if (i < 0x10) {
                D_8017EBB4_spuRegs->unk18C = 1 << i;
            } else {
                D_8017EBB4_spuRegs->unk18E = 1 << (i - 0x10);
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
