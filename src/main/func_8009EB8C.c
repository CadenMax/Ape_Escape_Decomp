#include "ctx.h"

typedef struct Unk5B80 {
    u8 unk0;
    u8 unk1;
    u8 pad2[0xA];
    s32 unkC;
    u8 pad10[0x15];
    u8 unk25;
    u8 pad26;
    u8 unk27;
    u8 pad28[0xBB];
    u8 unkE3;
    u8 padE4;
    u8 unkE5;
    u8 unkE6;
    u8 padE7[0x19];
    u8 unk100;
    u8 unk101;
    u8 pad102[0x12];
    s32 unk114;
    u8 pad118[8];
} Unk5B80;

typedef struct Unk08B0 {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[0xC];
    s16 unk14;
    u8 pad16[4];
    u16 unk1A;
    u8 pad1C[0x1C];
    s16 unk38;
    u8 pad3A[0x2C];
} Unk08B0;

extern Unk5B80 D_800F5B80[];
extern Unk08B0 D_800E08B0[];

void func_8009EB8C(u8 arg0) {
    Unk5B80 *p;
    Unk08B0 *q;
    s16 i;

    p = D_800F5B80;
    p += arg0;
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
    i = 0;
    do {
        q = &D_800E08B0[i];
        if (q->unk6 == arg0 && q->unk1A == 0) {
            q->unk14 = 0;
            q->unk38 = 0x40;
        }
        i++;
    } while (i < 0x18);
    p->unk1 = p->unk0;
}
