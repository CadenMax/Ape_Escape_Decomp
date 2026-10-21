#include "ctx.h"
#include "galaxymonkey.h"

typedef struct {
    s16 mode;                           // GalaxyPlayState.mode: 1 = how-to demo
} State;
extern State D_8013F442_playMode;
extern GalaxyTargets D_8013FC18_enemyTargets;

extern s32 GalaxyMonkey_ClaimGridCell_80138998(s32, s32);
extern u16 D_800AE9D0_rand1;
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void GalaxyMonkey_SpawnEnemyShot_80139508(s32 *, SVECTOR *, s32);
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern void Model_PoseBones_800157A0(GalaxyBody *, s32);
extern void Model_ProjectVerts_80016A80(GalaxyBody *);

void GalaxyMonkey_UpdateEnemy2_8013BE9C(GalaxyBody *it) {
    GalaxyAnimRange *a;
    s32 *t;
    s32 v, c;
    u32 s;
    u16 f;
    SVECTOR sv;
    VECTOR scale;

    f = it->animFrame + 1;
    a = (GalaxyAnimRange *)((it->anim << 2) + (u32)it->ranges);
    it->animFrame = f;

    if (a->end < f) {
        it->animFrame = a->start;
    }

    it->dir.vy = 0x1000;
    it->up.vz = -0x1000;
    it->dir.vx = 0;
    it->dir.vz = 0;
    it->up.vx = 0;
    it->up.vy = 0;

    if (D_8013F442_playMode.mode != 1) {
        if ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8 < 8) {
            s32 *p = D_8013FC18_enemyTargets.target[it->target];
            sv.vx = p[0] - it->posX;
            sv.vy = p[1] - it->posY;
            sv.vz = 0;
            VectorNormalSS(&sv, &sv);
            GalaxyMonkey_SpawnEnemyShot_80139508(&it->posX, &sv, 1);
        }

        if (GalaxyMonkey_ClaimGridCell_80138998(it->posX + it->moveX, it->posY + it->moveY)) {
            t = D_8013FC18_enemyTargets.target[it->target];
            it->posX += it->moveX;
            it->posY += it->moveY;
            it->moveX += (it->posX < t[0]) ? 1 : -1;
            it->moveY += (it->posY < t[1]) ? 1 : -1;
            v = it->moveX;
            c = v < -0x10 ? -0x10 : (v > 0x10 ? 0x10 : v);
            it->moveX = c;
            v = it->moveY;
            c = v < -0x10 ? -0x10 : (v > 0x10 ? 0x10 : v);
            it->moveY = c;
        } else {
            it->moveX = 0;
            it->moveY = 0;
        }
    }

    it->posZ = 0xA40;
    Matrix_FromDirYAxis_80014AA4(&it->dir, &it->up, it->boneMats, 0);

    if (D_8013F442_playMode.mode != 1) {
        s = 0x2000;
    } else {
        s = 0x1000;
    }

    scale.vx = s;
    scale.vy = s;
    scale.vz = s;
    ScaleMatrixL(it->boneMats, &scale);
    it->radius = (s * 3) >> 7;
    Model_PoseBones_800157A0(it, 1);
    Model_ProjectVerts_80016A80(it);
}
