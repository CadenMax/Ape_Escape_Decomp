#include "ctx.h"
#include "cutscene.h"
#include "game.h"

typedef struct UnkArg8013864C {
    u8 unk0;
    u8 unk1;
    u8 cmd;                             // packet byte 2: the command number, index into D_8013C21C_cmdHandlers
    u8 object;                          // packet byte 3: object index (Cutscene_GetObject_80139950)
} UnkArg8013864C;

extern CutDrawCmd D_8013C5C0_lastDrawCmd;
extern CutDrawParams D_8013C5C8_drawParams;
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_ComposeBoneMatrices_80139888(void *, s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, CutDrawParams *);

void Cutscene_CmdDrawBonedMatrix_8013864C(UnkArg8013864C *cmd, void *args) {
    s32 obj;

    obj = Cutscene_GetObject_80139950(cmd->object);
    D_8013C5C0_lastDrawCmd.handler = (void *)Cutscene_CmdDrawBonedMatrix_8013864C;
    D_8013C5C0_lastDrawCmd.args = args;
    Cutscene_ComposeBoneMatrices_80139888(args, obj);
    D_8013C5C8_drawParams.uvOffset = 0;
    D_8013C5C8_drawParams.clutOffset = 0;
    D_8013C5C8_drawParams.emitFlags = 2;
    D_8013C5C8_drawParams.unk6 = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
}
