#include "ctx.h"
#include "sound.h"

extern SndSeq D_800F5B80_sndSeqs[];
extern SndBank D_800E1240_sndBanks[];
extern SndBankHdr *D_800F7688_sndBank[];
extern SndBankHdr *D_800E1930_sndBankHeader;
extern s32 D_800E1914_sndSeqData[];
extern u8 *D_800E1924_sndVibWaveIndex[];
extern u8 *D_800E1928_sndVibWaveData[];
extern u8 *D_800E1920_sndVelocityTable[];
extern u8 *D_800E1918_sndProgramTable[];
extern u8 *D_800E191C_sndProgramTableCopy[];
SndBankHdr *Snd_SelectSlot_8009D8A8(u32 seq) {
    SndSeq *p;
    SndBank *e;
    SndBankHdr *h;
    s32 *q;

    p = D_800F5B80_sndSeqs;
    p += seq & 0xFF;
    e = D_800E1240_sndBanks;
    h = e[p->bank].hdr;
    D_800F7688_sndBank[0] = h;
    D_800E1930_sndBankHeader = h;
    D_800E1914_sndSeqData[0] = (s32)p->data;
    D_800E1928_sndVibWaveData[0] = D_800E1924_sndVibWaveIndex[0] = (u8 *)h + h->vibOff;
    q = &(&h->progOff)[p->sePlaying * 4]; // progOff, or seProgOff for an SE
    D_800E1920_sndVelocityTable[0] = (u8 *)h + h->velOff;
    D_800E191C_sndProgramTableCopy[0] = D_800E1918_sndProgramTable[0] = (u8 *)h + *q;
    return h;
}
