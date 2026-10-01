#include "ctx.h"
#include "boxer.h"

extern SVECTOR D_800BCEAC_headHitDir;
extern SVECTOR *func_8011CB08(MATRIX *, SVECTOR *, SVECTOR *); // ApplyMatrixSV
extern s32 func_8011C668(SVECTOR *, SVECTOR *); // VectorNormalSS

SVECTOR *Boxing_ApplyHeadHit_80108280(Boxer *obj, MATRIX *mat, SVECTOR *v, s16 scale) {
    MATRIX m;
    SVECTOR t;
    s16 *src;
    SVECTOR *p;

    src = obj->bones[2].m[0];
    m.m[0][0] = src[0];
    m.m[1][0] = src[1];
    m.m[2][0] = src[2];
    m.m[0][1] = src[3];
    m.m[1][1] = src[4];
    m.m[2][1] = src[5];
    m.m[0][2] = src[6];
    m.m[1][2] = src[7];
    m.m[2][2] = src[8];
    func_8011CB08(&m, v, &D_800BCEAC_headHitDir);
    if (D_800BCEAC_headHitDir.vx == 0 && D_800BCEAC_headHitDir.vy == 0 && D_800BCEAC_headHitDir.vz == 0) {
        D_800BCEAC_headHitDir.vy = 1;
    }
    func_8011C668(&D_800BCEAC_headHitDir, &D_800BCEAC_headHitDir);
    t.vx = (D_800BCEAC_headHitDir.vx * scale) / 4096;
    t.vy = (D_800BCEAC_headHitDir.vy * scale) / 4096;
    t.vz = (D_800BCEAC_headHitDir.vz * scale) / 4096;
    obj->headSwayVelX = t.vx;
    obj->headSwayVelY = t.vy;
    obj->headSwayVelZ = t.vz;
    func_8011CB08(mat, v, &D_800BCEAC_headHitDir);
    if (D_800BCEAC_headHitDir.vx == 0 && D_800BCEAC_headHitDir.vy == 0 && D_800BCEAC_headHitDir.vz == 0) {
        D_800BCEAC_headHitDir.vy = 1;
    }
    func_8011C668(&D_800BCEAC_headHitDir, &D_800BCEAC_headHitDir);
    p = &D_800BCEAC_headHitDir;
    D_800BCEAC_headHitDir.vx = D_800BCEAC_headHitDir.vx >> 1;
    D_800BCEAC_headHitDir.vy = D_800BCEAC_headHitDir.vy >> 1;
    D_800BCEAC_headHitDir.vz = D_800BCEAC_headHitDir.vz >> 1;
    return p;
}
