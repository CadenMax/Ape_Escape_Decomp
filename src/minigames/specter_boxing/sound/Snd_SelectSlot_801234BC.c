#include "ctx.h"
#include "sound.h"

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndBank D_8016ED00_sndBanks[];
extern SndBankHdr *D_80170F08_sndBank[];
extern SndBankHdr *D_8016F3F0_sndBankHeader;
extern s32 D_8016F3D4_sndSeqData[];
extern u8 *D_8016F3E4_sndVibWaveIndex[];
extern u8 *D_8016F3E8_sndVibWaveData[];
extern u8 *D_8016F3E0_sndVelocityTable[];
extern u8 *D_8016F3D8_sndProgramTable[];
extern u8 *D_8016F3DC_sndProgramTableCopy[];
SndBankHdr *Snd_SelectSlot_801234BC(u32 seq) {
    SndSeq *p;
    SndBank *e;
    SndBankHdr *h;
    s32 *q;

    p = D_8016F3F8_sndSeqs;
    p += seq & 0xFF;
    e = D_8016ED00_sndBanks;
    h = e[p->bank].hdr;
    D_80170F08_sndBank[0] = h;
    D_8016F3F0_sndBankHeader = h;
    D_8016F3D4_sndSeqData[0] = (s32)p->data;
    D_8016F3E8_sndVibWaveData[0] = D_8016F3E4_sndVibWaveIndex[0] = (u8 *)h + h->vibOff;
    q = &(&h->progOff)[p->sePlaying * 4]; // progOff, or seProgOff for an SE
    D_8016F3E0_sndVelocityTable[0] = (u8 *)h + h->velOff;
    D_8016F3DC_sndProgramTableCopy[0] = D_8016F3D8_sndProgramTable[0] = (u8 *)h + *q;
    return h;
}
