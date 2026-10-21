#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern s16 D_800B397A_trainingReturnPadRepeat;
extern s16 D_800B397C_trainingReturnRoom;
extern s16 D_800B38B0_briefingStageByKind[];

extern s32 Training_IsDone_800979C0(s32);
extern s32 Save_StageStatus_80096660(s32);
extern s32 Room_Kind_80010CA4(s32);
extern s32 Room_Stage_80010CC0(s32);
extern s32 Training_Pending_8009789C(s32);
extern s32 Save_EraBriefed_800965F4(s32);

s32 LevelSelect_EntryKind_80097798(s32 room, s32 padRepeat) {
    s16 level;

    if ((Training_IsDone_800979C0(6) == 0) && (Save_StageStatus_80096660(0x18) > 0) && (Room_Kind_80010CA4(room) != 3)) {
        D_800EC410_game.room = 0xFFFF;
        D_800B397A_trainingReturnPadRepeat = padRepeat;
        D_800B397C_trainingReturnRoom = room;
        return 2;
    }

    if ((Save_StageStatus_80096660(Room_Stage_80010CC0(room)) == 2) && (padRepeat == 0x800)) {
        return 3;
    }

    if (Training_Pending_8009789C(room) != 0) {
        return 2;
    }

    level = D_800B38B0_briefingStageByKind[Room_Kind_80010CA4(room)];
    if (level == Room_Stage_80010CC0(room)) {
        if (Save_EraBriefed_800965F4(room) == 0) {
            return 0;
        }
    }

    return 1;
}
