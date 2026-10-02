#include "ctx.h"
#include "gadget.h"

typedef struct UnkB {
    u8 pad0[0x20];
    MATRIX bone1;                       // bone matrix 1 (boneMats[1])
    MATRIX bone2;                       // bone matrix 2 (boneMats[2])
    MATRIX bone3;                       // bone matrix 3 (boneMats[3])
} UnkB;

typedef struct MainStruct {
    u8 pad0[0x14];
    UnkB *boneMats;                     // per-bone MATRIX array (D_800E9D20_boneMats)
    u8 pad18[0xE8];
} MainStruct;

typedef struct UnkEC410Entry {
    s8 unk0[16504];
} UnkEC410Entry;

typedef struct Unk800E9D20 {
    u8 pad0[0x1E0];
    MATRIX bone15;                      // D_800E9D20_boneMats[15]
} Unk800E9D20;

extern MATRIX D_800F49D0_gadgetPoseMat;
extern MATRIX D_800E7980_viewMatrix;
extern SVECTOR D_800A6910_timeNetHeadOffset;
extern SVECTOR D_800A6918_timeNetModelRot;
extern s16 D_800F5240_netPosX;
extern Gadgets D_800F51E0_gadgets;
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
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR sp20;
    s32 x;
    s32 y;
    s32 z;

    pos = D_800A6910_timeNetHeadOffset;
    func_8002FB20(&D_800F49D0_gadgetPoseMat);
    func_8002FB50(&D_800F49D0_gadgetPoseMat);
    func_80031250(&pos, &pos, &sp20);

    x = (D_800F5240_netPosX - pos.vx) << 6;
    if (x < -0x1000) {
        x = -0x1000;
    } else if (x > 0x1000) {
        x = 0x1000;
    }
    D_800F51E0_gadgets.netSwing.vx = x;

    y = (D_800F51E0_gadgets.netPos.vy - pos.vy) << 6;
    y += 0x400;
    if (y < -0x1000) {
        y = -0x1000;
    } else if (y > 0x1000) {
        y = 0x1000;
    }
    D_800F51E0_gadgets.netSwing.vy = y;

    z = (D_800F51E0_gadgets.netPos.vz - pos.vz) << 6;
    if (z < -0x1000) {
        z = -0x1000;
    } else if (z > 0x1000) {
        z = 0x1000;
    }
    D_800F51E0_gadgets.netSwing.vz = z;

    D_800F51E0_gadgets.netPos.vx = pos.vx;
    D_800F51E0_gadgets.netPos.vy = pos.vy;
    D_800F51E0_gadgets.netPos.vz = pos.vz;

    D_800E0890_timeNetModel.boneMats->bone1 = D_800E9D20_boneMats.bone15;

    rot = D_800A6918_timeNetModelRot;
    func_8002FCE0(&rot, &D_800E0890_timeNetModel.boneMats->bone2);

    D_800E0890_timeNetModel.boneMats->bone2.t[0] = 0x18;
    D_800E0890_timeNetModel.boneMats->bone2.t[1] = 0xB8;
    D_800E0890_timeNetModel.boneMats->bone2.t[2] = 0;

    func_8002FF70(&D_800F49D0_gadgetPoseMat, &D_800E0890_timeNetModel.boneMats->bone2, &D_800E0890_timeNetModel.boneMats->bone2);

    D_800E0890_timeNetModel.boneMats->bone2.m[0][0] += D_800F51E0_gadgets.netSwing.vx;
    D_800E0890_timeNetModel.boneMats->bone2.m[1][0] += D_800F51E0_gadgets.netSwing.vy;
    D_800E0890_timeNetModel.boneMats->bone2.m[2][0] += D_800F51E0_gadgets.netSwing.vz;

    func_800302F0(&D_800E0890_timeNetModel.boneMats->bone2, &D_800E0890_timeNetModel.boneMats->bone2);
    Matrix_Identity_8004639C(&D_800E0890_timeNetModel.boneMats->bone3);

    D_800E0890_timeNetModel.boneMats->bone3.t[0] = 0x60;
    D_800E0890_timeNetModel.boneMats->bone3.t[1] = 0;
    D_800E0890_timeNetModel.boneMats->bone3.t[2] = 0;

    func_8002FF70(&D_800E0890_timeNetModel.boneMats->bone2, &D_800E0890_timeNetModel.boneMats->bone3, &D_800E0890_timeNetModel.boneMats->bone3);

    D_800E0890_timeNetModel.boneMats->bone3.m[0][0] += D_800F51E0_gadgets.netSwing.vx >> 1;
    D_800E0890_timeNetModel.boneMats->bone3.m[1][0] += D_800F51E0_gadgets.netSwing.vy >> 1;
    D_800E0890_timeNetModel.boneMats->bone3.m[2][0] += D_800F51E0_gadgets.netSwing.vz >> 1;

    func_800302F0(&D_800E0890_timeNetModel.boneMats->bone3, &D_800E0890_timeNetModel.boneMats->bone3);

    func_8002FF70(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.boneMats->bone2, &D_800E0890_timeNetModel.boneMats->bone2);
    func_8002FF70(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.boneMats->bone3, &D_800E0890_timeNetModel.boneMats->bone3);

    Model_ProjectVerts_80016A80(&D_800E0890_timeNetModel);
    Model_Draw_80017CF4(D_800EC418_gameOt, &D_800E7DC0_projVerts, &D_800E0890_timeNetModel);
}
