#include "ctx.h"

typedef struct UnkB {
    u8 pad0[0x20];
    MATRIX unk20;
    MATRIX unk40;
    MATRIX unk60;
} UnkB;

typedef struct MainStruct {
    u8 pad0[0x14];
    UnkB *unk14;
    u8 pad18[0xE8];
} MainStruct;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct Unk800F51E0 {
    u8 pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
} Unk800F51E0;

typedef struct Unk800E9D20 {
    u8 pad0[0x1E0];
    MATRIX unk1E0;
} Unk800E9D20;

extern MATRIX D_800F49D0;
extern MATRIX D_800E7980_viewMatrix;
extern SVECTOR D_800A6910;
extern SVECTOR D_800A6918;
extern s16 D_800F5240;
extern Unk800F51E0 D_800F51E0_gadgets;
extern Unk800E9D20 D_800E9D20_boneMats;
extern MainStruct D_800E0890_timeNetModel;
extern s32 D_800E7DC0_projVerts;
extern UnkEC410Entry *D_800EC418_gameOt;

extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031250(SVECTOR *, SVECTOR *, SVECTOR *);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_800302F0(MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Model_Draw_80017CF4(UnkEC410Entry *, s32 *, MainStruct *);
extern void Model_ProjectVerts_80016A80(MainStruct *);

void TimeNet_Draw_800990CC(void) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    s32 x;
    s32 y;
    s32 z;

    sp10 = D_800A6910;
    func_8002FB20(&D_800F49D0);
    func_8002FB50(&D_800F49D0);
    func_80031250(&sp10, &sp10, &sp20);

    x = (D_800F5240 - sp10.vx) << 6;
    if (x < -0x1000) {
        x = -0x1000;
    } else if (x > 0x1000) {
        x = 0x1000;
    }
    D_800F51E0_gadgets.unk68 = x;

    y = (D_800F51E0_gadgets.unk62 - sp10.vy) << 6;
    y += 0x400;
    if (y < -0x1000) {
        y = -0x1000;
    } else if (y > 0x1000) {
        y = 0x1000;
    }
    D_800F51E0_gadgets.unk6A = y;

    z = (D_800F51E0_gadgets.unk64 - sp10.vz) << 6;
    if (z < -0x1000) {
        z = -0x1000;
    } else if (z > 0x1000) {
        z = 0x1000;
    }
    D_800F51E0_gadgets.unk6C = z;

    D_800F51E0_gadgets.unk60 = sp10.vx;
    D_800F51E0_gadgets.unk62 = sp10.vy;
    D_800F51E0_gadgets.unk64 = sp10.vz;

    D_800E0890_timeNetModel.unk14->unk20 = D_800E9D20_boneMats.unk1E0;

    sp18 = D_800A6918;
    func_8002FCE0(&sp18, &D_800E0890_timeNetModel.unk14->unk40);

    D_800E0890_timeNetModel.unk14->unk40.t[0] = 0x18;
    D_800E0890_timeNetModel.unk14->unk40.t[1] = 0xB8;
    D_800E0890_timeNetModel.unk14->unk40.t[2] = 0;

    func_8002FF70(&D_800F49D0, &D_800E0890_timeNetModel.unk14->unk40, &D_800E0890_timeNetModel.unk14->unk40);

    D_800E0890_timeNetModel.unk14->unk40.m[0][0] += D_800F51E0_gadgets.unk68;
    D_800E0890_timeNetModel.unk14->unk40.m[1][0] += D_800F51E0_gadgets.unk6A;
    D_800E0890_timeNetModel.unk14->unk40.m[2][0] += D_800F51E0_gadgets.unk6C;

    func_800302F0(&D_800E0890_timeNetModel.unk14->unk40, &D_800E0890_timeNetModel.unk14->unk40);
    Matrix_Identity_8004639C(&D_800E0890_timeNetModel.unk14->unk60);

    D_800E0890_timeNetModel.unk14->unk60.t[0] = 0x60;
    D_800E0890_timeNetModel.unk14->unk60.t[1] = 0;
    D_800E0890_timeNetModel.unk14->unk60.t[2] = 0;

    func_8002FF70(&D_800E0890_timeNetModel.unk14->unk40, &D_800E0890_timeNetModel.unk14->unk60, &D_800E0890_timeNetModel.unk14->unk60);

    D_800E0890_timeNetModel.unk14->unk60.m[0][0] += D_800F51E0_gadgets.unk68 >> 1;
    D_800E0890_timeNetModel.unk14->unk60.m[1][0] += D_800F51E0_gadgets.unk6A >> 1;
    D_800E0890_timeNetModel.unk14->unk60.m[2][0] += D_800F51E0_gadgets.unk6C >> 1;

    func_800302F0(&D_800E0890_timeNetModel.unk14->unk60, &D_800E0890_timeNetModel.unk14->unk60);

    func_8002FF70(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.unk14->unk40, &D_800E0890_timeNetModel.unk14->unk40);
    func_8002FF70(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.unk14->unk60, &D_800E0890_timeNetModel.unk14->unk60);

    Model_ProjectVerts_80016A80(&D_800E0890_timeNetModel);
    Model_Draw_80017CF4(D_800EC418_gameOt, &D_800E7DC0_projVerts, &D_800E0890_timeNetModel);
}
