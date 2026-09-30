#include "ctx.h"
#include "sound.h"

typedef struct Ent { s32 a, b, c, d; } Ent;
typedef struct Hdr { s32 h[4]; Ent e[1]; } Hdr;
typedef struct E1240 { s32 unk0; Hdr *unk4; s32 unk8; } E1240;

extern SndSeq D_8016F3F8_sndSeqs[];
extern E1240 D_8016ED00_sndBanks[];
extern Hdr *D_80170F08_sndBank[];
extern Hdr *D_8016F3F0_sndBankHeader;
extern s32 D_8016F3D4_sndSeqData[];
extern u8 *D_8016F3E4_sndVibWaveIndex[];
extern u8 *D_8016F3E8_sndVibWaveData[];
extern u8 *D_8016F3E0_sndVelocityTable[];
extern u8 *D_8016F3D8_sndProgramTable[];
extern u8 *D_8016F3DC[];
Hdr *Snd_SelectSlot_801234BC(u32 seq) {
    SndSeq *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_8016F3F8_sndSeqs;
    p += seq & 0xFF;
    e = D_8016ED00_sndBanks;
    h = e[p->bank].unk4;
    D_80170F08_sndBank[0] = h;
    D_8016F3F0_sndBankHeader = h;
    D_8016F3D4_sndSeqData[0] = (s32)p->data;
    D_8016F3E8_sndVibWaveData[0] = D_8016F3E4_sndVibWaveIndex[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->sePlaying].a;
    D_8016F3E0_sndVelocityTable[0] = (u8 *)h + h->e[0].b;
    D_8016F3DC[0] = D_8016F3D8_sndProgramTable[0] = (u8 *)h + *q;
    return h;
}
