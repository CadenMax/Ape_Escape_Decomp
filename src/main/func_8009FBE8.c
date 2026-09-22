#include "ctx.h"

typedef struct Chan {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    u8 pad10[0x119 - 0x10];
    u8 unk119;
    u8 pad11A;
    u8 unk11B;
    u8 unk11C;
    u8 pad11D;
    u16 unk11E;
} Chan;

typedef struct Adsr {
    u8 pad0[6];
    u16 unk6;
    u16 unk8;
} Adsr;

typedef struct StructE {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u8 pad08[0xE - 0x8];
    u16 unk0E;
    u8 pad10[0x1A - 0x10];
    u16 unk1A;
    u8 pad1C[0x66 - 0x1C];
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
} SpuRegs;

extern Chan D_800F5B80[];
extern Adsr *D_800B4EB0;
extern StructE D_800E08B0[];
extern SpuRegs *D_800E1934;
extern void func_800A2110(u8);
extern void func_800A21D4(u8, u8);
extern void func_800A230C(u8);
extern void func_800A2264(u8);

void func_8009FBE8(u8 arg0) {
    Chan *p;
    StructE *e;
    u16 i;

    p = D_800F5B80;
    p = &p[arg0];
    switch (p->unk11B) {
    case 0:
        p->unk11B = 0;
        p->unk119 = p->unk3;
        goto end;
    case 4:
        D_800B4EB0->unk6 &= 0xFF;
        D_800B4EB0->unk6 |= (0x7F - p->unk3) << 8;
        break;
    case 5:
        D_800B4EB0->unk6 &= 0xFF;
        D_800B4EB0->unk6 = D_800B4EB0->unk6 | ((0x7F - p->unk3) << 8) | 0x8000;
        break;
    case 6:
        D_800B4EB0->unk6 &= 0xFF0F;
        D_800B4EB0->unk6 |= ((0x7F - p->unk3) >> 3) << 4;
        break;
    case 7:
        D_800B4EB0->unk6 &= 0xFFF0;
        D_800B4EB0->unk6 |= p->unk3 >> 3;
        break;
    case 8:
        D_800B4EB0->unk8 &= 0x3F;
        D_800B4EB0->unk8 |= (0x7F - p->unk3) << 6;
        D_800B4EB0->unk8 |= 0x4000 - p->unk11E;
        break;
    case 9:
        D_800B4EB0->unk8 &= 0x3F;
        D_800B4EB0->unk8 |= ((0x7F - p->unk3) << 6);
        D_800B4EB0->unk8 |= 0x8000;
        D_800B4EB0->unk8 |= 0x4000 - p->unk11E;
        break;
    case 10:
        D_800B4EB0->unk8 &= 0xFFC0;
        D_800B4EB0->unk8 |= (0x7F - p->unk3) >> 2;
        break;
    case 11:
        D_800B4EB0->unk8 &= 0xFFC0;
        D_800B4EB0->unk8 = D_800B4EB0->unk8 | ((0x7F - p->unk3) >> 2) | 0x20;
        break;
    case 12:
        if (p->unk3 > 0x40) {
            p->unk11E = 0x4000;
        } else {
            p->unk11E = 0;
        }
        break;
    case 15:
        func_800A2110(p->unk3);
        goto end;
    case 16:
        func_800A21D4(p->unk3, p->unk3);
        goto end;
    case 17:
        func_800A230C(p->unk3);
        goto end;
    case 18:
    case 19:
        func_800A2264(p->unk3);
        goto end;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_800E08B0[i];
        if (e->unk02 == 1 && e->unk04 == (p->unk0 & 0xF) && e->unk1A == 0 && e->unk06 == arg0 &&
            (p->unk11C == 0xFF || e->unk0E == p->unk11C)) {
            D_800E1934->voice[i].unk8 = D_800B4EB0->unk6;
            D_800E1934->voice[i].unkA = D_800B4EB0->unk8;
        }
    }
end:
    p->unkC += 3;
}
