// Was globalLamp_MonkeyDetect, after the Archipelago randomiser's labels for the two addresses it
// patches inside this function (globalLamp_MonkeyDetect2/1 at +92 and +96: USA 0x80097560/64, PAL 0x80097640/44).
// Renamed by the 2026-10-08 code audit for what the body does.
//
// Loops every room in the level (D_800EC410_game.roomCount) x 8 monkey slots and counts those whose
// state byte satisfies (u32)(state - 2) < 2, i.e. state 2 or 3: the live slots D_800E55C0_monkeys for
// the current room, Room_MonkeyStates_80097F68 for the others. In the live slots Monkey_Think sets 3 on
// a net hit and 2 when the monkey is removed; a net catch was seen going 4 -> 3 -> 2 in the running game.
//
#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Monkey D_800E55C0_monkeys[8];
extern Game D_800EC410_game;
extern s32 Stage_FirstRoom_8009772C(s32);
extern s32 Room_Stage_80010CC0(s32);
extern u8 *Room_MonkeyStates_80097F68(s32, s32 *);

s32 Stage_CountCaughtMonkeys_800975E4(void) {
    s32 monkeyCount[2];
    s32 count;
    s32 i;
    s32 j;
    s32 base;
    u8 *states;

    count = 0;
    base = Stage_FirstRoom_8009772C(Room_Stage_80010CC0(D_800EC410_game.room));

    for (i = 0; i < (s32) D_800EC410_game.roomCount; i++) {
        if (D_800EC410_game.room == base + i) {
            for (j = 0; j < 8; j++) {
                if ((u32) (D_800E55C0_monkeys[j].state - 2) < 2U) {
                    count++;
                }
            }
        } else {
            states = Room_MonkeyStates_80097F68(base + i, monkeyCount);

            for (j = 0; j < 8; j++) {
                if ((u32) (states[j] - 2) < 2U) {
                    count++;
                }
            }
        }
    }

    return count;
}
