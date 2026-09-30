#include "ctx.h"
#include "game.h"

typedef struct Arg {
    u8 pad0[0x2];
    s16 unk2;
} Arg;

extern Game D_800EC410_game;
extern s32 D_800EC2CC_playerPosZ;
extern u16 D_800E6A7E_zako0Status;

extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_StartBGM_80087534(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void func_8009B890(s32);
extern void TVTower_Boss_Start_80140760(void);
extern void Game_Transition_8005D130(s32, s32, s32);

// Room 0x44 event: intro cutscene 0 when Spike reaches z -0x7FF, starts the boss, then cutscene 1 and Game_Transition(0x12) after the boss dies.
s32 Gimmick_BossEventUpdate_8013D014(Arg *arg0) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }
    switch (arg0->unk2) {
    case 0:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            func_8009B890(0);
            arg0->unk2 = 1;
            Sound_StopAndUnload_800870A8(2);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->unk2 = 3;
            TVTower_Boss_Start_80140760();
            Sound_StartBGM_80087534();
        }
        break;
    case 2:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            arg0->unk2 = 3;
            TVTower_Boss_Start_80140760();
        }
        break;
    case 3:
        if (D_800E6A7E_zako0Status == 1) {
            func_8009B890(1);
            arg0->unk2 = 4;
            Sound_StopAndUnload_800870A8(2);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            arg0->unk2 = 5;
            Sound_StartBGM_80087534();
            Game_Transition_8005D130(0x12, D_800EC410_game.room, D_800EC410_game.entrance);
        }
        break;
    case 5:
        break;
    }
    return 0;
}
