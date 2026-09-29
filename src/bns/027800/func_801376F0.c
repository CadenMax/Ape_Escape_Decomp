#include "ctx.h"

typedef struct {
    u8  pad_00[0x3C4];
    s16 unk_3C4;
    s16 unk_3C6;
    u8  pad_3C8[0x2C];
    u8  unk_3F4;
} Scratch;

typedef struct {
    u8 unk_00[0x4078];
} Obj4078;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    u8  unk_10[0x70];
    Obj4078 unk_80[1];
} Ctrl;

extern Ctrl D_800EC410;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0;

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void func_80030BF0(void *a, MATRIX *m);
extern void func_8002FF70(MATRIX *a, MATRIX *b, MATRIX *c);
extern void func_8001610C(void *a, MATRIX *m, MATRIX *n);
typedef struct { u8 pad[0xE]; u16 count; } Header;
typedef struct { Header *header; CVECTOR *colors; void *data; } Model;
extern void Model_EmitPrims_800180D8(void *a, void *b, MATRIX *c);

// Draws a lit model at `pos` with rotation `arg1`; arg3 scales its vertex
// colours through the GTE (0x1000 = full, the level select passes 0x200 to dim
// locked levels). func_8013759C and func_801376F0 differ only in the byte
// written to scratchpad 0x1F8003F4 (0 vs 1); its effect is unknown.
void func_801376F0(SVECTOR *pos, void *arg1, Model *arg2, s32 arg3) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    void *data = arg2->data;
    s32 count, i;
    CVECTOR *colors;
    CVECTOR *dst = (CVECTOR *)0x1F800000;

    sp->unk_3F4 = 1;
    sp->unk_3C6 = 0;
    sp->unk_3C4 = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    func_80030BF0(arg1, &m);
    func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
    func_8001610C(arg2, &m, &D_800E7DC0);
    count = arg2->header->count;
    colors = arg2->colors;
    for (i = 0; i < count; i++) {
        gte_ldirv(arg3, 0, 0);
        gte_ldrgb(&colors[i]);
        gte_cc();
        gte_strgb(&dst[i]);
    }
    Model_EmitPrims_800180D8(&D_800EC410.unk_80[D_800EC410.unk_0C], data, &D_800E7DC0);
}
