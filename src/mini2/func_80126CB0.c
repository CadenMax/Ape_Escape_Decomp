#include "ctx.h"

typedef struct Unk8016E370 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x1A - 0x8];
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x66 - 0x24];
} Unk8016E370;

typedef struct Unk80170F48 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0xE - 0x4];
    s8 unkE;
    u8 unkF;
} Unk80170F48;

typedef struct Unk8016F3F8 {
    u8 pad0[0x10];
    Unk80170F48 *unk10;
    u8 pad14[0x20 - 0x14];
    u8 unk20;
    u8 pad21[0x120 - 0x21];
} Unk8016F3F8;

extern Unk8016F3F8 D_8016F3F8[];
extern Unk8016E370 D_8016E370[];
extern Unk80170F48 *D_80170F48;
extern Unk80170F48 *D_80170F4C;
extern void func_801265A0(u8, Unk8016E370 *);

void func_80126CB0(s16 arg0, s16 arg1, s16 arg2) {
    Unk8016F3F8 *p = D_8016F3F8;
    u8 i;

    p += arg0;
    D_80170F48 = p->unk10;
    D_80170F4C = &p->unk10[arg1 + 1];
    D_80170F4C->unk3 = arg2;
    D_80170F4C->unkE = (arg2 * D_80170F48->unk0) >> 7;

    for (i = 0; i < 0x18; i++) {
        Unk8016E370 *e = &D_8016E370[i];
        if ((e->unk0 == 1) && (e->unk1A == 0) && (e->unk22 == p->unk20) &&
            (e->unk6 == arg0) && (e->unk4 == arg1)) {
            func_801265A0(i, e);
        }
    }
}
