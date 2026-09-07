#include "ctx.h"

typedef struct UnkA {
    short unk00;
    short unk02;
    short unk04;
    short unk06;
    unsigned short unk08;
    short unk0A;
    short unk0C;
    short unk0E;
    short unk10;
    short unk12;
    short unk14;
    short unk16;
    short unk18[7];
    unsigned short unk26;
    short unk28[8];
} UnkA;

typedef struct UnkB {
    short pad0[11];
    short unk16;
    short pad2[4];
} UnkB;

extern UnkA *D_800EC410[];
extern UnkB *D_800B4E24;

s32 func_80141C3C(UnkA *arg0) {
    UnkA *e;
    int idx;
    unsigned short tmp;

    e = &D_800EC410[0x2085][arg0->unk04];
    tmp = e->unk08;
    idx = e->unk0E;
    e->unk26 = tmp;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0;
    }
    arg0->unk0E = -1;
    arg0->unk02 = 0;
    arg0->unk06 = 0;
    arg0->unk12 = 0;
    arg0->unk14 = 0;
    arg0->unk16 = 0;
    return 0;
}
