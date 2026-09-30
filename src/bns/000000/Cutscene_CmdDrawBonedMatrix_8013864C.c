#include "ctx.h"
#include "game.h"

typedef struct UnkArg8013864C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg8013864C;

typedef struct Unk8013C5C0 {
    void (*unk0)(UnkArg8013864C *, void *);
    void *unk4;
} Unk8013C5C0;

extern Unk8013C5C0 D_8013C5C0_lastDrawCmd;
extern s16 D_8013C5C8_drawParams[4];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_CopyBoneMatrices_80139888(void *, s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, s16 *);

void Cutscene_CmdDrawBonedMatrix_8013864C(UnkArg8013864C *arg0, void *arg1) {
    s32 temp;

    temp = Cutscene_GetObject_80139950(arg0->unk3);
    D_8013C5C0_lastDrawCmd.unk0 = Cutscene_CmdDrawBonedMatrix_8013864C;
    D_8013C5C0_lastDrawCmd.unk4 = arg1;
    Cutscene_CopyBoneMatrices_80139888(arg1, temp);
    D_8013C5C8_drawParams[0] = 0;
    D_8013C5C8_drawParams[1] = 0;
    D_8013C5C8_drawParams[2] = 2;
    D_8013C5C8_drawParams[3] = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, temp, D_8013C5C8_drawParams);
}
