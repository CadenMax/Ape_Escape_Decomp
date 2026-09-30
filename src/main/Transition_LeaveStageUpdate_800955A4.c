#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern s16 D_800B38A0;
extern s16 D_800B38A2;

extern void Game_Transition_8005D130(s32 a0, s32 a1, s32 a2);
extern void Player_WarpToEntrance_80032D58(s32 arg0, s32 arg1, s32 arg2);

s32 Transition_LeaveStageUpdate_800955A4(void) {
    s16 temp;

    Player_WarpToEntrance_80032D58(1, (s16)D_800EC410.room, 1);
    switch (D_800B38A2) {
    case 0:
        D_800B38A2 = 2;
        D_800B38A0 = 0x50;
        break;
    case 2:
        temp = D_800B38A0 - 1;
        D_800B38A0 = temp;
        if (temp < 0) {
            D_800B38A2 = 4;
        }
        break;
    case 4:
        Game_Transition_8005D130(0x14, (u16) D_800EC410.room, (u16) D_800EC410.entrance);
        break;
    }
    return 0;
}
