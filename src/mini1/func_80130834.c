#include "ctx.h"

typedef struct StructP {
    u8 pad00[0x0C];
    s32 unk0C;
    u8 pad10[0x20 - 0x10];
    u8 unk20;
    u8 pad21[0x118 - 0x21];
    u8 unk118;
    u8 pad119[0x120 - 0x119];
} StructP;

typedef struct StructE {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u8 pad08[0x1A - 0x08];
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x3E - 0x24];
    u16 unk3E;
    u8 pad40[0x44 - 0x40];
    u16 unk44;
    u8 pad46[0x4E - 0x46];
    u16 unk4E;
    u8 pad50[0x60 - 0x50];
    u16 unk60;
    u16 unk62;
    u16 unk64;
} StructE;

typedef struct StructG {
    u8 pad00[0x3E];
    u16 unk3E;
} StructG;

extern StructP D_8017EBB8[];
extern StructE D_8017DB30[];
extern StructG D_801806C0;
extern u8 *D_8017EB94;

void func_80130834(u8 arg0) {
    StructP *p;
    StructE *e;
    StructG *g;
    s32 i;
    u16 t;
    u16 u;

    p = D_8017EBB8;
    g = &D_801806C0;
    p += arg0;
    for (i = 0; (u8)i < 0x18; i++) {
        e = &D_8017DB30[(u8)i];
        t = e->unk00;
        if (t == 1 && (u = e->unk1A) == t && e->unk22 == p->unk20 &&
            e->unk3E == D_8017EB94[p->unk0C + 4] &&
            e->unk02 == D_8017EB94[p->unk0C + 5] && e->unk06 == arg0) {
            if (e->unk62 != 0) {
                e->unk4E = p->unk118;
            }
            e->unk44 = u;
            e->unk60 = D_8017EB94[p->unk0C + 3];
            e->unk62 = ((D_8017EB94[p->unk0C + 2] << 2) * g->unk3E) / 60;
            e->unk64 = ((D_8017EB94[p->unk0C + 2] << 2) * g->unk3E) / 60;
        }
    }
    p->unk0C += 6;
}

