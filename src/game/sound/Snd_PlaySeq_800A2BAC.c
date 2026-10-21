#include "ctx.h"
#include "sound.h"

extern SndBank D_800E1240_sndBanks[];
extern SndBankHdr *D_800E1930_sndBankHeader;
extern SndSeq D_800F5B80_sndSeqs[];

void Snd_PlaySeq_800A2BAC(s16 seq) {
    SndSeq *p;
    SndBankHdr *hdr;
    u8 mode;
    s32 tmp;

    p = D_800F5B80_sndSeqs;
    p = &p[seq];
    hdr = D_800E1240_sndBanks[p->bank].hdr;
    D_800E1930_sndBankHeader = hdr;
    mode = p->loaded;
    if (mode == 1) {
        if (hdr->progOff != -1) {
            tmp = D_800E1240_sndBanks[p->bank].used;
            if (tmp == mode) {
                p->playing = tmp;
                p->paused = 0;
            }
        }
    }

    p->stopped = 0;
}
