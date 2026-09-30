#include "ctx.h"
#include "game.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 unk2;
    u8 pad4[0x2];
    s16 unk6;
    u8 pad8[0x6];
    s16 unkE;
} Arg;

extern Game D_800EC410_game;
extern s32 D_800EC2CC_playerPosZ;

extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_StartBGM_80087534(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void func_8009B890(s32);

s32 Gimmick_FightCutscenesUpdate_80140278(Arg *arg0) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            arg0->unk2 = 1;
            arg0->unk6 = 0;
            Sound_SetBGMVolume_80086488(2, 0x28);
            func_8009B890(2);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            arg0->unk2 = 3;
            arg0->unkE = 0;
        }
        break;
    case 2:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            arg0->unk2 = 3;
            arg0->unkE = 0;
        }
        break;
    case 3:
        if (arg0->unkE != 0) {
            arg0->unk2 = 4;
            Sound_StopAndUnload_800870A8(2);
            func_8009B890(3);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->unk2 = 5;
            Sound_StartBGM_80087534();
        }
        break;
    case 5:
        break;
    }
    return 0;
}
