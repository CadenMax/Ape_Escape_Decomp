#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"

extern void Matrix_Identity_8004639C(MATRIX *m);
extern void ScaleMatrix(MATRIX *m, VECTOR *v);
extern void CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2);
extern void RoomModel_Project_8001610C(void *a, MATRIX *m, void *c);
extern void RoomModel_Draw_80017F1C(s32 a, void *b, void *c, s32 d);
extern void RotMatrixZYX(SVECTOR *r, MATRIX *m);

extern Game D_800EC410_game;
extern GalaxyPlayers D_8013FC38_players;
extern u8 D_80140260_stickBaseModel[];
extern u8 D_800E7DC0_projVerts[];
extern MATRIX D_800E7980_viewMatrix;

void GalaxyMonkey_HowToDrawSticks_8013CDE8(void) {
    MATRIX mat;
    MATRIX stickMat;
    VECTOR scale;
    SVECTOR rot;
    s32 frame;

    if (D_800EC410_game.frame < 0x781) {
        Matrix_Identity_8004639C(&mat);
        mat.t[0] = -0x30;
        frame = D_800EC410_game.frame;
        if ((u32)frame < 0x680) {
            mat.t[1] = 0x50;
        } else {
            mat.t[1] = frame - 0x630;
        }

        mat.t[2] = 0x180;
        scale.vx = 0x400;
        scale.vy = 0x400;
        scale.vz = 0x400;
        ScaleMatrix(&mat, &scale);
        CompMatrix(&mat, &D_800E7980_viewMatrix, &mat);
        RoomModel_Project_8001610C(D_80140260_stickBaseModel, &mat, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot + 0x100, D_800E7DC0_projVerts, D_80140260_stickBaseModel, 0);

        Matrix_Identity_8004639C(&stickMat);
        rot.vz = 0;
        rot.vx = D_8013FC38_players.pl[0].stick[3] * 4;
        rot.vy = -(D_8013FC38_players.pl[0].stick[2] * 4);
        mat.t[2] -= 0x10;
        RotMatrixZYX(&rot, &stickMat);
        CompMatrix(&mat, &stickMat, &stickMat);
        RoomModel_Project_8001610C(D_80140260_stickBaseModel - 0x20, &stickMat, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot, D_800E7DC0_projVerts, D_80140260_stickBaseModel - 0x20, 0);

        Matrix_Identity_8004639C(&mat);
        mat.t[0] = 0x30;
        frame = D_800EC410_game.frame;
        if ((u32)frame < 0x680) {
            mat.t[1] = 0x50;
        } else {
            mat.t[1] = frame - 0x630;
        }

        mat.t[2] = 0x180;
        scale.vx = 0x400;
        scale.vy = 0x400;
        scale.vz = 0x400;
        ScaleMatrix(&mat, &scale);
        CompMatrix(&mat, &D_800E7980_viewMatrix, &mat);
        RoomModel_Project_8001610C(D_80140260_stickBaseModel, &mat, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot + 0x100, D_800E7DC0_projVerts, D_80140260_stickBaseModel, 0);

        Matrix_Identity_8004639C(&stickMat);
        rot.vz = 0;
        rot.vx = D_8013FC38_players.pl[0].stick[1] * 4;
        rot.vy = -(D_8013FC38_players.pl[0].stick[0] * 4);
        mat.t[2] -= 0x10;
        RotMatrixZYX(&rot, &stickMat);
        CompMatrix(&mat, &stickMat, &stickMat);
        RoomModel_Project_8001610C(D_80140260_stickBaseModel - 0x20, &stickMat, D_800E7DC0_projVerts);
        RoomModel_Draw_80017F1C((s32)D_800EC410_game.ot, D_800E7DC0_projVerts, D_80140260_stickBaseModel - 0x20, 0);
    }
}
