#include "ctx.h"
#include "boxer.h"
#include "libgte.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
SVECTOR D_8012CE4C_targetBodyPointOffsets[] = {
    { 0, 8, 64, 0 }, { 0, 0, 16, 0 }, { 4096, 0, 0, 0 }, { 4096, 0, 0, 0 }, { 4096, 0, 0, 0 }, { 0 },
    { 32, 0, 0, 0 }, { 32, 32, 32, 32 }, { 64, 0, 0, 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
};
SVECTOR D_8012CE34_bodyPointOffsets[] = { { 0, -2, 29, 0 }, { 0, 0, 64, 0 }, { 0, -8, 0, 0 } };

void Boxing_UpdateBodyPoints_8010B960(Boxer *p) {
    // never used: reserves its bytes of the frame, which the other locals' stack offsets need; needed for the byte match
    SVECTOR unused[2];

    p->bone2Point[1] = p->bone2Point[0];
    p->glove[0][1] = p->glove[0][0];
    p->glove[1][1] = p->glove[1][0];

    if (p->id >= 0x14) {
        ApplyMatrixSV(&p->bones[2], &D_8012CE4C_targetBodyPointOffsets[0], &p->bone2Point[0]);
        p->glove[0][0].vx = p->glove[0][0].vy = p->glove[0][0].vz = 0;
        p->glove[1][0].vx = p->glove[1][0].vy = p->glove[1][0].vz = 0;
        p->bone2Point[0].vx += p->bones[2].t[0];
        p->bone2Point[0].vy += p->bones[2].t[1];
        p->bone2Point[0].vz += p->bones[2].t[2];
        ApplyMatrixSV(&p->bones[0], &D_8012CE4C_targetBodyPointOffsets[1], &p->feet[0]);
        p->feet[0].vx += p->bones[0].t[0];
        p->feet[0].vz += p->bones[0].t[2];
        p->feet[1] = p->feet[0];
    } else {
        ApplyMatrixSV(&p->bones[2], &D_8012CE34_bodyPointOffsets[0], &p->bone2Point[0]);
        p->bone2Point[0].vx += p->bones[2].t[0];
        p->bone2Point[0].vy += p->bones[2].t[1];
        p->bone2Point[0].vz += p->bones[2].t[2];
        ApplyMatrixSV(&p->bones[5], &D_8012CE34_bodyPointOffsets[1], &p->glove[0][0]);
        p->glove[0][0].vx += p->bones[5].t[0];
        p->glove[0][0].vy += p->bones[5].t[1];
        p->glove[0][0].vz += p->bones[5].t[2];
        ApplyMatrixSV(&p->bones[6], &D_8012CE34_bodyPointOffsets[1], &p->glove[1][0]);
        p->glove[1][0].vx += p->bones[6].t[0];
        p->glove[1][0].vy += p->bones[6].t[1];
        p->glove[1][0].vz += p->bones[6].t[2];
        ApplyMatrixSV(&p->bones[11], &D_8012CE34_bodyPointOffsets[2], &p->feet[0]);
        p->feet[0].vx += p->bones[11].t[0];
        p->feet[0].vz += p->bones[11].t[2];
        ApplyMatrixSV(&p->bones[12], &D_8012CE34_bodyPointOffsets[2], &p->feet[1]);
        p->feet[1].vx += p->bones[12].t[0];
        p->feet[1].vz += p->bones[12].t[2];
    }

    p->rootPos.vx = p->bones[0].t[0];
    p->rootPos.vy = p->bones[0].t[1];
    p->rootPos.vz = p->bones[0].t[2];
}
