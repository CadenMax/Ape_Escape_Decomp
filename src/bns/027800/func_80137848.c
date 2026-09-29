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
extern void func_800161E0(void *a, MATRIX *m, MATRIX *n);
extern void func_80016D80(void *a);
extern void func_8001CE74(void *a, MATRIX *m, void *c);

/* Like func_801376F0 but draws through a different main-EXE path
 * (func_800161E0 / func_8001CE74); used for the spinning centre model. */
void func_80137848(SVECTOR *pos, void *arg1, void *arg2) {
    MATRIX m;
    Scratch *sp = (Scratch *)0x1F800000;

    sp->unk_3F4 = 1;
    sp->unk_3C6 = 0;
    sp->unk_3C4 = 0;
    Matrix_Identity_8004639C(&m);
    m.t[2] = pos->vz;
    m.t[0] = pos->vx;
    m.t[1] = pos->vy;
    func_80030BF0(arg1, &m);
    func_8002FF70(&D_800E7980_viewMatrix, &m, &m);
    func_800161E0(arg2, &m, &D_800E7DC0);
    func_80016D80(arg2);
    func_8001CE74(&D_800EC410.unk_80[D_800EC410.unk_0C], &D_800E7DC0, arg2);
}
