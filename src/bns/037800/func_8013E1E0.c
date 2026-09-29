#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    u8 active;
    u8 tick;
    s16 limit;
    s16 x, y, z;
    s16 pad0A;
    s16 vx;
    u16 vy;
    s16 vz;
    s16 pad12;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad22;
} Chip;

typedef struct {
    s32 unk0;
    s32 otz;
    u32 sxy[4];
    MATRIX base;
    MATRIX out;
} Scratch;

extern GfxCtx D_800EC410;
extern MATRIX D_800E7980_viewMatrix;
extern Chip D_80142860[];
extern SVECTOR D_801426D8[];
extern SVECTOR D_801426F0;
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8013E1E0(void) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;
    Chip *p;
    PolyFT4 *prim;
    Tag *ot;
    s32 i;
    s32 sy;
    s32 xy;

    prim = (PolyFT4 *)D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    sp->base = D_800E7980_viewMatrix;
    for (i = 0, p = D_80142860; i < 64; i++, p++) {
        p->tick++;
        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        p->vy++;
        if (p->vy >= 0xC && p->vy < 0x10) {
            p->vy = 0xC;
        }
        if (p->y > p->limit) {
            p->active = 0;
            continue;
        }
        p->rot.vx = (p->rot.vx + p->drx) & 0xFFF;
        p->rot.vy = (p->rot.vy + p->dry) & 0xFFF;
        p->rot.vz = (p->rot.vz + p->drz) & 0xFFF;
        func_8002FCE0(&p->rot, &m);
        m.t[0] = p->x;
        m.t[1] = p->y;
        m.t[2] = p->z;
        func_8002FF70(&sp->base, &m, &sp->out);
        func_8002FB20(&sp->out);
        func_8002FB50(&sp->out);
        gte_ldv3c(D_801426D8);
        gte_rtpt();
        gte_stsxy3c(&sp->sxy[0]);
        gte_stszotz(&sp->otz);
        if ((u32)(sp->otz - 1) >= 0xFFF) {
            continue;
        }
        xy = sp->sxy[0];
        if ((u32)((s16)xy + 0x20) >= 0x1C1) {
            continue;
        }
        sy = xy >> 16;
        if (sy < -0x20) {
            continue;
        }
        if (sy > 0x120) {
            continue;
        }
        gte_ldv0(&D_801426F0);
        gte_rtps();
        gte_stsxy(&sp->sxy[3]);
        prim->tag.len = 9;
        prim->c0 = 0x2D000000;
        prim->xy0 = sp->sxy[0];
        prim->xy1 = sp->sxy[1];
        prim->xy2 = sp->sxy[2];
        prim->xy3 = sp->sxy[3];
        prim->uv0 = 0x7DEDC0E0;
        prim->uv1 = 0x1BC0F7;
        prim->uv2 = 0xE7E0;
        prim->uv3 = 0xE7F7;
        prim->tag.addr = ot[sp->otz].addr;
        ot[sp->otz].addr = (u32)prim;
        prim++;
    }
    D_800EC410.prim = (u8 *)prim;
}
