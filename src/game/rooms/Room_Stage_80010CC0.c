#include "ctx.h"
#include "game.h"

extern RoomDef D_800A8290_rooms[];

// Level number of `room` (D_800A8290_rooms[room] +4): room 1 -> 1 (Ancient
// Plain), 6 -> 4 (Jungle River), 19 -> 7 and 36 -> 14 (the Buzz Attack races).
s16 Room_Stage_80010CC0(s32 room) {
    return D_800A8290_rooms[room].stage;
}
