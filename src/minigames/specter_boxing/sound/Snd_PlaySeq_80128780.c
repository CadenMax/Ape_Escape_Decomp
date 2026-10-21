#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndBank D_8016ED00_sndBanks[];
extern SndBankHdr *D_8016F3F0_sndBankHeader;

void Snd_PlaySeq_80128780(s16 seq) {
    SndSeq *p;
    SndBankHdr *hdr;
    u8 mode;
    s32 tmp;

    p = D_8016F3F8_sndSeqs;
    p = &p[seq];
    hdr = D_8016ED00_sndBanks[p->bank].hdr;
    D_8016F3F0_sndBankHeader = hdr;
    mode = p->loaded;
    if (mode == 1) {
        if (hdr->progOff != -1) {
            tmp = D_8016ED00_sndBanks[p->bank].used;
            if (tmp == mode) {
                p->playing = tmp;
                p->paused = 0;
            }
        }
    }

    p->stopped = 0;
}
