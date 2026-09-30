#include "ctx.h"
#include "game.h"

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void *unk0;
    void *unk4;
} Struct8013C5C0;

typedef struct UnkArg80138F54 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg80138F54;

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, void *);
extern void Cutscene_CopyBoneMatrices_80139888(void *, s32);
extern void Cutscene_CmdDrawBonedMatrix_8013864C(void);
extern Struct8013C5C0 D_8013C5C0_lastDrawCmd;
extern Struct8013C5C8 D_8013C5C8_drawParams;
extern u8 D_800E7DC0_projVerts[];
extern Game D_800EC410_game;

// Command 33: command 16 (Cutscene_CmdDrawBonedMatrix, ready bone matrices) with packet halfword 0 x 64 as the second draw parameter (D_8013C5C8_drawParams+2 -> scratchpad +0x3C4).
void Cutscene_CmdDrawBonedMatrixClut_80138F54(UnkArg80138F54 *cmd, u16 *packet) {
    s32 obj;
    void *bones;

    bones = packet + 2;
    obj = Cutscene_GetObject_80139950(cmd->unk3);
    D_8013C5C0_lastDrawCmd.unk0 = (void *)Cutscene_CmdDrawBonedMatrix_8013864C;
    D_8013C5C0_lastDrawCmd.unk4 = bones;
    Cutscene_CopyBoneMatrices_80139888(bones, obj);
    D_8013C5C8_drawParams.unk0 = 0;
    D_8013C5C8_drawParams.unk2 = *packet << 6;
    D_8013C5C8_drawParams.unk4 = 2;
    D_8013C5C8_drawParams.unk6 = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj, &D_8013C5C8_drawParams);
}
