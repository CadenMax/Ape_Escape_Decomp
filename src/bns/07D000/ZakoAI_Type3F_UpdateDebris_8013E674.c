#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Obj {
    s8 unk00[0x14];
    s32 unk14;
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

extern Obj D_80142008_type3FDebris[6];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void func_80030FC0(s16 *, s32);
extern void Model_PoseBones_800157A0(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_DrawEnvOrLit_80016EDC(u8 *, u8 *, Obj *);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);

void ZakoAI_Type3F_UpdateDebris_8013E674(Zako *arg0) {
    SVECTOR sp10;
    s32 i;
    Obj *base;

    base = D_80142008_type3FDebris;
    for (i = 0; i < 6; i++) {
        Obj *o = base + i;

        if (o->active == 0) {
            continue;
        }
        o->x += o->vx;
        o->y += o->vy;
        o->z += o->vz;
        o->vy += 7;
        sp10.vx = o->x;
        sp10.vy = o->y;
        sp10.vz = o->z;
        if (arg0->homeY < o->y) {
            o->active = 0;
            sp10.vy = arg0->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &sp10);
            Obj_PlaySE_80055424(arg0, 0x6E);
            continue;
        }
        o->rx = (o->rx + o->rvx) % 0x1000;
        o->ry = (o->ry + o->rvy) % 0x1000;
        o->rz = (o->rz + o->rvz) % 0x1000;
        if (Obj_IsOffscreen_80051430(&o->x, 0, 0) == 0) {
            func_80030FC0(&o->rx, o->unk14);
            Model_PoseBones_800157A0(o, 3);
            Model_ProjectVerts_80016A80(o);
            Model_DrawEnvOrLit_80016EDC((u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, o);
            Effect_Spawn_80069918(7, &sp10);
            Effect_SpawnSmoke_8006D5A8(&sp10);
        }
    }
}
