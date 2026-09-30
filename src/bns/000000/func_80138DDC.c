#include "ctx.h"
#include "game.h"

typedef struct Struct8013C5C8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct8013C5C8;

typedef struct Struct8013C5C0 {
    void (*unk0)(void);
    void *unk4;
} Struct8013C5C0;

typedef struct Struct80138DDC {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct80138DDC;

extern s32 Cutscene_GetObject_80139950(s32);
extern void Cutscene_SetBoneMatrices_801397B8(void *, s32, s32);
extern void Cutscene_DrawModel_8013BA20(void *, void *, s32, s16 *);
extern void Cutscene_CmdDrawBonedScaled_80137FE4(void);
extern Struct8013C5C0 D_8013C5C0_lastDrawCmd;
extern Struct8013C5C8 D_8013C5C8_drawParams;
extern u8 D_800E7DC0_projVerts[];

extern Game D_800EC410_game;

// Command 31: command 2 (Cutscene_CmdDrawBonedScaled, recorded in D_8013C5C0_lastDrawCmd) with packet halfword 0 x 64 as the second draw parameter (D_8013C5C8_drawParams+2 -> scratchpad +0x3C4); bone data from packet +4.
void func_80138DDC(Struct80138DDC *arg0, u16 *arg1) {
    void *temp_s0;
    s32 temp;

    temp_s0 = (void *)(arg1 + 2);
    temp = Cutscene_GetObject_80139950(arg0->unk3);
    D_8013C5C0_lastDrawCmd.unk0 = &Cutscene_CmdDrawBonedScaled_80137FE4;
    D_8013C5C0_lastDrawCmd.unk4 = temp_s0;
    Cutscene_SetBoneMatrices_801397B8(temp_s0, temp, 1);
    D_8013C5C8_drawParams.unk0 = 0;
    D_8013C5C8_drawParams.unk2 = *arg1 << 6;
    D_8013C5C8_drawParams.unk4 = 2;
    D_8013C5C8_drawParams.unk6 = 0;
    Cutscene_DrawModel_8013BA20(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, temp, &D_8013C5C8_drawParams.unk0);
}
