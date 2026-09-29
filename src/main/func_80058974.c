#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u8 pad14[2];
    u8 unk16;
    u8 pad17[9];
} Entry;

typedef struct {
    s32 unk0;
    Entry *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[3];
    u8 unk15;
} Unk7890;

typedef struct {
    u8 pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x8C - 0x30];
    u16 unk8C;
    u8 pad8E[2];
    SVECTOR *unk90;
    u8 pad94[6];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 padA0[2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    u8 padA8[4];
    s16 unkAC;
    u8 padAE[0xE0 - 0xAE];
    u32 unkE0;
} Unk6A20;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u32 code;
    s32 xy0;
    s32 xy1;
} Line;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    Line *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;
extern Unk7890 D_800E7890_zakoCtl;
extern Unk6A20 D_800E6A20_zako[];
extern u8 D_800E7980_viewMatrix[];
extern char D_800A53D8[];
extern char D_800A53E0[];
extern char D_800A53E4[];
extern char D_800A53E8[];

extern void func_8008C4A0(s32, s32);
extern void func_8008CCDC(void *, ...);
extern void func_8002FB20(void *);
extern void func_8002FB50(void *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80031350(SVECTOR *, s32 *, s32 *, s32 *);

void func_80058974(void) {
    SVECTOR v0;
    SVECTOR v1;
    s32 xy0[1];
    s32 flag;
    s32 xy1[1];
    s32 i;
    Entry *e;
    Entry *ent;
    s32 y;
    Line *p;
    DrawBuf *b;
    Unk6A20 *m;
    s16 a;
    s16 bb;
    s16 c;
    s16 r;
    s16 ang;
    u32 code;
    s32 k;
    s32 t;
    u32 col;
    s32 z;
    s32 rr;
    SVECTOR *pts;

    if (D_800E7890_zakoCtl.unk15 == 0) {
        return;
    }
    ent = D_800E7890_zakoCtl.unk4;
    for (i = 0; i < D_800E7890_zakoCtl.unkC; i++) {
        y = i * 10 + 100;
        e = &ent[i];
        func_8008C4A0(0x10, y);
        func_8008CCDC(D_800A53D8, i);
        func_8008C4A0(0x3C, y);
        if (e->unk16 == 1) {
            func_8008CCDC(D_800A53E0);
        } else {
            func_8008CCDC(D_800A53E4);
        }
        func_8008C4A0(0x4C, y);
        func_8008CCDC(D_800A53E8, e->unk10);
        func_8008C4A0(0x64, y);
        func_8008CCDC(D_800A53E8, e->unk12);
        t = i; k = i;
    }
    func_8002FB20(D_800E7980_viewMatrix);
    func_8002FB50(D_800E7980_viewMatrix);
    p = D_800EC410.prim;
    b = &D_800EC410.buf[D_800EC410.bufIdx];
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++) {
        m = &D_800E6A20_zako[i];
        if (!((m->unkE0 >> 4) & 1)) {
            continue;
        }
        a = m->unk9A;
        bb = m->unk9C;
        c = m->unk9E;
        if (D_800E7890_zakoCtl.unk15 == 1) {
            col = 0x5028F0;
            r = m->unkA4;
        } else {
            r = m->unkA6;
            col = 0x50F028;
        }
        ang = 0;
        v0.vx = a + r;
        v0.vy = bb;
        v0.vz = c;
        for (k = 0; k < 19; k++) {
            ang = (ang + 0xE3) % 0x1000;
            v1.vx = a + func_8002FC40(ang) * r / 4096;
            v1.vy = bb;
            v1.vz = c + func_8002FB70(ang) * r / 4096;
            z = (func_80031350(&v0, xy0, &flag, &flag) + func_80031350(&v1, xy1, &flag, &flag)) / 2;
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = col | 0x41000000;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                b->ot[1].addr = (u32)p;
                p++;
                v0.vx = v1.vx;
                v0.vy = v1.vy;
                v0.vz = v1.vz;
            }
        }
        v0.vx = m->unk24;
        v0.vy = m->unk28;
        v0.vz = m->unk2C;
        t = m->unkA2 / 2 - 0x1000;
        ang = (m->unkAC - t) % 0x1000;
        for (k = 0; k < 2; k++) {
            v1.vx = v0.vx + func_8002FC40(ang) * r / 8192;
            v1.vy = v0.vy;
            v1.vz = v0.vz + func_8002FB70(ang) * r / 8192;
            z = (func_80031350(&v0, xy0, &flag, &flag) + func_80031350(&v1, xy1, &flag, &flag)) / 2;
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = 0x4150E6F0;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                b->ot[1].addr = (u32)p;
                p++;
                ang = (ang + (0x1000 + D_800E6A20_zako[i].unkA2)) % 0x1000;
            }
        }
        if (m->unk8C == 0) {
            continue;
        }
        {
        s32 first;
        pts = m->unk90;
        v0.vx = pts[0].vx;
        v0.vy = pts[0].vy;
        v0.vz = pts[0].vz;
        func_80031350(&v0, xy0, &flag, &flag);
        first = xy0[0];
        for (k = 1; k < D_800E6A20_zako[i].unk8C; k++) {
            v1.vx = pts[k].vx;
            v1.vy = pts[k].vy;
            v1.vz = pts[k].vz;
            z = func_80031350(&v1, xy1, &flag, &flag);
            if (z > 0 && z < 0x1000) {
                p->len = 3;
                p->code = 0x41F09E5A;
                p->xy0 = xy0[0];
                p->xy1 = xy1[0];
                p->addr = b->ot[1].addr;
                *(s32 *)(s32)xy0 = xy1[0];
                b->ot[1].addr = (u32)p;
                p++;
                v0 = v1;
            }
        }
        p->len = 3;
        p->code = 0x41A0502D;
        p->xy0 = xy0[0];
        p->xy1 = first;
        p->addr = b->ot[1].addr;
        b->ot[1].addr = (u32)p;
        p++;
        }
    }
    D_800EC410.prim = p;
}
