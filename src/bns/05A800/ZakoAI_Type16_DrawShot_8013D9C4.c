#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0xC];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} UnkA;

typedef struct {
    u8 unk00[0x4078];
} UnkElem;

extern UnkA D_8013F8B8_type16ShotModel;
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void Matrix_FromDirXZ_80014824(s16 *, s32);
extern void Model_PoseBones_800157A0(UnkA *, s32);
extern void Model_ProjectVerts_80016A80(UnkA *);
extern void Model_DrawEnvOrLit_80016EDC(UnkElem *, void *, UnkA *);
extern void Zako_AddHitSphereNear_80058240(s32, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type16_DrawShot_8013D9C4(s32 arg0, SVECTOR *arg1, s16 arg2) {
    s16 tmp;
    s32 ang;

    D_8013F8B8_type16ShotModel.unk24 = arg1->vx;
    D_8013F8B8_type16ShotModel.unk28 = arg1->vy;
    D_8013F8B8_type16ShotModel.unk2C = arg1->vz;
    if (Obj_IsOffscreen_80051430(&D_8013F8B8_type16ShotModel.unk24, 0, 0) != 0) {
        return;
    }
    tmp = arg2 % 8;
    ang = tmp << 9;
    D_8013F8B8_type16ShotModel.unk60 = func_8002FC40(ang);
    D_8013F8B8_type16ShotModel.unk64 = func_8002FB70(ang);
    Matrix_FromDirXZ_80014824(&D_8013F8B8_type16ShotModel.unk60, D_8013F8B8_type16ShotModel.unk14);
    Model_PoseBones_800157A0(&D_8013F8B8_type16ShotModel, 3);
    Model_ProjectVerts_80016A80(&D_8013F8B8_type16ShotModel);
    Model_DrawEnvOrLit_80016EDC((UnkElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_8013F8B8_type16ShotModel);
    Zako_AddHitSphereNear_80058240(arg0, 0x32, arg1->vx, arg1->vy, arg1->vz, 1, 0x202);
}
