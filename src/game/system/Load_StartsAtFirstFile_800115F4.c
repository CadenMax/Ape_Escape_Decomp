#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800A85FC_firstFileRooms[];

// True when transitionReq != 0xB and rooms from and to are both in the 0xFF-terminated list D_800A85FC_firstFileRooms: the room load then starts at file-list entry 0 (+0) instead of entry 1 (+8), and Game_Transition unloads sound bank 1 first.
s32 Load_StartsAtFirstFile_800115F4(s16 from, s16 to) {
    s32 count;
    s32 i;

    if (D_800EC410_game.transitionReq.b == 0xB) {
        return 0;
    }

    count = 0;
    i = 0;
    while (D_800A85FC_firstFileRooms[i] != 0xFF) {
        if (D_800A85FC_firstFileRooms[i] == from) {
            count++;
            break;
        }

        i++;
    }

    if (count == 0) {
        return 0;
    }

    i = 0;
    while (D_800A85FC_firstFileRooms[i] != 0xFF) {
        if (D_800A85FC_firstFileRooms[i] == to) {
            return 1;
        }

        i++;
    }

    return 0;
}
