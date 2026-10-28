#include "ctx.h"
#include "boxer.h"
#include "libgte.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
SVECTOR D_80135DB0_headHitDir = { 0 };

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
    ApplyMatrixSV(&m, v, &D_80135DB0_headHitDir);

    if (D_80135DB0_headHitDir.vx == 0 && D_80135DB0_headHitDir.vy == 0 && D_80135DB0_headHitDir.vz == 0) {
        D_80135DB0_headHitDir.vy = 1;
    }

    VectorNormalSS(&D_80135DB0_headHitDir, &D_80135DB0_headHitDir);
    t.vx = (D_80135DB0_headHitDir.vx * scale) / 4096;
    t.vy = (D_80135DB0_headHitDir.vy * scale) / 4096;
    t.vz = (D_80135DB0_headHitDir.vz * scale) / 4096;
    obj->headSwayVelX = t.vx;
    obj->headSwayVelY = t.vy;
    obj->headSwayVelZ = t.vz;
    ApplyMatrixSV(mat, v, &D_80135DB0_headHitDir);

    if (D_80135DB0_headHitDir.vx == 0 && D_80135DB0_headHitDir.vy == 0 && D_80135DB0_headHitDir.vz == 0) {
        D_80135DB0_headHitDir.vy = 1;
    }

    VectorNormalSS(&D_80135DB0_headHitDir, &D_80135DB0_headHitDir);
    p = &D_80135DB0_headHitDir;
    D_80135DB0_headHitDir.vx = D_80135DB0_headHitDir.vx >> 1;
    D_80135DB0_headHitDir.vy = D_80135DB0_headHitDir.vy >> 1;
    D_80135DB0_headHitDir.vz = D_80135DB0_headHitDir.vz >> 1;
    return p;
}
