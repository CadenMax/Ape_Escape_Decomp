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

extern Chan D_8016F3F8[];
extern Adsr *D_80170F44;
extern StructE D_8016E370[];
extern SpuRegs *D_8016F3F4;
extern void func_80127CE8(u8);
extern void func_80127DAC(u8, u8);
extern void func_80127EE4(u8);
extern void func_80127E3C(u8);

void func_80125798(u8 arg0) {
    Chan *p;
    StructE *e;
    s16 i;

    p = D_8016F3F8;
    p = &p[arg0];
    switch (p->unk11B) {
    case 0:
        p->unk11B = 0;
        p->unk119 = p->unk3;
        goto end;
    case 4:
        D_80170F44->unk6 &= 0xFF;
        D_80170F44->unk6 |= (0x7F - p->unk3) << 8;
        break;
    case 5:
        D_80170F44->unk6 &= 0xFF;
        D_80170F44->unk6 = D_80170F44->unk6 | ((0x7F - p->unk3) << 8) | 0x8000;
        break;
    case 6:
        D_80170F44->unk6 &= 0xFF0F;
        D_80170F44->unk6 |= ((0x7F - p->unk3) >> 3) << 4;
        break;
    case 7:
        D_80170F44->unk6 &= 0xFFF0;
        D_80170F44->unk6 |= p->unk3 >> 3;
        break;
    case 8:
        D_80170F44->unk8 &= 0x3F;
        D_80170F44->unk8 |= (0x7F - p->unk3) << 6;
        D_80170F44->unk8 |= 0x4000 - p->unk11E;
        break;
    case 9:
        D_80170F44->unk8 &= 0x3F;
        D_80170F44->unk8 |= ((0x7F - p->unk3) << 6);
        D_80170F44->unk8 |= 0x8000;
        D_80170F44->unk8 |= 0x4000 - p->unk11E;
        break;
    case 10:
        D_80170F44->unk8 &= 0xFFC0;
        D_80170F44->unk8 |= (0x7F - p->unk3) >> 2;
        break;
    case 11:
        D_80170F44->unk8 &= 0xFFC0;
        D_80170F44->unk8 = D_80170F44->unk8 | ((0x7F - p->unk3) >> 2) | 0x20;
        break;
    case 12:
        if (p->unk3 > 0x40) {
            p->unk11E = 0x4000;
        } else {
            p->unk11E = 0;
        }
        break;
    case 15:
        func_80127CE8(p->unk3);
        goto end;
    case 16:
        func_80127DAC(p->unk3, p->unk3);
        goto end;
    case 17:
        func_80127EE4(p->unk3);
        goto end;
    case 18:
    case 19:
        func_80127E3C(p->unk3);
        goto end;
    }
    for (i = 0; i < 0x18; i++) {
        e = &D_8016E370[i];
        if (e->unk02 == 1 && e->unk04 == (p->unk0 & 0xF) && e->unk1A == 0 && e->unk06 == arg0 &&
            (p->unk11C == 0xFF || e->unk0E == p->unk11C)) {
            D_8016F3F4->voice[i].unk8 = D_80170F44->unk6;
            D_8016F3F4->voice[i].unkA = D_80170F44->unk8;
        }
    }
end:
    p->unkC += 3;
}
