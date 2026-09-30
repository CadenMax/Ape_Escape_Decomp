#include "ctx.h"
#include "sound.h"

typedef struct StructC {
    u8 pad0[0xB];
    u8 unkB;
} StructC;

extern SndSeq D_8017EBB8[];
extern SndVoice D_8017DB30[];
extern u8 *D_8017EB94;
extern StructC *D_8018070C;
extern void Snd_SetKeyOffBit_8012FCAC(s32, s32);

void Snd_CtlDamper_80131064(u8 arg0) {
    SndSeq *b;
    SndVoice *a;
    u8 i;

    b = D_8017EBB8;
    b = &b[arg0];
    D_8018070C->unkB = D_8017EB94[b->pos + 2];
    if (D_8017EB94[b->pos + 2] == 0) {
        for (i = 0; i < 0x18; i++) {
            a = &D_8017DB30[i];
            if (a->midiCh == (b->status & 0xF) && a->bank == b->bank && a->seq == arg0 && a->sustain != 0) {
                if (D_8018070C->unkB == 0) {
                    Snd_SetKeyOffBit_8012FCAC(arg0, i);
                    a->released = 1;
                } else {
                    a->damperHeld = 1;
                }
            }
        }
    }
    b->pos += 3;
}
