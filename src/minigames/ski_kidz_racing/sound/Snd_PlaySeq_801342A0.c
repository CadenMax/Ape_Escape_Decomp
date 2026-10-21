#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndBank D_8017E4C0_sndBanks[];
extern SndBankHdr *D_8017EBB0_sndBankHeader;

void Snd_PlaySeq_801342A0(s16 seq) {
    SndSeq *p;
    SndBankHdr *q;
    u8 t;
    s32 v;

    p = D_8017EBB8_sndSeqs;
    p += seq;
    q = D_8017E4C0_sndBanks[p->bank].hdr;
    D_8017EBB0_sndBankHeader = q;
    t = p->loaded;
    if (t == 1 && q->progOff != -1) {
        v = D_8017E4C0_sndBanks[p->bank].used;
        if (v == t) {
            p->playing = v;
            p->paused = 0;
        }
    }

    p->stopped = 0;
}
