#include "ctx.h"

typedef struct {
    u16 start;
    s16 end;
} AnimRange;

typedef struct {
    u8 pad0[0x14];
    MATRIX *mtx;
    u8 pad18[0x24 - 0x18];
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    u8 pad38[0x44 - 0x38];
    u16 unk44;
    s16 pad46;
    s16 unk48;
    u8 pad4A[0x4E - 0x4A];
    u16 unk4E;
    u8 pad50[0x5C - 0x50];
    u16 frame;
    u16 anim;
    SVECTOR rot;
    SVECTOR trans;
    AnimRange *ranges;
} Item;

typedef struct {
    s16 unk0;
} State;
extern State D_8013F442_mode;
extern s32 *D_8013FC18_enemyTargets[];

extern s32 GalaxyMonkey_ClaimGridCell_80138998(s32, s32);
extern u16 D_800AE9D0_rand1;
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void GalaxyMonkey_SpawnEnemyShot_80139508(s32 *, SVECTOR *, s32);
extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void func_800305D0(MATRIX *, VECTOR *);
extern void Model_PoseBones_800157A0(Item *, s32);
extern void Model_ProjectVerts_80016A80(Item *);

void GalaxyMonkey_UpdateEnemy2_8013BE9C(Item *it) {
    AnimRange *a;
    s32 *t;
    s32 v, c;
    u32 s;
    u16 f;
    SVECTOR sv;
    VECTOR scale;

    f = it->frame + 1;
    a = (AnimRange *)((it->anim << 2) + (u32)it->ranges);
    it->frame = f;
    if (a->end < f) {
        it->frame = a->start;
    }
    it->rot.vy = 0x1000;
    it->trans.vz = -0x1000;
    it->rot.vx = 0;
    it->rot.vz = 0;
    it->trans.vx = 0;
    it->trans.vy = 0;
    if (D_8013F442_mode.unk0 != 1) {
        if ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8 < 8) {
            s32 *p = D_8013FC18_enemyTargets[it->unk4E];
            sv.vx = p[0] - it->x;
            sv.vy = p[1] - it->y;
            sv.vz = 0;
            func_80030200(&sv, &sv);
            GalaxyMonkey_SpawnEnemyShot_80139508(&it->x, &sv, 1);
        }
        if (GalaxyMonkey_ClaimGridCell_80138998(it->x + it->vx, it->y + it->vy)) {
            t = D_8013FC18_enemyTargets[it->unk4E];
            it->x += it->vx;
            it->y += it->vy;
            it->vx += (it->x < t[0]) ? 1 : -1;
            it->vy += (it->y < t[1]) ? 1 : -1;
            v = it->vx;
            c = v < -0x10 ? -0x10 : (v > 0x10 ? 0x10 : v);
            it->vx = c;
            v = it->vy;
            c = v < -0x10 ? -0x10 : (v > 0x10 ? 0x10 : v);
            it->vy = c;
        } else {
            it->vx = 0;
            it->vy = 0;
        }
    }
    it->z = 0xA40;
    Matrix_FromDirUp_80014AA4(&it->rot, &it->trans, it->mtx, 0);
    if (D_8013F442_mode.unk0 != 1) {
        s = 0x2000;
    } else {
        s = 0x1000;
    }
    scale.vx = s;
    scale.vy = s;
    scale.vz = s;
    func_800305D0(it->mtx, &scale);
    it->unk44 = (s * 3) >> 7;
    Model_PoseBones_800157A0(it, 1);
    Model_ProjectVerts_80016A80(it);
}
