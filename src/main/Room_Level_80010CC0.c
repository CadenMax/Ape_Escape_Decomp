#include "ctx.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
} Struct800A8290;

extern Struct800A8290 D_800A8290_rooms[];

// Level number of `room` (D_800A8290_rooms[room] +4): room 1 -> 1 (Ancient
// Plain), 6 -> 4 (Jungle River), 19 -> 7 and 36 -> 14 (the Buzz Attack races).
s16 Room_Level_80010CC0(s32 room) {
    return D_800A8290_rooms[room].unk4;
}
