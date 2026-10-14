#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndBank D_8017E4C0_sndBanks[];
extern SndBankHdr *D_801806C8_sndBank[];
extern SndBankHdr *D_8017EBB0_sndBankHeader;
extern s32 D_8017EB94_sndSeqData[];
extern u8 *D_8017EBA4_sndVibWaveIndex[];
extern u8 *D_8017EBA8_sndVibWaveData[];
extern u8 *D_8017EBA0_sndVelocityTable[];
extern u8 *D_8017EB98_sndProgramTable[];
extern u8 *D_8017EB9C_sndProgramTableCopy[];
SndBankHdr *Snd_SelectSlot_8012EFDC(u32 seq) {
    SndSeq *p;
    SndBank *e;
    SndBankHdr *h;
    s32 *q;

    p = D_8017EBB8_sndSeqs;
    p += seq & 0xFF;
    e = D_8017E4C0_sndBanks;
    h = e[p->bank].hdr;
    D_801806C8_sndBank[0] = h;
    D_8017EBB0_sndBankHeader = h;
    D_8017EB94_sndSeqData[0] = (s32)p->data;
    D_8017EBA8_sndVibWaveData[0] = D_8017EBA4_sndVibWaveIndex[0] = (u8 *)h + h->vibOff;
    q = &(&h->progOff)[p->sePlaying * 4]; // progOff, or seProgOff for an SE
    D_8017EBA0_sndVelocityTable[0] = (u8 *)h + h->velOff;
    D_8017EB9C_sndProgramTableCopy[0] = D_8017EB98_sndProgramTable[0] = (u8 *)h + *q;
    return h;
}
