#include "ctx.h"

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 pad01[2];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 pad04[8];
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8 pad10[0x10];
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 pad21[6];
    /* 0x27 */ u8 unk27;
    /* 0x28 */ u8 pad28[0xF8];
} StructP;

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u8 pad0A[4];
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ u8 pad0F[0xB];
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u8 pad1C[6];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u8 pad24[8];
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 pad2D[0x11];
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u8 pad40[8];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ u16 unk4C;
    /* 0x4E */ u8 pad4E[0xA];
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ s16 unk5E;
    /* 0x60 */ u8 pad60[6];
} StructE;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u8 pad04[0xC];
} StructQ;

typedef struct {
    /* 0x00 */ u8 pad00[0x3E];
    /* 0x3E */ u16 unk3E;
} StructG;

typedef struct {
    /* 0x00 */ u8 pad00[4];
    /* 0x04 */ u8 unk04;
} StructH;

extern StructP D_800F5B80[];
extern StructE D_800E08B0[];
extern u8 *D_800E1914;
extern StructG D_800F7680;
extern StructH *D_800B4EA0;
extern StructQ *D_800E1934;

extern s32 func_8009E864(s32, s32);
extern u16 func_8009E794(s32, s32, s32);

void func_8009F648(u8 arg0) {
    StructP *p;
    StructE *e;
    StructE *f;
    StructQ *q;
    StructG *g;
    s32 i;
    u16 t;
    u16 u;
    s16 r;

    p = D_800F5B80;
    p += arg0;
    g = &D_800F7680;
    if (p->unk27 != 0) {
        for (i = 0; (u16)i < 0x18; i++) {
            e = &D_800E08B0[(u16)i];
            t = e->unk00;
            if (t == 1 && (u = e->unk1A) == t && e->unk22 == p->unk20 &&
                e->unk3E == D_800E1914[p->unk0C + 4] &&
                e->unk02 == D_800E1914[p->unk0C + 5] && e->unk06 == arg0) {
                e->unk48 = u;
                e->unk58 = D_800E1914[p->unk0C + 3];
                e->unk5A = e->unk4C;
                e->unk5C = ((D_800E1914[p->unk0C + 2] << 2) * g->unk3E) / 60;
                e->unk5E = ((D_800E1914[p->unk0C + 2] << 2) * g->unk3E) / 60;
            }
        }
        p->unk0C += 6;
    } else {
        D_800B4EA0->unk04 = D_800E1914[p->unk0C + 2];
        for (i = 0; (u16)i < 0x18; i++) {
            f = &D_800E08B0[(u16)i];
            if (f->unk04 == (p->unk00 & 0xF) && f->unk22 == p->unk20 &&
                f->unk06 == arg0 && f->unk08 != 1 && f->unk00 == 1) {
                f->unk4C = D_800E1914[p->unk0C + 2];
                p->unk03 = f->unk2C;
                r = func_8009E794(arg0, func_8009E864(0, f->unk0E) & 0xFF, 0);
                q = D_800E1934;
                q += (u16)i;
                q->unk00 = r;
                r = func_8009E794(arg0, func_8009E864(0, f->unk0E) & 0xFF, 1);
                q = D_800E1934;
                q += (u16)i;
                q->unk02 = r;
            }
        }
        p->unk0C += 3;
    }
}
