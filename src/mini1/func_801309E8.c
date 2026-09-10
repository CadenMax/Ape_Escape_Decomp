#include "ctx.h"

typedef struct StructP {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    u8 pad04[0x0C - 0x04];
    s32 unk0C;
    u8 pad10[0x20 - 0x10];
    u8 unk20;
    u8 pad21[0x27 - 0x21];
    u8 unk27;
    u8 pad28[0x120 - 0x28];
} StructP;

typedef union UnkE2C {
    u16 h;
    u8 b;
} UnkE2C;

typedef struct StructE {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u8 unk0E;
    u8 unk0F;
    u8 pad10[0x18 - 0x10];
    u16 unk18;
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x2C - 0x24];
    UnkE2C unk2C;
    u8 pad2E[0x3E - 0x2E];
    u16 unk3E;
    u8 pad40[0x46 - 0x40];
    u16 unk46;
    u8 pad48[0x50 - 0x48];
    u16 unk50;
    u16 unk52;
    u16 unk54;
    u16 unk56;
    u8 pad58[0x66 - 0x58];
} StructE;

typedef struct StructQ {
    s16 unk00;
    s16 unk02;
    u8 pad04[0x10 - 0x04];
} StructQ;

typedef struct StructG {
    u8 pad00[0x3E];
    u16 unk3E;
} StructG;

typedef struct StructR {
    u8 pad00[0x03];
    u8 unk03;
    u8 pad04[0x0E - 0x04];
    s8 unk0E;
} StructR;

extern StructP D_8017EBB8[];
extern StructE D_8017DB30[];
extern StructQ *D_8017EBB4;
extern StructG D_801806C0;
extern StructR *D_8018070C;
extern u8 *D_80180708;
extern u8 *D_8017EB94;

extern s32 func_8012FF58(s32, s32);
extern s16 func_8012FE88(s32, s32, s32);

void func_801309E8(u8 arg0) {
    StructP *p;
    StructE *e;
    StructE *f;
    StructQ *q;
    StructG *g;
    s32 i;
    u16 t;
    u16 u;
    s16 r;

    p = D_8017EBB8;
    p += arg0;
    g = &D_801806C0;
    if (p->unk27 != 0) {
        for (i = 0; (u8)i < 0x18; i++) {
            e = &D_8017DB30[(u8)i];
            t = e->unk00;
            if (t == 1 && (u = e->unk1A) == t && e->unk22 == p->unk20 &&
                e->unk3E == D_8017EB94[p->unk0C + 4] &&
                e->unk02 == D_8017EB94[p->unk0C + 5] && e->unk06 == arg0) {
                e->unk46 = u;
                e->unk50 = D_8017EB94[p->unk0C + 3];
                e->unk52 = e->unk2C.h;
                e->unk54 = ((D_8017EB94[p->unk0C + 2] << 2) * g->unk3E) / 60;
                e->unk56 = ((D_8017EB94[p->unk0C + 2] << 2) * g->unk3E) / 60;
            }
        }
        p->unk0C += 6;
    } else {
        D_8018070C->unk03 = D_8017EB94[p->unk0C + 2];
        D_8018070C->unk0E = (*D_80180708 * D_8018070C->unk03) >> 7;
        for (i = 0; (u8)i < 0x18; i++) {
            f = &D_8017DB30[(u8)i];
            t = f->unk00;
            if (t == 1 && f->unk04 == (p->unk00 & 0xF) && f->unk22 == p->unk20 &&
                f->unk08 != t && f->unk06 == arg0) {
                p->unk03 = f->unk2C.b;
                r = func_8012FE88(arg0, func_8012FF58(0, f->unk0E) & 0xFF, 0);
                q = D_8017EBB4;
                q += (u8)i;
                q->unk00 = r;
                r = func_8012FE88(arg0, func_8012FF58(0, f->unk0E) & 0xFF, 1);
                q = D_8017EBB4;
                q += (u8)i;
                q->unk02 = r;
            }
        }
        p->unk0C += 3;
    }
}
