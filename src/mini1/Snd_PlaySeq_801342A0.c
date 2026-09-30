#include "ctx.h"
#include "sound.h"

typedef struct Struct8017EBB0 {
    char unk0[0x10];
    s32 unk10;
} Struct8017EBB0;

typedef struct Struct8017E4C0 {
    s32 unk0;
    Struct8017EBB0 *unk4;
    s32 unk8;
} Struct8017E4C0;

extern SndSeq D_8017EBB8_sndSeqs[];
extern Struct8017E4C0 D_8017E4C0_sndBanks[];
extern Struct8017EBB0 *D_8017EBB0_sndBankHeader;

void Snd_PlaySeq_801342A0(s16 arg0) {
    SndSeq *p;
    Struct8017EBB0 *q;
    u8 t;
    s32 v;

    p = D_8017EBB8_sndSeqs;
    p += arg0;
    q = D_8017E4C0_sndBanks[p->bank].unk4;
    D_8017EBB0_sndBankHeader = q;
    t = p->loaded;
    if (t == 1 && q->unk10 != -1) {
        v = D_8017E4C0_sndBanks[p->bank].unk0;
        if (v == t) {
            p->playing = v;
            p->paused = 0;
        }
    }
    p->stopped = 0;
}
