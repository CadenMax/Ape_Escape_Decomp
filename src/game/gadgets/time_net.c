// time_net.c: the Time Net model (bound to the player's bone matrices; TimeNet_Draw bends it by the
// net's lag), 0x80099090-0x80099438, TimeNet_InitModel and TimeNet_Draw. One of the developers' original
// files, recovered from the link layout: nop padding closes the text on both sides (2 words after
// DashHoop_Draw, 2 before RCCar_Spawn at 0x80099440); its rodata (D_800A6910, 16-aligned) and bss
// (D_800E0890) are its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "gadget.h"

// The Time Net's model (D_800E0890_timeNetModel, 0x100 bytes; Model_Bind_80015AE0).
typedef struct TimeNetModel {
    u8 pad0[0x14];
    MATRIX *boneMats;                   // per-bone MATRIX array (D_800E9D20_boneMats)
    u8 pad18[0xE8];
} TimeNetModel;

extern TimeNetModel D_800E0890_timeNetModel;
extern MATRIX D_800E9D20_boneMats[];
extern MATRIX D_800F49D0_gadgetPoseMat;
extern MATRIX D_800E7980_viewMatrix;
extern SVECTOR D_800A6910_timeNetHeadOffset;
extern SVECTOR D_800A6918_timeNetModelRot;
extern s16 D_800F5240_netPosX;
extern Gadgets D_800F51E0_gadgets;
extern s32 D_800E7DC0_projVerts;
extern u32 *D_800EC418_gameOt;

extern void Model_Bind_80015AE0(void *, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void RotTransSV(SVECTOR *, SVECTOR *, SVECTOR *);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void MatrixNormal(MATRIX *, MATRIX *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Model_Draw_80017CF4(void *, s32 *, TimeNetModel *);
extern void Model_ProjectVerts_80016A80(TimeNetModel *);

void TimeNet_InitModel_80099090(s32 model) {
    Model_Bind_80015AE0(&D_800E0890_timeNetModel, model);
    D_800E0890_timeNetModel.boneMats = D_800E9D20_boneMats;
}

void TimeNet_Draw_800990CC(void) {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR flag;
    s32 x;
    s32 y;
    s32 z;

    pos = D_800A6910_timeNetHeadOffset;
    SetRotMatrix(&D_800F49D0_gadgetPoseMat);
    SetTransMatrix(&D_800F49D0_gadgetPoseMat);
    RotTransSV(&pos, &pos, &flag);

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

    D_800E0890_timeNetModel.boneMats[1] = D_800E9D20_boneMats[15];

    rot = D_800A6918_timeNetModelRot;
    RotMatrixZYX(&rot, &D_800E0890_timeNetModel.boneMats[2]);

    D_800E0890_timeNetModel.boneMats[2].t[0] = 0x18;
    D_800E0890_timeNetModel.boneMats[2].t[1] = 0xB8;
    D_800E0890_timeNetModel.boneMats[2].t[2] = 0;

    CompMatrix(&D_800F49D0_gadgetPoseMat, &D_800E0890_timeNetModel.boneMats[2], &D_800E0890_timeNetModel.boneMats[2]);

    D_800E0890_timeNetModel.boneMats[2].m[0][0] += D_800F51E0_gadgets.netSwing.vx;
    D_800E0890_timeNetModel.boneMats[2].m[1][0] += D_800F51E0_gadgets.netSwing.vy;
    D_800E0890_timeNetModel.boneMats[2].m[2][0] += D_800F51E0_gadgets.netSwing.vz;

    MatrixNormal(&D_800E0890_timeNetModel.boneMats[2], &D_800E0890_timeNetModel.boneMats[2]);
    Matrix_Identity_8004639C(&D_800E0890_timeNetModel.boneMats[3]);

    D_800E0890_timeNetModel.boneMats[3].t[0] = 0x60;
    D_800E0890_timeNetModel.boneMats[3].t[1] = 0;
    D_800E0890_timeNetModel.boneMats[3].t[2] = 0;

    CompMatrix(&D_800E0890_timeNetModel.boneMats[2], &D_800E0890_timeNetModel.boneMats[3], &D_800E0890_timeNetModel.boneMats[3]);

    D_800E0890_timeNetModel.boneMats[3].m[0][0] += D_800F51E0_gadgets.netSwing.vx >> 1;
    D_800E0890_timeNetModel.boneMats[3].m[1][0] += D_800F51E0_gadgets.netSwing.vy >> 1;
    D_800E0890_timeNetModel.boneMats[3].m[2][0] += D_800F51E0_gadgets.netSwing.vz >> 1;

    MatrixNormal(&D_800E0890_timeNetModel.boneMats[3], &D_800E0890_timeNetModel.boneMats[3]);

    CompMatrix(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.boneMats[2], &D_800E0890_timeNetModel.boneMats[2]);
    CompMatrix(&D_800E7980_viewMatrix, &D_800E0890_timeNetModel.boneMats[3], &D_800E0890_timeNetModel.boneMats[3]);

    Model_ProjectVerts_80016A80(&D_800E0890_timeNetModel);
    Model_Draw_80017CF4(D_800EC418_gameOt, &D_800E7DC0_projVerts, &D_800E0890_timeNetModel);
}
