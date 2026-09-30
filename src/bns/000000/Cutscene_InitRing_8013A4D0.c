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
extern MATRIX D_800AF180;
extern MATRIX D_800AE920;

extern void func_800A3820(void *, s32, s32);
extern s32 func_800303E0(s32);
extern void func_80030710(s32, MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_8002FB20(MATRIX *);
extern void func_80031850(MATRIX *, MATRIX *, MATRIX *);
extern void func_80031960(SVECTOR *, VECTOR *, s32 *);

void Cutscene_InitRing_8013A4D0(CVECTOR *arg0, s16 arg1, s16 arg2) {
    SVECTOR sp10;
    SVECTOR sp18;
    VECTOR sp20;
    MATRIX sp30;
    MATRIX sp50;
    s32 sp70;
    s32 i;
    ParticleSet *p;

    func_800A3820(&sp10, 0, 8);
    func_800A3820(&sp18, 0, 8);
    p = &D_8013C600_ring;
    sp30 = D_800AF180;
    sp50 = D_800AE920;
    p->unk168 = *arg0;
    sp10.vx = (arg2 * D_800AF1A8) >> 13;
    sp18.vx = arg2 + (func_800303E0(arg1 * arg1 + arg2 * arg2) >> 1);
    func_80030710(0x111, &sp50);
    func_8002FB50(&sp50);
    for (i = 0; i < 15; i++) {
        func_80031850(&sp30, &sp50, &sp30);
        func_8002FB20(&sp30);
        func_80031960(&sp10, &sp20, &sp70);
        p->unk78[i].vx = sp20.vx;
        p->unk78[i].vy = sp20.vy;
        p->unk78[i].vz = 0;
        func_80031960(&sp18, &sp20, &sp70);
        p->unkF0[i].vx = sp20.vx;
        p->unkF0[i].vy = sp20.vy;
        p->unkF0[i].vz = 0;
    }
    D_8013C76C_ringInited = 1;
}
