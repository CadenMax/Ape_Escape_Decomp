#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 pad2[0xA];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x15];
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 pad26[1];
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 pad28[0xBB];
    /* 0xE3 */ u8 unkE3;
    /* 0xE4 */ u8 padE4[1];
    /* 0xE5 */ u8 unkE5;
    /* 0xE6 */ u8 unkE6;
    /* 0xE7 */ u8 padE7[0x19];
    /* 0x100 */ u8 unk100;
    /* 0x101 */ u8 unk101;
    /* 0x102 */ u8 pad102[0x12];
    /* 0x114 */ s32 unk114;
    /* 0x118 */ u8 pad118[8];
} Struct8017EBB8;

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u8 pad16[4];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u8 pad1C[0x1C];
    /* 0x38 */ s16 unk38;
    /* 0x3A */ u8 pad3A[0x2C];
} Struct8017DB30;

extern Struct8017EBB8 D_8017EBB8[];
extern Struct8017DB30 D_8017DB30[];

void func_80130280(u8 arg0) {
    Struct8017EBB8 *p;
    Struct8017DB30 *q;
    s16 i;

    p = D_8017EBB8;
    p = &p[arg0];
    if (p->unk27 != 0) {
        p->unkE3 = 1;
        p->unk114 = 0;
        p->unk27 = 0;
        p->unk100 = 0;
        p->unk101 = 0;
        p->unkE5 = 0;
        p->unkE6 = 0;
    } else {
        p->unkC = 0x110;
        p->unk25 = 0;
    }
    for (i = 0; i < 0x18; i++) {
        q = &D_8017DB30[i];
        if (q->unk6 == arg0 && q->unk1A == 0) {
            q->unk14 = 0;
            q->unk38 = 0x40;
        }
    }
    p->unk1 = p->unk0;
}
