#include "ctx.h"

typedef struct {
    u16 unk0;
    s16 unk2;
} AnimEntry;

typedef struct {
    s8 pad0[0x14];
    MATRIX *unk14;
    s8 pad18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s8 pad30[0x2C];
    u16 unk5C;
    u16 unk5E;
    SVECTOR unk60;
    s8 pad68[0x8];
    u16 unk70;
    s8 pad72[2];
    AnimEntry *unk74;
    s8 pad78[0x10];
} Actor;

typedef struct {
    u8 pad0[4];
    u16 unk4;
} Model;

typedef struct {
    Model *unk0;
    u8 pad4[0xC];
} Obj;

typedef struct {
    s32 unk0;
    s32 unk4;
    void *unk8;
    u8 padC[0x8260 - 0xC];
    s16 unk8260;
    s16 unk8262;
    s16 unk8264;
    s16 pad8266;
    s16 unk8268;
    s16 unk826A;
    s16 unk826C;
} GameCtx;

extern Actor D_80137870[2];
extern Obj D_801379C0[2];
extern GameCtx D_800EC410;
extern MATRIX D_800E7DC0;
extern MATRIX D_800E9D20[];
extern MATRIX D_800F47F0[];
extern s32 D_800F4670_cameraEye, D_800F4678_cameraAt, D_800E7980_viewMatrix, D_800EC3F0;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Camera_LookAt_80046690(void *, void *, void *, void *, s32);
extern void func_80014824(SVECTOR *, MATRIX *);
extern void Model_PoseBones_800157A0(Actor *, s32);
extern void Model_ProjectVerts_80016A80(Actor *);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void func_80017DB4(void *, MATRIX *, void *, s32);
extern void func_8001F624(s32 *, s32, s32, s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_800161E0(Obj *, MATRIX *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_8006AC50(SVECTOR *, s32, s32);
extern void Title_DrawBackground_8013654C(void);

// Animates and draws the title's two characters either side of centre (the
// screen shows Spike with his net and a monkey) and sways the camera.
void Title_DrawScene_8013674C(void) {
    MATRIX m;
    SVECTOR r;
    SVECTOR v;
    Actor *a;

    a = D_80137870;
    D_800EC410.unk8268 = 0;
    D_800EC410.unk826A = -0xDA;
    D_800EC410.unk826C = 0;
    D_800EC410.unk8260 = func_8002FB70(D_800EC410.unk0 << 3) / 5;
    D_800EC410.unk8262 = (func_8002FB70(D_800EC410.unk0 << 2) >> 2) - 0x500;
    D_800EC410.unk8264 = func_8002FC40(D_800EC410.unk0 << 3) / 5;
    Camera_LookAt_80046690(&D_800F4670_cameraEye, &D_800F4678_cameraAt, &D_800E7980_viewMatrix, &D_800EC3F0, 0);

    a->unk24 = 0;
    a->unk28 = 0;
    a->unk2C = 0x200;
    func_80014824(&a->unk60, a->unk14);
    a->unk5C++;
    if (a->unk74[a->unk5E].unk2 < a->unk5C) {
        a->unk5C = a->unk74[(s16)a->unk70].unk0;
        a->unk5E = a->unk70;
    }
    Model_PoseBones_800157A0(a, 1);
    Model_ProjectVerts_80016A80(a);
    Model_Draw_80017CF4(D_800EC410.unk8, &D_800E7DC0, a);
    func_8001F624(&a->unk24, a->unk28, 0x60, 0);
    a++;

    r.vx = 0x400;
    r.vy = 0x400;
    r.vz = 0;
    func_8002FCE0(&r, &m);
    m.t[0] = 0;
    m.t[1] = 0;
    m.t[2] = 0;
    func_8002FF70(&D_800E9D20[D_801379C0[0].unk0->unk4], &m, &m);
    func_800161E0(&D_801379C0[0], &m, &D_800E7DC0);
    Model_Draw_80017CF4(D_800EC410.unk8, &D_800E7DC0, &D_801379C0[0]);

    a->unk24 = 0;
    a->unk28 = 0;
    a->unk2C = -0x200;
    func_80014824(&a->unk60, a->unk14);
    a->unk5C++;
    if (a->unk74[a->unk5E].unk2 < a->unk5C) {
        a->unk5C = a->unk74[(s16)a->unk70].unk0;
        a->unk5E = a->unk70;
    }
    Model_PoseBones_800157A0(a, 3);
    Model_ProjectVerts_80016A80(a);
    func_80017DB4(D_800EC410.unk8, &D_800E7DC0, a, 0x400);
    func_800161E0(&D_801379C0[1], &D_800E9D20[D_801379C0[1].unk0->unk4], &D_800E7DC0);
    Model_Draw_80017CF4(D_800EC410.unk8, &D_800E7DC0, &D_801379C0[1]);
    func_8001F624(&a->unk24, a->unk28, 0x40, 0);

    v.vx = 0;
    v.vy = 0x64;
    v.vz = 0;
    func_800300D0(&D_800F47F0[6], &v, &v);
    v.vx += D_800F47F0[6].t[0];
    v.vy += 0xDC + D_800F47F0[6].t[1];
    v.vz += D_800F47F0[6].t[2];
    func_8006AC50(&v, 2, 1);
    Title_DrawBackground_8013654C();
}
