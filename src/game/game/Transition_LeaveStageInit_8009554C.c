#include "ctx.h"
#include "game.h"

extern u16 D_800B38A0_leaveStageTimer;
extern u16 D_800B38A2_leaveStageState;

extern Game D_800EC410_game;

extern void Player_WarpToEntrance_80032D58(s32 arg0, s32 arg1, s32 arg2);
extern void Camera_StartLeaveStageShot_8004BC7C(void);

s32 Transition_LeaveStageInit_8009554C(void) {
    D_800B38A0_leaveStageTimer = 0x50;
    D_800B38A2_leaveStageState = 0;
    D_800EC410_game.freezeFlags = 0;
    Player_WarpToEntrance_80032D58(1, (s16)D_800EC410_game.room, 1);
    Camera_StartLeaveStageShot_8004BC7C();
    return 0;
}
