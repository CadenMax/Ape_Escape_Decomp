#include "ctx.h"
#include "sound.h"

typedef struct Ent { s32 a, b, c, d; } Ent;
typedef struct Hdr { s32 h[4]; Ent e[1]; } Hdr;
typedef struct E1240 { s32 unk0; Hdr *unk4; s32 unk8; } E1240;
extern SndSeq D_8017EBB8_sndSeqs[];
extern E1240 D_8017E4C0_sndBanks[];
extern Hdr *D_801806C8_sndBank[];
extern Hdr *D_8017EBB0_sndBankHeader;
extern s32 D_8017EB94_sndSeqData[];
extern u8 *D_8017EBA4_sndVibWaveIndex[];
extern u8 *D_8017EBA8_sndVibWaveData[];
extern u8 *D_8017EBA0_sndVelocityTable[];
extern u8 *D_8017EB98_sndProgramTable[];
extern u8 *D_8017EB9C[];
Hdr *Snd_SelectSlot_8012EFDC(u32 seq) {
    SndSeq *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_8017EBB8_sndSeqs;
    p += seq & 0xFF;
    e = D_8017E4C0_sndBanks;
    h = e[p->bank].unk4;
    D_801806C8_sndBank[0] = h;
    D_8017EBB0_sndBankHeader = h;
    D_8017EB94_sndSeqData[0] = (s32)p->data;
    D_8017EBA8_sndVibWaveData[0] = D_8017EBA4_sndVibWaveIndex[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->sePlaying].a;
    D_8017EBA0_sndVelocityTable[0] = (u8 *)h + h->e[0].b;
    D_8017EB9C[0] = D_8017EB98_sndProgramTable[0] = (u8 *)h + *q;
    return h;
}
