#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

typedef struct {
    char pad0[0x20];
    SVECTOR rot;
    SVECTOR scale;
    char pad30[0x10];
    VECTOR sv;
} Scratch;

extern s16 D_8013F442_playMode;
extern MATRIX D_800E9D20_boneMats;
extern Game D_800EC410_game;
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;

extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, MATRIX *, int);
extern void Matrix_Identity_8004639C(Scratch *);
extern void RotMatrixX(s32, Scratch *);
extern void MulMatrix(MATRIX *, Scratch *);
extern void ScaleMatrixL(MATRIX *, VECTOR *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(GalaxyBody *, MATRIX *, MATRIX *);

void GalaxyMonkey_UpdateEnemy4_8013C3A8(GalaxyBody *e) {
    Scratch *sc = (Scratch *)0x1F800000;

    e->posZ = 0xA40;

    if (D_8013F442_playMode != 1) {
        e->posX += (s16)e->dir.vx >> 8;
        e->posY += (s16)e->dir.vy >> 8;
        sc->rot.vx = e->dir.vx;
        sc->rot.vy = e->dir.vy;
        sc->rot.vz = 0;
    } else {
        sc->rot.vx = -0x1000;
        sc->rot.vy = 0;
        sc->rot.vz = 0;
    }

    sc->scale.vx = 0;
    sc->scale.vy = 0;
    sc->scale.vz = 0x1000;
    Matrix_FromDirYAxis_80014AA4(&sc->rot, &sc->scale, &D_800E9D20_boneMats, 0);
    Matrix_Identity_8004639C(sc);
    RotMatrixX(D_800EC410_game.frame * 32, sc);
    MulMatrix(&D_800E9D20_boneMats, sc);
    D_800E9D20_boneMats.t[0] = e->posX;
    D_800E9D20_boneMats.t[1] = e->posY;
    D_800E9D20_boneMats.t[2] = 0xA40;

    if (D_8013F442_playMode == 1) {
        sc->sv.vx = 0x800;
        sc->sv.vy = 0x800;
        sc->sv.vz = 0x800;
        ScaleMatrixL(&D_800E9D20_boneMats, &sc->sv);
    }

    CompMatrix(&D_800E7980_viewMatrix, &D_800E9D20_boneMats, &D_800E9D20_boneMats);
    RoomModel_Project_8001610C(e, &D_800E9D20_boneMats, &D_800E7DC0_projVerts);
}
