#include "ctx.h"

/* H (control reg 26) read into a general register -- local, gte_extra.h style */
#define gte_ReadGeomScreen_r( r0 ) __asm__ volatile ( \
        "cfc2   %0, $26"                              \
        : "=r"( r0 ) )

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    void *prim;
    u32 *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    u8 pad0[8];
    u16 count;
    u16 padA;
    u32 colors[1];
} ModelHdr;

typedef struct {
    ModelHdr *hdr;
    s32 unk4;
    s32 unk8;
} Model;

typedef struct {
    u32 cols[0xF0];
    u16 unk3C0;
    u16 unk3C2;
    u16 unk3C4;
    u16 unk3C6;
    s32 unk3C8;
    s8 pad3CC[0x3F4 - 0x3CC];
    u8 unk3F4;
} Scratch;

typedef struct {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[2];
    u16 unk28;
} UnkEC060;

extern Gfx D_800EC410;
extern UnkEC060 D_800EC060;
extern s32 D_800E7DC0;

extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void func_800161E0(Model *, MATRIX *, void *);
extern void func_800302F0(MATRIX *, MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_80016D80(Model *);
extern void func_8001CE74(void *, void *, Model *);
extern void Model_EmitPrims_800180D8(void *, s32, void *);

void func_800207D4(Model *m, SVECTOR *pos, SVECTOR *rot, VECTOR *scale) {
    MATRIX mt;
    Scratch *s;
    s32 p;
    s32 h;
    s32 i;
    u32 *src;

    p = m->unk8;
    Matrix_Identity_8004639C(&mt);
    mt.t[0] = pos->vx - 0xC0;
    mt.t[1] = pos->vy - 0x80;
    mt.t[2] = pos->vz;
    func_8002FCE0(rot, &mt);
    func_80030E80(&mt, scale);
    s = (Scratch *)0x1F800000;
    gte_ReadGeomScreen_r(h);
    gte_SetGeomScreen(0x148);
    func_800161E0(m, &mt, &D_800E7DC0);
    gte_SetGeomScreen(h);
    switch (s->unk3C8) {
    case 0:
        src = m->hdr->colors;
        for (i = 0; i < m->hdr->count; i++) {
            s->cols[i] = src[i];
        }
        break;
    case 1:
        src = m->hdr->colors;
        for (i = 0; i < m->hdr->count; i++) {
            s->cols[i] = (src[i] & 0xFCFCFC) >> 2;
        }
        break;
    case 2:
        func_800302F0(&mt, &mt);
        func_8002FB20(&mt);
        func_80016D80(m);
        s->unk3F4 = 1;
        func_8001CE74(D_800EC410.buf[D_800EC410.index].pad, &D_800E7DC0, m);
        return;
    }
    s->unk3C6 = 0;
    s->unk3C4 = 0;
    s->unk3F4 = 7;
    s->unk3C0 = D_800EC060.unk24;
    s->unk3C2 = D_800EC060.unk28;
    Model_EmitPrims_800180D8(D_800EC410.buf[D_800EC410.index].pad, p, &D_800E7DC0);
}
