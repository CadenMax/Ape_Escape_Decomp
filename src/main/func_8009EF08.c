#include "ctx.h"

typedef struct Struct8016F3F8 {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    u8 pad10[0x10];
    u8 unk20;
    u8 pad21[0x6];
    u8 unk27;
    u8 pad28[0xF8];
} Struct8016F3F8;

typedef struct Struct8016E370 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 pad8[0xD];
    u16 unk22;
    u16 pad24[0xC];
    s16 unk3C;
    u16 unk3E;
    u8 pad40[0x26];
} Struct8016E370;

typedef struct Struct80170F4C {
    u8 pad0[0xC];
    u8 unkC;
} Struct80170F4C;

extern Struct8016F3F8 D_800F5B80[];
extern Struct8016E370 D_800E08B0[];
extern Struct80170F4C *D_800B4EA0;
extern u32 D_800E1914;

void func_8009EF08(u8 arg0) {
    Struct8016F3F8 *p;
    Struct8016E370 *e;
    u8 *q;
    u16 val;
    u16 i;

    p = D_800F5B80;
    p = &p[arg0];
    val = 240 / (60 - ((((u8 *)(p->unkC + D_800E1914))[2] * 58) / 127));
    if (p->unk27 != 0) {
        for (i = 0; i < 0x18; i++) {
            e = &D_800E08B0[i];
            if (e->unk4 == (p->unk0 & 0xF)) {
                q = (u8 *)(p->unkC + D_800E1914);
                if ((e->unk3E == q[3]) && (e->unk2 == q[4]) && (e->unk22 == p->unk20) &&
                    (e->unk6 == arg0) && (e->unk0 == 1)) {
                    e->unk3C = val;
                }
            }
        }
        p->unkC += 5;
    } else {
        D_800B4EA0->unkC = val;
        for (i = 0; i < 0x18; i++) {
            e = &D_800E08B0[i];
            if ((e->unk4 == (p->unk0 & 0xF)) && (e->unk22 == p->unk20) &&
                (e->unk6 == arg0) && (e->unk0 == 1)) {
                e->unk3C = val;
            }
        }
        p->unkC += 3;
    }
}
