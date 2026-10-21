#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s16 D_800B38A0_leaveStageTimer;
extern s16 D_800B38A2_leaveStageState;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Player_WarpToEntrance_80032D58(s32 arg0, s32 arg1, s32 arg2);

s32 Transition_LeaveStageUpdate_800955A4(void) {
    s16 timer;

    Player_WarpToEntrance_80032D58(1, (s16)D_800EC410_game.room, 1);

    switch (D_800B38A2_leaveStageState) {
    case 0:
        D_800B38A2_leaveStageState = 2;
        D_800B38A0_leaveStageTimer = 0x50;
        break;
    case 2:
        timer = D_800B38A0_leaveStageTimer - 1;
        D_800B38A0_leaveStageTimer = timer;

        if (timer < 0) {
            D_800B38A2_leaveStageState = 4;
        }
        break;
    case 4:
        Game_Transition_8005D130(0x14, (u16) D_800EC410_game.room, (u16) D_800EC410_game.entrance);
        break;
    }

    return 0;
}
