#include "ctx.h"
#include "cutscene.h"
#include "game.h"

typedef struct Struct80138DDC {
    u8 unk0;
    u8 unk1;
    u8 cmd;                             // packet byte 2: the command number, index into D_8013C21C_cmdHandlers
    u8 object;                          // packet byte 3: object index (Cutscene_GetObject_80139950)
} Struct80138DDC;

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_SetBoneMatrices_801397B8(void *, s32, s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, CutDrawParams *);
extern void Cutscene_CmdDrawBonedScaled_80137FE4(void);
extern CutDrawCmd D_8013C5C0_lastDrawCmd;
extern CutDrawParams D_8013C5C8_drawParams;
extern u8 D_800E7DC0_projVerts[];

extern Game D_800EC410_game;

// Command 31: command 2 (Cutscene_CmdDrawBonedScaled, recorded in D_8013C5C0_lastDrawCmd) with packet halfword 0 x 64 as the second draw parameter (D_8013C5C8_drawParams+2 -> scratchpad +0x3C4); bone data from packet +4.
void Cutscene_CmdDrawBonedScaledClut_80138DDC(Struct80138DDC *cmd, u16 *packet) {
    void *bones;
    s32 obj;

    bones = (void *)(packet + 2);
    obj = Cutscene_GetObject_80139950(cmd->object);
    D_8013C5C0_lastDrawCmd.handler = (void *)Cutscene_CmdDrawBonedScaled_80137FE4;
    D_8013C5C0_lastDrawCmd.args = bones;
    Cutscene_SetBoneMatrices_801397B8(bones, obj, 1);
    D_8013C5C8_drawParams.uvOffset = 0;
    D_8013C5C8_drawParams.clutOffset = *packet << 6;
    D_8013C5C8_drawParams.emitFlags = 2;
    D_8013C5C8_drawParams.unk6 = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
}
