#include "ctx.h"
#include "cutscene.h"

extern CutRing D_8013C600_ring;
extern s32 D_8013C76C_ringInited;
extern s16 D_800AF1A8_invAspectScaleY;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800AE920_identityMatrix;

extern void memset(void *, s32, s32);
extern s32 SquareRoot0(s32);
extern void RotMatrixZ(s32, MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
extern void RotTrans(SVECTOR *, VECTOR *, s32 *);

void Cutscene_InitRing_8013A4D0(CVECTOR *color, s16 w, s16 h) {
    SVECTOR inner;
    SVECTOR outer;
    VECTOR out;
    MATRIX rot;
    MATRIX step;
    s32 flag;
    s32 i;
    CutRing *p;

    memset(&inner, 0, 8);
    memset(&outer, 0, 8);
    p = &D_8013C600_ring;
    rot = D_800AF180_aspectMatrix;
    step = D_800AE920_identityMatrix;
    *(CVECTOR *)&p->rgbc = *color;
    inner.vx = (h * D_800AF1A8_invAspectScaleY) >> 13;
    outer.vx = h + (SquareRoot0(w * w + h * h) >> 1);
    RotMatrixZ(0x111, &step);
    SetTransMatrix(&step);

    for (i = 0; i < 15; i++) {
        MulMatrix0(&rot, &step, &rot);
        SetRotMatrix(&rot);
        RotTrans(&inner, &out, &flag);
        p->b[i].v.vx = out.vx;
        p->b[i].v.vy = out.vy;
        p->b[i].v.vz = 0;
        RotTrans(&outer, &out, &flag);
        p->c[i].v.vx = out.vx;
        p->c[i].v.vy = out.vy;
        p->c[i].v.vz = 0;
    }

    D_8013C76C_ringInited = 1;
}
