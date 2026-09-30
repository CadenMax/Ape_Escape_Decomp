#include "ctx.h"

typedef struct Actor {
    u8 pad00[0x24];
    s32 x;
    s32 y;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 pad38[0x4E - 0x38];
    u16 unk4E;
    u8 pad50[0x60 - 0x50];
    u16 unk60;
    u16 unk62;
} Actor;

typedef struct TableEnt {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} TableEnt;

typedef struct Scratch {
    u8 pad00[0x20];
    SVECTOR rot;
    SVECTOR scl;
    SVECTOR vec;
} Scratch;

extern s16 D_8013F442_mode;
extern u16 D_800AE9D0_rand1;
extern TableEnt *D_8013FC18_enemyTargets[];
extern MATRIX D_800E9D20_boneMats;
extern MATRIX D_800E7980_viewMatrix;
extern u8 D_800E7DC0_projVerts[];

extern void GalaxyMonkey_SpawnEnemyShot3Way_801395F8(s32 *, u16 *, s32);
extern s32 GalaxyMonkey_ClaimGridCell_80138998(s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void GalaxyMonkey_TurnToward_8013C514(SVECTOR *, SVECTOR *, s32);
extern void Matrix_FromDirUp_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(Actor *, MATRIX *, u8 *);

void GalaxyMonkey_UpdateEnemy5_8013C630(Actor *actor) {
    Scratch *sp;

    sp = (Scratch *)0x1F800000;
    actor->unk2C = 0xA40;
    if (D_8013F442_mode != 1) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if ((D_800AE9D0_rand1 >> 8) < 2) {
            GalaxyMonkey_SpawnEnemyShot3Way_801395F8(&actor->x, &actor->unk60, 1);
        }
        if (GalaxyMonkey_ClaimGridCell_80138998(actor->x + actor->unk30, actor->y + actor->unk34) != 0) {
            actor->x += ((s32)(actor->unk60 << 16)) >> 24;
            actor->y += ((s32)(actor->unk62 << 16)) >> 24;
        }
        sp->rot.vx = actor->unk60;
        sp->rot.vy = actor->unk62;
        sp->rot.vz = 0;
        sp->scl.vx = 0;
        sp->scl.vy = 0;
        sp->scl.vz = 0x1000;
        sp->vec.vx = D_8013FC18_enemyTargets[actor->unk4E]->unk0 - (u16)actor->x;
        sp->vec.vy = D_8013FC18_enemyTargets[actor->unk4E]->unk4 - (u16)actor->y;
        sp->vec.vz = 0;
        func_80030200(&sp->vec, &sp->vec);
        GalaxyMonkey_TurnToward_8013C514(&sp->vec, &sp->rot, 0xB);
        actor->unk60 = sp->rot.vx;
        actor->unk62 = sp->rot.vy;
    } else {
        sp->rot.vx = -0x1000;
        sp->rot.vy = 0;
        sp->rot.vz = 0;
        sp->scl.vx = 0;
        sp->scl.vy = 0;
        sp->scl.vz = 0x1000;
    }
    Matrix_FromDirUp_80014AA4(&sp->rot, &sp->scl, &D_800E9D20_boneMats, 0);
    D_800E9D20_boneMats.t[0] = actor->x;
    D_800E9D20_boneMats.t[1] = actor->y;
    D_800E9D20_boneMats.t[2] = 0xA40;
    func_8002FF70(&D_800E7980_viewMatrix, &D_800E9D20_boneMats, &D_800E9D20_boneMats);
    RoomModel_Project_8001610C(actor, &D_800E9D20_boneMats, D_800E7DC0_projVerts);
}
