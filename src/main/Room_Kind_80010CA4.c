#include "ctx.h"

typedef struct {
    s8 pad[6];
    s16 unk6;
} Struct_D_800A8290;

extern Struct_D_800A8290 D_800A8290_rooms[];

// Kind of room `arg0` (D_800A8290_rooms[arg0] +6), stored at D_800EC410_game+0x812A:
// 1 dinosaur rooms, 2 jungle, 3 both Buzz Attack races (timed, see
// Stage_IsTimed), ..., 10 city, 11 amusement park; 0xD selects a second STATUS page.
s16 Room_Kind_80010CA4(s32 arg0) {
    return D_800A8290_rooms[arg0].unk6;
}
