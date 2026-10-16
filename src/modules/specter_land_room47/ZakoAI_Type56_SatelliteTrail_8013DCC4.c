#include "ctx.h"
#include "amusec1boss.h"

extern MATRIX D_800F48D0_poseMat7;
extern u32 D_801409FC_effectScripts;

extern void ApplyMatrixSV(MATRIX *m, void *arg1, SVECTOR *out);
extern void Effect_SpawnFrom_8006974C(s32 id, SVECTOR *pos, void *arg2, s32 arg3);

void ZakoAI_Type56_SatelliteTrail_8013DCC4(Type56Satellite *sat) {
    SVECTOR pos;

    ApplyMatrixSV(&D_800F48D0_poseMat7, sat->verts + 0x2F0, &pos);
    pos.vx += D_800F48D0_poseMat7.t[0];
    pos.vy += D_800F48D0_poseMat7.t[1];
    pos.vz += D_800F48D0_poseMat7.t[2];
    Effect_SpawnFrom_8006974C(0xCA, &pos, &D_801409FC_effectScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, &pos, &D_801409FC_effectScripts, 0);
}
