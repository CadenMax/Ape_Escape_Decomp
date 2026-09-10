#include "ctx.h"

typedef struct Unk8016F3F8 {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x18];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[5];
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 pad36[0xAC];
    /* 0xE2 */ u8 unkE2;
    /* 0xE3 */ u8 padE3[0x3D];
} Unk8016F3F8;

extern Unk8016F3F8 D_8016F3F8[];
extern u8 *D_8016F3D4;

void func_801256B8(s32 arg0) {
    Unk8016F3F8 *p;
    u8 *data;
    s32 off;
    u8 c;

    p = D_8016F3F8;
    p = &p[arg0 & 0xFF];
    p->unk33 = 1;
    p->unkE2 = 1;
    off = p->unkC;
    data = D_8016F3D4;
    c = data[off + 4];
    if (c != 0) {
        if (p->unk31 == c) {
            p->unk33 = 0;
            p->unk31 = 0;
            p->unkE2 = 0;
        } else {
            p->unk28 = (data[off + 3] << 8) + data[off + 2];
            p->unk35 = data[p->unk28];
            p->unk31 = p->unk31 + 1;
        }
    } else {
        p->unk28 = data[off + 3] << 8;
        p->unk28 |= data[p->unkC + 2];
        p->unk35 = data[p->unk28];
    }
    p->unkC = p->unkC + 5;
}
