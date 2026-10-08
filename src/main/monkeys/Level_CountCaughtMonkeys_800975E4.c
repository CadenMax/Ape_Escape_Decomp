// Was globalLamp_MonkeyDetect, after the Archipelago randomiser's labels for the two addresses it
// patches inside this function (globalLamp_MonkeyDetect1/2, at +92 and +96). Renamed by the
// 2026-10-08 code audit for what the body does; "Caught" (status 2 or 3) is not yet checked in game.
//
// A Monkey Lamp is a real Ape Escape mechanic: a light that opens a door once
// enough monkeys are caught in a level. Eight levels have one (Crabby Beach,
// Dark Ruins, Crumbling Castle, City Park, Specter's Factory, TV Tower lobby
// and tank, Monkey Madness).
//
// What the body demonstrably does, independent of the name: loops every room
// in the level (D_800EC410_game.roomCount) x 8 monkey slots and counts those whose
// status byte satisfies (u32)(status - 2) < 2, i.e. status 2 or 3. The
// randomiser's caughtStatus enum is Unloaded=0, OutOfRender=1, PrevCaught=2,
// Caught=3, Uncaught=4 -- so the test selects exactly PrevCaught and Caught.
//
#include "ctx.h"
#include "monkey.h"
#include "game.h"

extern Monkey D_800E55C0_monkeys[8];
extern Game D_800EC410_game;
extern s32 Level_FirstRoom_8009772C(s32);
extern s32 Room_Level_80010CC0(s32);
extern u8 *Room_MonkeyStates_80097F68(s32, s32 *);

s32 Level_CountCaughtMonkeys_800975E4(void) {
    s32 monkeyCount[2];
    s32 count;
    s32 i;
    s32 j;
    s32 base;
    u8 *states;

    count = 0;
    base = Level_FirstRoom_8009772C(Room_Level_80010CC0(D_800EC410_game.room));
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
