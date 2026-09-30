#include "ctx.h"
#include "game.h"

typedef struct UnkArg801382D4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkArg801382D4;

typedef struct Struct8013C5C0 {
    void (*unk0)();
    s32 unk4;
} Struct8013C5C0;

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];
extern Struct8013C5C0 D_8013C5C0_lastDrawCmd;
extern Struct8013C5C8 D_8013C5C8_drawParams;

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_SetBoneMatrices_801397B8(s32, s32, s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, Struct8013C5C8 *);

void Cutscene_CmdDrawBoned_801382D4(UnkArg801382D4 *arg0, s32 arg1) {
    s32 temp;

    temp = Cutscene_GetObject_80139950(arg0->unk3);
    D_8013C5C0_lastDrawCmd.unk0 = Cutscene_CmdDrawBoned_801382D4;
    D_8013C5C0_lastDrawCmd.unk4 = arg1;
    Cutscene_SetBoneMatrices_801397B8(arg1, temp, 0);
    D_8013C5C8_drawParams.unk0 = 0;
    D_8013C5C8_drawParams.unk2 = 0;
    D_8013C5C8_drawParams.unk4 = 2;
    D_8013C5C8_drawParams.unk6 = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, temp, &D_8013C5C8_drawParams);
}
