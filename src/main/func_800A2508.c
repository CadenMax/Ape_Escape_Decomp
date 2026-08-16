#include "ctx.h"

typedef struct StructE08B0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x12];
    u16 unk1A;
    u8 pad1C[6];
    u16 unk22;
    u8 pad24[0x42];
} StructE08B0;

typedef struct StructB4EA0 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xA];
    s8 unkE;
    u8 padF;
} StructB4EA0;

typedef struct StructF5B80 {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[3];
    u8 unk24;
    u8 pad25[0xFB];
} StructF5B80;

extern StructF5B80 D_800F5B80[];
extern StructE08B0 D_800E08B0[];
extern u8 *D_800B4EA4;
extern StructB4EA0 *D_800B4EA0;

extern void func_800A09E0(u16, StructE08B0 *);

s16 func_800A2508(s16 arg0, s16 arg1) {
    u16 ret;
    StructF5B80 *p;
    StructE08B0 *e;
    u32 base;
    u16 i;
    u16 state;
    s16 idx;

    p = D_800F5B80;
    if (arg0 < 0x18) {
        if (arg1 < 0x80) {
            p += arg0;
            if (p->unk24 != 0) {
                D_800B4EA4 = p->unk10;
                ret = *D_800B4EA4;
                *D_800B4EA4 = arg1;
                D_800B4EA0 = (StructB4EA0 *) (p->unk10 + 0x10);
                for (i = 0; i < 0x10; i++) {
                    D_800B4EA0->unkE = (D_800B4EA0->unk3 * arg1) >> 7;
                    D_800B4EA0++;
                }
                i = 0;
                base = (u32) D_800E08B0;
                state = 1;
                idx = arg0;
                for (; i < 0x18; i++) {
                    e = (StructE08B0 *) (i * sizeof(StructE08B0) + base);
                    if (e->unk0 == state && e->unk22 == p->unk20 && e->unk1A == 0 && e->unk6 == idx) {
                        func_800A09E0(i, e);
                    }
                }
            } else {
                ret = 0xFFFF;
            }
        } else {
            ret = 0xFFFF;
        }
    } else {
        ret = 0xFFFF;
    }
    return ret;
}
