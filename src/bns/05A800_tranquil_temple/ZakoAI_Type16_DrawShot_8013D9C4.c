#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk00[0x14];
    s32 boneMats;                       // 0x14 object header boneMats
    u8 unk18[0xC];
    s32 posX;                           // 0x24 position
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 unk30[0x30];
    s16 dirX;                           // 0x60 dir.vx
    s16 unk62;
    s16 dirZ;                           // 0x64 dir.vz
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

void ZakoAI_Type16_DrawShot_8013D9C4(s32 owner, SVECTOR *pos, s16 timer) {
    s16 spin;
    s32 angle;

    D_8013F8B8_type16ShotModel.posX = pos->vx;
    D_8013F8B8_type16ShotModel.posY = pos->vy;
    D_8013F8B8_type16ShotModel.posZ = pos->vz;
    if (Obj_IsOffscreen_80051430(&D_8013F8B8_type16ShotModel.posX, 0, 0) != 0) {
        return;
    }
    spin = timer % 8;
    angle = spin << 9;
    D_8013F8B8_type16ShotModel.dirX = func_8002FC40(angle);
    D_8013F8B8_type16ShotModel.dirZ = func_8002FB70(angle);
    Matrix_FromDirXZ_80014824(&D_8013F8B8_type16ShotModel.dirX, D_8013F8B8_type16ShotModel.boneMats);
    Model_PoseBones_800157A0(&D_8013F8B8_type16ShotModel, 3);
    Model_ProjectVerts_80016A80(&D_8013F8B8_type16ShotModel);
    Model_DrawEnvOrLit_80016EDC((UnkElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_8013F8B8_type16ShotModel);
    Zako_AddHitSphereNear_80058240(owner, 0x32, pos->vx, pos->vy, pos->vz, 1, 0x202);
}
