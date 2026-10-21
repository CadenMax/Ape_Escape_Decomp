#include "ctx.h"

typedef struct Struct80084990 {
    u8 room;                            // room whose coin was taken; 0xFF ends
    u8 unk1;
} Struct80084990;

extern Struct80084990 *Save_GetCoinTable_800963C8(void);

// True if `room` is in the save's list of rooms whose coin has been taken
// (up to 0x80 entries, 0xFF-terminated). Callers: Items_SpawnRoom (skips item type 4 in
// those rooms), Save_AddRoomCoin and Save_StageCoins.
s32 Save_RoomCoinTaken_800849D4(s32 room) {
    Struct80084990 *p;
    s32 i;

    p = Save_GetCoinTable_800963C8();

    for (i = 0; i < 0x80; i++) {
        if (p[i].room == 0xFF) {
            break;
        }

        if (p[i].room == (room & 0xFFFF)) {
            return 1;
        }
    }

    return 0;
}
