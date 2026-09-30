#include "ctx.h"

typedef unsigned short u16_;

typedef struct Hdr {
    int unk0;
    u16_ unk4;
    u16_ unk6;
    u16_ unk8;
    u16_ unkA;
} Hdr;

typedef struct Out {
    Hdr *unk0;
    char *unk4;
    char *unk8;
    char *unkC;
} Out;

void Model_BindRigid_80015D30(Out *out, Hdr *hdr) {
    Hdr *old;

    out->unk0 = hdr;
    out->unk8 = (char *)hdr + ((hdr->unk6 * 2 + hdr->unk8) * 4 + 0xC);
    old = hdr;
    hdr = (Hdr *)((char *)hdr + (hdr->unk8 * 4 + 0xC));
    out->unk4 = (char *)old + 0xC;
    out->unkC = (char *)hdr;
}
