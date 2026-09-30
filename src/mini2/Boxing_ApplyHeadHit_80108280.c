#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x3A];
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 pad40[0x54];
    s16 m[9];
} Obj;

extern SVECTOR D_800BCEAC;
extern SVECTOR *func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *); /* ApplyMatrixSV */
extern s32 func_8011C668(SVECTOR *, SVECTOR *); /* VectorNormalSS */

SVECTOR *Boxing_ApplyHeadHit_80108280(Obj *obj, MATRIX *mat, SVECTOR *v, s16 scale) {
    MATRIX m;
    SVECTOR t;
    s16 *src;
    SVECTOR *p;

    src = obj->m;
    m.m[0][0] = src[0];
    m.m[1][0] = src[1];
    m.m[2][0] = src[2];
    m.m[0][1] = src[3];
    m.m[1][1] = src[4];
    m.m[2][1] = src[5];
    m.m[0][2] = src[6];
    m.m[1][2] = src[7];
    m.m[2][2] = src[8];
    func_8011CB08(&m, v, &D_800BCEAC);
    if (D_800BCEAC.vx == 0 && D_800BCEAC.vy == 0 && D_800BCEAC.vz == 0) {
        D_800BCEAC.vy = 1;
    }
    func_8011C668(&D_800BCEAC, &D_800BCEAC);
    t.vx = (D_800BCEAC.vx * scale) / 4096;
    t.vy = (D_800BCEAC.vy * scale) / 4096;
    t.vz = (D_800BCEAC.vz * scale) / 4096;
    obj->unk3A = t.vx;
    obj->unk3C = t.vy;
    obj->unk3E = t.vz;
    func_8011CB08(mat, v, &D_800BCEAC);
    if (D_800BCEAC.vx == 0 && D_800BCEAC.vy == 0 && D_800BCEAC.vz == 0) {
        D_800BCEAC.vy = 1;
    }
    func_8011C668(&D_800BCEAC, &D_800BCEAC);
    p = &D_800BCEAC;
    D_800BCEAC.vx = D_800BCEAC.vx >> 1;
    D_800BCEAC.vy = D_800BCEAC.vy >> 1;
    D_800BCEAC.vz = D_800BCEAC.vz >> 1;
    return p;
}
