#include "ctx.h"
#include "game.h"

extern RoomDef D_800A8290_rooms[];

// Kind of `room` (D_800A8290_rooms[room] +6), stored at D_800EC410_game+0x812A:
// 3 makes the stage timed (Stage_IsTimed); 0xD makes the pause STATUS page use Pause_HubStatusScreen_80082ACC.
s16 Room_Kind_80010CA4(s32 room) {
    return D_800A8290_rooms[room].kind;
}
