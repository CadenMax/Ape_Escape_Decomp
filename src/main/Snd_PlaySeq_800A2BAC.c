#include "ctx.h"
#include "sound.h"

typedef struct Struct800E1930 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct800E1930;

typedef struct Struct800E1240 {
    s32 unk0;
    Struct800E1930 *unk4;
    s32 unk8;
} Struct800E1240;

extern Struct800E1240 D_800E1240_sndBanks[];
extern Struct800E1930 *D_800E1930_sndBankHeader;
extern SndSeq D_800F5B80_sndSeqs[];

void Snd_PlaySeq_800A2BAC(s16 arg0) {
    SndSeq *p;
    Struct800E1930 *ptr;
    u8 mode;
    s32 tmp;

    p = D_800F5B80_sndSeqs;
    p = &p[arg0];
    ptr = D_800E1240_sndBanks[p->bank].unk4;
    D_800E1930_sndBankHeader = ptr;
    mode = p->loaded;
    if (mode == 1) {
        if (ptr->unk10 != -1) {
            tmp = D_800E1240_sndBanks[p->bank].unk0;
            if (tmp == mode) {
                p->playing = tmp;
                p->paused = 0;
            }
        }
    }
    p->stopped = 0;
}
