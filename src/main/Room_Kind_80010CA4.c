#include "ctx.h"
#include "game.h"

extern RoomDef D_800A8290_rooms[];

// Kind of `room` (D_800A8290_rooms[room] +6), stored at D_800EC410_game+0x812A:
// 1 dinosaur rooms, 2 jungle, 3 both Buzz Attack races (timed, see
// Stage_IsTimed), ..., 10 city, 11 amusement park; 0xD selects a second STATUS page.
s16 Room_Kind_80010CA4(s32 room) {
    return D_800A8290_rooms[room].kind;
}
