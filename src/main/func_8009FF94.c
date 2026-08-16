#include "ctx.h"

typedef struct Unk800F5B80 {
    /* 0x000 */ u8 unk0[3];
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 unk4[8];
    /* 0x00C */ s32 unkC;
    /* 0x010 */ u8 unk10[0x109];
    /* 0x119 */ u8 unk119;
    /* 0x11A */ u8 unk11A;
    /* 0x11B */ u8 unk11B;
    /* 0x11C */ u8 unk11C[4];
} Unk800F5B80;

extern Unk800F5B80 D_800F5B80[];

void func_8009FF94(s32 arg0) {
    Unk800F5B80 *p;
    Unk800F5B80 *base;

    base = D_800F5B80;
    p = base;
    p += (arg0 & 0xFF);

    switch (p->unk11A) {
    case 0:
        p->unk11B = 0;
        p->unk119 = p->unk3;
        break;
    case 1:
        p->unk11B = p->unk3;
        break;
    case 2:
        p->unk11B = p->unk3;
        break;
    }
    p->unkC += 3;
}
