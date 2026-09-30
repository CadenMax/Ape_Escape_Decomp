#include "ctx.h"
#include "game.h"

extern u16 D_800B38A0;
extern u16 D_800B38A2;

extern Game D_800EC410;

extern void Player_WarpToEntrance_80032D58(s32 arg0, s32 arg1, s32 arg2);
extern void Camera_StartLeaveStageShot_8004BC7C(void);

s32 Transition_LeaveStageInit_8009554C(void) {
    D_800B38A0 = 0x50;
    D_800B38A2 = 0;
    D_800EC410.freezeFlags = 0;
    Player_WarpToEntrance_80032D58(1, (s16)D_800EC410.room, 1);
    Camera_StartLeaveStageShot_8004BC7C();
    return 0;
}
