#include "ctx.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

typedef struct Obj {
    Vec8 pos;
    u8 pad8[0x18];
    MATRIX m;
    u8 pad40[0xE];
    u8 unk4E;
    u8 pad4F[5];
} Obj;

extern Obj *Effect_AllocRing_8006FEDC(void);
extern void Matrix_FromDir_8001486C(Vec8 *, MATRIX *);
extern MATRIX D_800B1C90;

// Copies template arg1 n times into the 16-slot D_800BAFC0_rings effect ring (Effect_AllocRing_8006FEDC) at pos arg0, rotated by arg5 (identity D_800B1C90 if 0), with start delays base + i*step in +0x4E. Those entries can register type-0x10 collision shapes (Effect_UpdateRings_8006FF48).
void Effect_SpawnRingsStep_80070190(Vec8 *arg0, Obj *arg1, s32 n, s32 base, s32 step, Vec8 *rot) {
    MATRIX local;
    MATRIX *m;
    Obj *p;

    if (rot != 0) {
        m = &local;
        Matrix_FromDir_8001486C(rot, m);
    } else {
        m = &D_800B1C90;
    }
    while (n > 0) {
        s32 t;
        p = Effect_AllocRing_8006FEDC();
        *p = *arg1;
        t = n - 1;
        p->pos = *arg0;
        p->unk4E = base + t * step;
        p->m = *m;
        n = t;
    }
}
