#include "ctx.h"
#include "sound.h"

typedef struct Ent { s32 a, b, c, d; } Ent;
typedef struct Hdr { s32 h[4]; Ent e[1]; } Hdr;
typedef struct E1240 { s32 unk0; Hdr *unk4; s32 unk8; } E1240;
extern SndSeq D_800F5B80_sndSeqs[];
extern E1240 D_800E1240_sndBanks[];
extern Hdr *D_800F7688_sndBank[];
extern Hdr *D_800E1930_sndBankHeader;
extern s32 D_800E1914_sndSeqData[];
extern u8 *D_800E1924[];
extern u8 *D_800E1928[];
extern u8 *D_800E1920[];
extern u8 *D_800E1918[];
extern u8 *D_800E191C[];
Hdr *Snd_SelectSlot_8009D8A8(u32 arg0) {
    SndSeq *p;
    E1240 *e;
    Hdr *h;
    s32 *q;

    p = D_800F5B80_sndSeqs;
    p += arg0 & 0xFF;
    e = D_800E1240_sndBanks;
    h = e[p->bank].unk4;
    D_800F7688_sndBank[0] = h;
    D_800E1930_sndBankHeader = h;
    D_800E1914_sndSeqData[0] = (s32)p->data;
    D_800E1928[0] = D_800E1924[0] = (u8 *)h + h->e[0].c;
    q = &h->e[p->sePlaying].a;
    D_800E1920[0] = (u8 *)h + h->e[0].b;
    D_800E191C[0] = D_800E1918[0] = (u8 *)h + *q;
    return h;
}
