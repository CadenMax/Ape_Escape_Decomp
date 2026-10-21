#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Monkey D_800E55C0_monkeys[8];
extern Game D_800EC410_game;
extern u16 D_800E00A0_roomMonkeyCounts[];

extern s32 Room_Stage_80010CC0(s32);
extern s32 Stage_FirstRoom_8009772C(s32);

// Writes to *outCount how many of this room's monkeys (D_800E55C0_monkeys[8]) are in
// state 2 or 3, and returns whether that count reaches the room's monkey count
// D_800E00A0_roomMonkeyCounts[room - level's first room] (Archipelago labels this area "local lamp"). State 3 was seen
// at the moment of a capture in PCSX-Redux (roaming monkeys read 4).
s32 Monkey_RoomCaughtCheck_80097534(s32 *outCount) {
    s32 count;
    s32 i;
    s16 idx;

    count = 0;

    for (i = 0; i < 8; i++) {
        if ((u32) (D_800E55C0_monkeys[i].state - 2) < 2U) {
            count++;
        }
    }

    *outCount = count;
    idx = D_800EC410_game.room - Stage_FirstRoom_8009772C(Room_Stage_80010CC0(D_800EC410_game.room));
    return count >= (s32) D_800E00A0_roomMonkeyCounts[idx];
}
