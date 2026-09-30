#include "ctx.h"

typedef struct {
    SVECTOR unk00[15];
    SVECTOR unk78[15];
    SVECTOR unkF0[15];
    CVECTOR unk168;
} ParticleSet;

extern ParticleSet D_8013C600_ring;
extern s32 D_8013C76C_ringInited;
extern s16 D_800AF1A8;
extern MATRIX D_800AF180_aspectMatrix;
extern MATRIX D_800AE920;

extern void func_800A3820(void *, s32, s32);
extern s32 func_800303E0(s32);
extern void func_80030710(s32, MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_80031850(MATRIX *, MATRIX *, MATRIX *);
extern void func_80031960(SVECTOR *, VECTOR *, s32 *);

void Cutscene_InitRing_8013A4D0(CVECTOR *color, s16 w, s16 h) {
    SVECTOR inner;
    SVECTOR outer;
    VECTOR out;
    MATRIX rot;
    MATRIX step;
    s32 flag;
    s32 i;
    ParticleSet *p;

    func_800A3820(&inner, 0, 8);
    func_800A3820(&outer, 0, 8);
    p = &D_8013C600_ring;
    rot = D_800AF180_aspectMatrix;
    step = D_800AE920;
    p->unk168 = *color;
    inner.vx = (h * D_800AF1A8) >> 13;
    outer.vx = h + (func_800303E0(w * w + h * h) >> 1);
    func_80030710(0x111, &step);
    func_8002FB50(&step);
    for (i = 0; i < 15; i++) {
        func_80031850(&rot, &step, &rot);
        func_8002FB20(&rot);
        func_80031960(&inner, &out, &flag);
        p->unk78[i].vx = out.vx;
        p->unk78[i].vy = out.vy;
        p->unk78[i].vz = 0;
        func_80031960(&outer, &out, &flag);
        p->unkF0[i].vx = out.vx;
        p->unkF0[i].vy = out.vy;
        p->unkF0[i].vz = 0;
    }
    D_8013C76C_ringInited = 1;
}
