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

extern Game D_800EC410_game;
extern s32 D_801391C0_spinAngle;
extern s32 D_801391C4_spinSpeed;
extern s32 D_8013947C_models;
extern u8 D_800E7DC0_projVerts[];

extern void MonkeyBook_LookAt_801368E8(SVECTOR *, SVECTOR *);
extern void func_8002FB10(s32);
extern void Matrix_Identity_8004639C(Mat *);
extern void func_80030710(s32, Mat *);
extern void func_800308B0(s32, Mat *);
extern void func_80030A50(s32, Mat *);
extern void RoomModel_Project_8001610C(s32, Mat *, u8 *);
extern void Model_DrawFlags7_8001A434(Tag *, u8 *, s32);
extern s32 Math_StepToward_800463C4(s32, s32, s32);

s32 MonkeyBook_DrawSpinningModel_80138978(void) {
    Mat m;
    SVECTOR a;
    SVECTOR b;
    s32 t;
    DrawBuf *buf;

    b.vy = 0;
    b.vx = 0;
    b.vz = 0xA40;
    a.vy = 0;
    a.vz = 0;
    a.vx = 0;
    MonkeyBook_LookAt_801368E8(&a, &b);
    func_8002FB10(0xA4);
    Matrix_Identity_8004639C(&m);
    func_80030710(D_801391C0_spinAngle / 8, &m);
    func_800308B0(D_801391C0_spinAngle / 8, &m);
    func_80030A50(D_801391C0_spinAngle / 8, &m);
    RoomModel_Project_8001610C(D_8013947C_models, &m, D_800E7DC0_projVerts);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Model_DrawFlags7_8001A434(&buf->ot[0xFFF], D_800E7DC0_projVerts, D_8013947C_models);
    t = Math_StepToward_800463C4(D_801391C4_spinSpeed, 0x10, 0x20);
    D_801391C4_spinSpeed = t;
    D_801391C0_spinAngle += t;
    return 0;
}
