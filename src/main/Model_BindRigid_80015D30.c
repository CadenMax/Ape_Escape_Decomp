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

void Model_BindRigid_80015D30(Out *arg0, Hdr *arg1) {
    Hdr *old;

    arg0->unk0 = arg1;
    arg0->unk8 = (char *)arg1 + ((arg1->unk6 * 2 + arg1->unk8) * 4 + 0xC);
    old = arg1;
    arg1 = (Hdr *)((char *)arg1 + (arg1->unk8 * 4 + 0xC));
    arg0->unk4 = (char *)old + 0xC;
    arg0->unkC = (char *)arg1;
}
