#include "ctx.h"

typedef struct Chan {
    u8 pad0[0xC];
    s32 unkC;
    u8 *unk10;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 unk25;
    u8 pad26[0x31 - 0x26];
    u8 unk31;
    u8 pad32[0xDE - 0x32];
    u16 unkDE;
    u16 unkE0;
    u8 padE2[2];
    u8 unkE4;
    u8 padE5[0x120 - 0xE5];
} Chan;

typedef struct Hdr {
    u8 pad0[0x10];
    s32 unk10;
} Hdr;

typedef struct E1240 {
    s32 unk0;
    Hdr *unk4;
    s32 unk8;
} E1240;

typedef struct StructE {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u8 pad0A[0x14 - 0x0A];
    u16 unk14;
    u16 unk16;
    u8 pad18[0x1A - 0x18];
    u16 unk1A;
    u8 pad1C[0x38 - 0x1C];
    u16 unk38;
    u8 pad3A[0x66 - 0x3A];
} StructE;

typedef struct Voice {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Voice;

typedef struct SpuRegs {
    Voice voice[24];
    u8 pad180[0xC];
    u16 unk18C;
    u16 unk18E;
} SpuRegs;

typedef struct Prog {
    u8 pad0[9];
    u8 unk9;
    u8 padA[6];
} Prog;

extern Chan D_800F5B80[];
extern E1240 D_800E1240[];
extern Hdr *D_800E1930;
extern StructE D_800E08B0[];
extern SpuRegs *D_800E1934;
extern Prog *D_800B4EA0;
extern void func_8009E5B8(u8, u8);
extern void func_8009D87C(s32);

void func_800A2C4C(s16 ch, s16 mode) {
    Chan *p;
    StructE *e;
    u16 flag;
    u16 i;
    s32 t;

    flag = 0;
    p = D_800F5B80;
    p = &p[ch];
    D_800E1930 = D_800E1240[p->unk20].unk4;
    if (p->unk24 != 1) {
        return;
    }
    if (D_800E1930->unk10 == -1) {
        return;
    }
    if ((t = D_800E1240[p->unk20].unk0) != 1) {
        return;
    }
    switch (mode) {
    case 1:
        flag = 1;
    case 0:
        do {
            p->unkC = 0x110;
            p->unk25 = 0;
            p->unk18 = t;
            p->unkE4 = 0;
        } while (0);
        p->unk31 = 0;
        break;
    case 2:
        if (p->unk25 != 0) {
            p->unk25 = 0;
            p->unkE4 = 1;
            break;
        }
        if (p->unk18 == 1) {
            break;
        }
        p->unk25 = 1;
        p->unkE4 = 0;
        return;
    case 3:
        if (p->unk25 == 0) {
            if (p->unk18 == 1) {
                return;
            }
            p->unk25 = 1;
            p->unkE4 = 0;
            return;
        }
        p->unk25 = 0;
        p->unkE4 = 1;
        return;
    default:
        return;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0[i];
        if (e->unk06 == ch && e->unk1A == 0) {
            e->unk00 = 0;
            e->unk08 = 1;
            e->unk38 = 0x40;
            e->unk14 = 0;
            e->unk16 = 0;
            func_8009E5B8(ch, i);
            if (flag) {
                D_800E1934->voice[i].unk8 = 0;
                D_800E1934->voice[i].unkA = 0;
            }
        }
    }
    D_800B4EA0 = (Prog *)(p->unk10 + 0x10);
    for (i = 0; i < 0x10; i++) {
        D_800B4EA0->unk9 = 0;
        D_800B4EA0++;
    }
    D_800E1934->unk18C = p->unkDE;
    func_8009D87C(2);
    D_800E1934->unk18E = p->unkE0;
    p->unkE0 = 0;
    p->unkDE = 0;
}
