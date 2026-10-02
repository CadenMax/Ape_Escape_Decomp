#include "ctx.h"
#include "cutscene.h"
#include "roomgrid.h"
#include "game.h"

typedef struct StructArg0 {
    u8 unk0;
    u8 unk1;
    u8 cmd;                             // packet byte 2: the command number, index into D_8013C21C_cmdHandlers
    u8 object;                          // packet byte 3: object index (Cutscene_GetObject_80139950)
} StructArg0;

typedef struct StructInner {
    s16 unk0;
    u16 flagsHi;                        // bits 16-31 of the model header word (the word RoomModel_Bind_80015C54 calls flags); bits 0-3 pick the OT entry (n * 4), as RoomModels_Draw_80016F54 does with (w >> 12) & 0xF0
} StructInner;

extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800E7DC0_projVerts;
extern CutDrawCmd D_8013C5C0_lastDrawCmd;
// volatile: preserve the intermediate settings writes before the reset.
extern volatile CutDrawParams D_8013C5C8_drawParams;
extern Game D_800EC410_game;

extern StructInner **Cutscene_GetObject_80139950(s32);
extern s32 Cutscene_GetObjectFlags_80139E64(s32);
extern void Cutscene_BuildMatrix_801396E4(MATRIX *, s16 *, s32);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void RoomModel_Project_8001610C(StructInner **, MATRIX *, MATRIX *);
extern void func_80031600(s32, s32, s32);
extern void Cutscene_DrawModel_8013BA20(void *, MATRIX *, StructInner **, volatile CutDrawParams *);

void Cutscene_CmdDrawObjectScaled_80137E34(StructArg0 *cmd, s16 *args) {
    MATRIX mtx;
    StructInner **obj;

    obj = Cutscene_GetObject_80139950(cmd->object);
    D_8013C5C0_lastDrawCmd.handler = (void *)Cutscene_CmdDrawObjectScaled_80137E34;
    D_8013C5C0_lastDrawCmd.args = args;
    Cutscene_BuildMatrix_801396E4(&mtx, args, 1);
    func_8002FF70(&D_800E7980_viewMatrix, &mtx, &mtx);
    RoomModel_Project_8001610C(obj, &mtx, &D_800E7DC0_projVerts);
    D_8013C5C8_drawParams.uvOffset = 4;
    D_8013C5C8_drawParams.emitFlags = 1;
    D_8013C5C8_drawParams.clutOffset = 0;
    D_8013C5C8_drawParams.unk6 = 2;
    D_8013C5C8_drawParams.uvOffset = 0;
    D_8013C5C8_drawParams.clutOffset = 0;
    D_8013C5C8_drawParams.emitFlags = 0;
    D_8013C5C8_drawParams.unk6 = 0;
    if (Cutscene_GetObjectFlags_80139E64(cmd->object) & 1) {
        func_80031600(0xFF, 0xFF, 0xFF);
        Cutscene_DrawModel_8013BA20(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[((*obj)->flagsHi & 0xF) * 4], &D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
        func_80031600(D_800EC060_roomGrid.backColour.r, D_800EC060_roomGrid.backColour.g, D_800EC060_roomGrid.backColour.b);
    } else {
        Cutscene_DrawModel_8013BA20(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[((*obj)->flagsHi & 0xF) * 4], &D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
    }
}
