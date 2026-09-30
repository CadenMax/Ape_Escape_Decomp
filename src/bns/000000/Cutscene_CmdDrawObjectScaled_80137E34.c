#include "ctx.h"
#include "game.h"

/* Preserve the intermediate settings writes before the reset. */
typedef struct Struct8013C5C8 {
    volatile s16 unk0;
    volatile s16 unk2;
    volatile s16 unk4;
    volatile s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void *unk0;
    void *unk4;
} Struct8013C5C0;

typedef struct StructArg0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} StructArg0;

typedef struct StructInner {
    s16 unk0;
    u16 unk2;
} StructInner;

typedef struct Struct800EC060 {
    u8 pad0[0x20];
    u8 unk20;
    u8 unk21;
    u8 unk22;
} Struct800EC060;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern Struct8013C5C0 D_8013C5C0_lastDrawCmd;
extern Struct8013C5C8 D_8013C5C8_drawParams;
extern Game D_800EC410_game;
extern Struct800EC060 D_800EC060_roomGrid;

extern StructInner **Cutscene_GetObject_80139950(s32);
extern s32 Cutscene_GetObjectFlags_80139E64(s32);
extern void Cutscene_BuildMatrix_801396E4(MATRIX *, s16 *, s32);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(StructInner **, MATRIX *, MATRIX *);
extern void func_80031600(s32, s32, s32);
extern void Cutscene_DrawModel_8013BA20(void *, MATRIX *, StructInner **, Struct8013C5C8 *);

void Cutscene_CmdDrawObjectScaled_80137E34(StructArg0 *cmd, s16 *args) {
    MATRIX mtx;
    StructInner **obj;

    obj = Cutscene_GetObject_80139950(cmd->unk3);
    D_8013C5C0_lastDrawCmd.unk0 = (void *)Cutscene_CmdDrawObjectScaled_80137E34;
    D_8013C5C0_lastDrawCmd.unk4 = args;
    Cutscene_BuildMatrix_801396E4(&mtx, args, 1);
    func_8002FF70(&D_800E7980_viewMatrix, &mtx, &mtx);
    RoomModel_Project_8001610C(obj, &mtx, &D_800E7DC0_projVerts);
    D_8013C5C8_drawParams.unk0 = 4;
    D_8013C5C8_drawParams.unk4 = 1;
    D_8013C5C8_drawParams.unk2 = 0;
    D_8013C5C8_drawParams.unk6 = 2;
    D_8013C5C8_drawParams.unk0 = 0;
    D_8013C5C8_drawParams.unk2 = 0;
    D_8013C5C8_drawParams.unk4 = 0;
    D_8013C5C8_drawParams.unk6 = 0;
    if (Cutscene_GetObjectFlags_80139E64(cmd->unk3) & 1) {
        func_80031600(0xFF, 0xFF, 0xFF);
        Cutscene_DrawModel_8013BA20(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[((*obj)->unk2 & 0xF) * 4], &D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
        func_80031600(D_800EC060_roomGrid.unk20, D_800EC060_roomGrid.unk21, D_800EC060_roomGrid.unk22);
    } else {
        Cutscene_DrawModel_8013BA20(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[((*obj)->unk2 & 0xF) * 4], &D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
    }
}
