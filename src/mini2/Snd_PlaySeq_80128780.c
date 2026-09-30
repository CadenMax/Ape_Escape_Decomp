#include "ctx.h"
#include "sound.h"

typedef struct Unk8016ED00Sub {
    char unk0[0x10];
    s32 unk10;
} Unk8016ED00Sub;

typedef struct Unk8016ED00 {
    s32 unk0;
    Unk8016ED00Sub *unk4;
    s32 unk8;
} Unk8016ED00;

extern SndSeq D_8016F3F8_sndSeqs[];
extern Unk8016ED00 D_8016ED00_sndBanks[];
extern Unk8016ED00Sub *D_8016F3F0_sndBankHeader;

void Snd_PlaySeq_80128780(s16 arg0) {
    SndSeq *p;
    Unk8016ED00Sub *ptr;
    u8 mode;
    s32 tmp;

    p = D_8016F3F8_sndSeqs;
    p = &p[arg0];
    ptr = D_8016ED00_sndBanks[p->bank].unk4;
    D_8016F3F0_sndBankHeader = ptr;
    mode = p->loaded;
    if (mode == 1) {
        if (ptr->unk10 != -1) {
            tmp = D_8016ED00_sndBanks[p->bank].unk0;
            if (tmp == mode) {
                p->playing = tmp;
                p->paused = 0;
            }
        }
    }
    p->stopped = 0;
}
