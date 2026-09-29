#include "ctx.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
} Struct800A8290;

extern Struct800A8290 D_800A8290_rooms[];

// Level number of room `arg0` (D_800A8290_rooms[arg0] +4): room 1 -> 1 (Ancient
// Plain), 6 -> 4 (Jungle River), 19 -> 7 and 36 -> 14 (the Buzz Attack races).
s16 Room_Level_80010CC0(s32 arg0) {
    return D_800A8290_rooms[arg0].unk4;
}
