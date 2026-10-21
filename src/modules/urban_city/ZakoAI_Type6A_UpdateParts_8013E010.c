#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Obj {
    s8 unk00[0x14];
    s32 boneMats;                       // 0x14 Zako.boneMats: the matrix rotated by rx..rz
    s8 unk18[0xC];
    s32 x;
    s32 y;
    s32 z;
    s8 unk30[0x40];
    s16 vx;
    s16 vy;
    s16 vz;
    s16 rvx;
    s16 rvy;
    s16 rvz;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 active;
} Obj;

extern Obj D_80141908_type6AParts[7];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void RotMatrixYXZ(s16 *, s32);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_DrawEnvOrLit_80016EDC(u8 *, u8 *, Obj *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);

void ZakoAI_Type6A_UpdateParts_8013E010(Zako *self) {
    SVECTOR pos;
    s32 i;
    Obj *parts;

    parts = D_80141908_type6AParts;

    for (i = 0; i < 7; i++) {
        Obj *o = parts + i;

        if (o->active == 0) {
            continue;
        }

        o->x += o->vx;
        o->y += o->vy;
        o->z += o->vz;
        o->vy += 7;
        pos.vx = o->x;
        pos.vy = o->y;
        pos.vz = o->z;

        if (self->homeY < o->y) {
            o->active = 0;
            pos.vy = self->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &pos);
            Obj_PlaySE_80055424(self, 0x6E);
            continue;
        }

        o->rx = (o->rx + o->rvx) % 0x1000;
        o->ry = (o->ry + o->rvy) % 0x1000;
        o->rz = (o->rz + o->rvz) % 0x1000;

        if (Obj_IsOffscreen_80051430(&o->x, 0, 0) == 0) {
            RotMatrixYXZ(&o->rx, o->boneMats);
            Model_PoseBones_800157A0(o, 3);
            Model_ProjectVerts_80016A80(o);
            Model_DrawEnvOrLit_80016EDC((u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, o);
            Effect_Spawn_80069918(7, &pos);
            Effect_SpawnPuff_8006D5A8(&pos);
        }
    }
}
