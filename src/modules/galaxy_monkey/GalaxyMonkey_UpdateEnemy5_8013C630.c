#include "ctx.h"
#include "galaxymonkey.h"

typedef struct Scratch {
    u8 pad00[0x20];
    SVECTOR rot;
    SVECTOR scl;
    SVECTOR vec;
} Scratch;

extern s16 D_8013F442_playMode;
extern u16 D_800AE9D0_rand1;
extern GalaxyTargets D_8013FC18_enemyTargets;
extern MATRIX D_800E9D20_boneMats;
extern MATRIX D_800E7980_viewMatrix;
extern u8 D_800E7DC0_projVerts[];

extern void GalaxyMonkey_SpawnEnemyShot3Way_801395F8(s32 *, u16 *, s32);
extern s32 GalaxyMonkey_ClaimGridCell_80138998(s32, s32);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void GalaxyMonkey_TurnToward_8013C514(SVECTOR *, SVECTOR *, s32);
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, s32);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(GalaxyBody *, MATRIX *, u8 *);

void GalaxyMonkey_UpdateEnemy5_8013C630(GalaxyBody *actor) {
    Scratch *sp;

    sp = (Scratch *)0x1F800000;
    actor->posZ = 0xA40;

    if (D_8013F442_playMode != 1) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if ((D_800AE9D0_rand1 >> 8) < 2) {
            GalaxyMonkey_SpawnEnemyShot3Way_801395F8(&actor->posX, (u16 *)&actor->dir, 1);
        }

        if (GalaxyMonkey_ClaimGridCell_80138998(actor->posX + actor->moveX, actor->posY + actor->moveY) != 0) {
            actor->posX += ((s32)((u16)actor->dir.vx << 16)) >> 24;
            actor->posY += ((s32)((u16)actor->dir.vy << 16)) >> 24;
        }

        sp->rot.vx = actor->dir.vx;
        sp->rot.vy = actor->dir.vy;
        sp->rot.vz = 0;
        sp->scl.vx = 0;
        sp->scl.vy = 0;
        sp->scl.vz = 0x1000;
        sp->vec.vx = ((u16 *)D_8013FC18_enemyTargets.target[actor->target])[0] - (u16)actor->posX;
        sp->vec.vy = ((u16 *)D_8013FC18_enemyTargets.target[actor->target])[2] - (u16)actor->posY;
        sp->vec.vz = 0;
        VectorNormalSS(&sp->vec, &sp->vec);
        GalaxyMonkey_TurnToward_8013C514(&sp->vec, &sp->rot, 0xB);
        actor->dir.vx = sp->rot.vx;
        actor->dir.vy = sp->rot.vy;
    } else {
        sp->rot.vx = -0x1000;
        sp->rot.vy = 0;
        sp->rot.vz = 0;
        sp->scl.vx = 0;
        sp->scl.vy = 0;
        sp->scl.vz = 0x1000;
    }

    Matrix_FromDirYAxis_80014AA4(&sp->rot, &sp->scl, &D_800E9D20_boneMats, 0);
    D_800E9D20_boneMats.t[0] = actor->posX;
    D_800E9D20_boneMats.t[1] = actor->posY;
    D_800E9D20_boneMats.t[2] = 0xA40;
    CompMatrix(&D_800E7980_viewMatrix, &D_800E9D20_boneMats, &D_800E9D20_boneMats);
    RoomModel_Project_8001610C(actor, &D_800E9D20_boneMats, D_800E7DC0_projVerts);
}
