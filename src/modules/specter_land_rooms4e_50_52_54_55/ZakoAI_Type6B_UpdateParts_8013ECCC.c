#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Thing {
    u8 pad00[0x14]; // 0x00
    s32 boneMats;                       // 0x14 object header boneMats; passed with &rx to RotMatrixYXZ before Model_PoseBones_800157A0
    u8 pad18[0x0C]; // 0x18
    s32 x; // 0x24
    s32 y; // 0x28
    s32 z; // 0x2C
    u8 pad30[0x40]; // 0x30
    s16 vx; // 0x70
    s16 vy; // 0x72
    s16 vz; // 0x74
    s16 spinX;                          // added to rx each frame (mod 4096)
    s16 spinY;                          // added to ry each frame
    s16 spinZ;                          // added to rz each frame
    s16 rx; // 0x7C
    s16 ry; // 0x7E
    s16 rz; // 0x80
    s16 flag; // 0x82
} Thing;

extern Game D_800EC410_game;
extern Thing D_80144688_type6BParts[];
extern s32 D_800E7DC0_projVerts;

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void RotMatrixYXZ(s16 *, s32);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Thing *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6B_UpdateParts_8013ECCC(Zako *z) {
    SVECTOR pos;
    Thing *base;
    s32 i;

    base = D_80144688_type6BParts;

    for (i = 0; i < 7; i++) {
        Thing *p = &base[i];

        if (p->flag == 0) {
            continue;
        }

        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        p->vy += 7;
        pos.vx = p->x;
        pos.vy = p->y;
        pos.vz = p->z;

        if (z->homeY < p->y) {
            p->flag = 0;
            pos.vy = z->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &pos);
            Obj_PlaySE_80055424(z, 0x6E);
            continue;
        }

        p->rx = (p->rx + p->spinX) % 4096;
        p->ry = (p->ry + p->spinY) % 4096;
        p->rz = (p->rz + p->spinZ) % 4096;

        if (Obj_IsOffscreen_80051430(&p->x, 0, 0) == 0) {
            RotMatrixYXZ(&p->rx, p->boneMats);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            Effect_Spawn_80069918(7, &pos);
            Effect_SpawnPuff_8006D5A8(&pos);
        }
    }
}
