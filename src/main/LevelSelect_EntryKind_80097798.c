#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s16 D_800B397A;
extern s16 D_800B397C;
extern s16 D_800B38B0[];

extern s32 Training_IsDone_800979C0(s32);
extern s32 Save_LevelStatus_80096660(s32);
extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Level_80010CC0(s32);
extern s32 Training_Pending_8009789C(s32);
extern s32 func_800965F4(s32);

s32 LevelSelect_EntryKind_80097798(s32 arg0, s32 arg1) {
    s16 temp;

    if ((Training_IsDone_800979C0(6) == 0) && (Save_LevelStatus_80096660(0x18) > 0) && (Room_Kind_80010CA4(arg0) != 3)) {
        D_800EC410_game.room = 0xFFFF;
        D_800B397A = arg1;
        D_800B397C = arg0;
        return 2;
    }
    if ((Save_LevelStatus_80096660(Room_Level_80010CC0(arg0)) == 2) && (arg1 == 0x800)) {
        return 3;
    }
    if (Training_Pending_8009789C(arg0) != 0) {
        return 2;
    }
    temp = D_800B38B0[Room_Kind_80010CA4(arg0)];
    if (temp == Room_Level_80010CC0(arg0)) {
        if (func_800965F4(arg0) == 0) {
            return 0;
        }
    }
    return 1;
}
