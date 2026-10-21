#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} Mat;

typedef struct {
    u8 pad[0x20];
} Mdl;

extern Game D_800EC410_game;
extern s32 D_8013AF98_spinAngle;
extern s32 D_8013AF9C_spinSpeed;
extern s32 D_8013AFA0_carouselAngle;
extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF94_pocketEnabled;
extern Mdl *D_8013B234_models;
extern u8 D_800E7DC0_projVerts[];

extern void CardMenu_LookAt_801368E8(SVECTOR *, SVECTOR *);
extern void SetGeomScreen(s32);
extern void Matrix_Identity_8004639C(Mat *);
extern void RotMatrixZ(s32, Mat *);
extern void RotMatrixY(s32, Mat *);
extern void RotMatrixX(s32, Mat *);
extern void RoomModel_Project_8001610C(Mdl *, Mat *, u8 *);
extern void Model_DrawFlags7_8001A434(Tag *, u8 *, Mdl *);
extern s32 Math_StepToward_800463C4(s32, s32, s32);
extern s32 rsin(s32);
extern s32 rcos(s32);
extern void CardMenu_DrawModel_8013A81C(SVECTOR *, SVECTOR *, Mdl *, s32);

s32 CardMenu_DrawBackground_80139A80(void) {
    Mat m;
    SVECTOR a;
    SVECTOR b;
    SVECTOR pos;
    SVECTOR rot;
    s32 t;
    s32 lim;
    s32 i;
    DrawBuf *buf;
    Game *g;

    b.vy = 0;
    b.vx = 0;
    b.vz = 0xA40;
    a.vy = 0;
    a.vz = 0;
    a.vx = 0;
    CardMenu_LookAt_801368E8(&a, &b);
    SetGeomScreen(0xA4);
    Matrix_Identity_8004639C(&m);
    RotMatrixZ(D_8013AF98_spinAngle / 8, &m);
    RotMatrixY(D_8013AF98_spinAngle / 8, &m);
    RotMatrixX(D_8013AF98_spinAngle / 8, &m);
    RoomModel_Project_8001610C(D_8013B234_models, &m, D_800E7DC0_projVerts);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    g = &D_800EC410_game;
    Model_DrawFlags7_8001A434(&buf->ot[0xFFF], D_800E7DC0_projVerts, D_8013B234_models);

    if (g->gameMode == 0x15) { // also the mode-0x15 carousel of models[1..3]; models[1] (the PocketStation, seen in the running game) only while pocketEnabled
        lim = -D_8013AF7A_actionCursor << 9;
        if (D_8013AFA0_carouselAngle < lim - 0x80) {
            D_8013AFA0_carouselAngle += 0x80;
        } else if (lim + 0x80 < D_8013AFA0_carouselAngle) {
            D_8013AFA0_carouselAngle -= 0x80;
        } else {
            D_8013AFA0_carouselAngle = lim;
        }

        for (i = 0; i < 3; i++) {
            pos.vx = rsin(D_8013AFA0_carouselAngle + (i << 9)) >> 1;
            pos.vy = (rcos(D_8013AFA0_carouselAngle + (i << 9)) >> 2) - 0xC8;
            pos.vz = 0xED8 - (rcos(D_8013AFA0_carouselAngle + (i << 9)) >> 1);
            rot.vx = 0x80;
            rot.vz = 0;
            rot.vy = -(u16)D_800EC410_game.frame << 3;

            if (i != 0 || D_8013AF94_pocketEnabled != 0) {
                CardMenu_DrawModel_8013A81C(&pos, &rot, &D_8013B234_models[i + 1], 0x1000);
            }
        }
    }

    t = Math_StepToward_800463C4(D_8013AF9C_spinSpeed, 0x10, 0x20);
    D_8013AF9C_spinSpeed = t;
    D_8013AF98_spinAngle += t;
    return 0;
}
