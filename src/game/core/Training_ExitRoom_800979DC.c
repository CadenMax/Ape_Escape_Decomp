#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800B397C_trainingReturnRoom;
extern s16 D_800B397A_trainingReturnPadRepeat;

extern s32 LevelSelect_EntryKind_80097798(s16, s16);

s32 Training_ExitRoom_800979DC(void) {
    switch (D_800EC410_game.room) {
    case 98:
        D_800EC410_game.room = 2;
        D_800EC410_game.gameMode = 10;
        break;
    case 92:
        D_800EC410_game.room = 6;
        D_800EC410_game.gameMode = 8;
        break;
    case 93:
        D_800EC410_game.room = 15;
        D_800EC410_game.gameMode = 10;
        break;
    case 94:
        D_800EC410_game.room = 20;
        D_800EC410_game.gameMode = 8;
        break;
    case 95:
        D_800EC410_game.room = D_800B397C_trainingReturnRoom;

        if (LevelSelect_EntryKind_80097798(D_800B397C_trainingReturnRoom, D_800B397A_trainingReturnPadRepeat) == 3) {
            D_800EC410_game.gameMode = 0x12;
        } else {
            D_800EC410_game.gameMode = 0xA;
        }
        break;
    case 96:
        D_800EC410_game.room = 30;
        D_800EC410_game.gameMode = 10;
        break;
    case 97:
        D_800EC410_game.room = 53;
        D_800EC410_game.gameMode = 8;
        break;
    }

    return 0;
}
