// save_coin.c: the save's list of rooms whose coin has been taken (Save_GetCoinTable, up to 0x80
// entries, 0xFF-terminated), 0x80084990-0x80084B28, Save_ClearCoins .. Save_CountCoins in address
// order. One of the developers' original files, recovered from the link layout: nop padding closes
// the text on both sides (2 words after Room_EmptyStub, 2 before Projectiles_Init at 0x80084B30);
// no data of its own (build/tu-map/main.tsv).
#include "ctx.h"
#include "game.h"

// One entry of the coin list.
typedef struct CoinEntry {
    u8 room;                            // room whose coin was taken; 0xFF ends
    u8 unk1;                            // set 1 when a room is added, 0 by Save_ClearCoins; no reader found
} CoinEntry;

extern Game D_800EC410_game;
extern CoinEntry *Save_GetCoinTable_800963C8(void);

void Save_ClearCoins_80084990(void) {
    s32 i;
    CoinEntry *p;

    p = Save_GetCoinTable_800963C8();

    for (i = 0; i < 0x80; i++) {
        p[i].room = 0xFF;
        p[i].unk1 = 0;
    }
}

// True if `room` is in the save's list of rooms whose coin has been taken
// (up to 0x80 entries, 0xFF-terminated). Callers: Items_SpawnRoom (skips item type 4 in
// those rooms), Save_AddRoomCoin and Save_StageCoins.
s32 Save_RoomCoinTaken_800849D4(s32 room) {
    CoinEntry *p;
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

void Save_AddRoomCoin_80084A34(u16 room) {
    CoinEntry *base;
    s32 i;

    base = Save_GetCoinTable_800963C8();

    if ((D_800EC410_game.coins < 0x7F) && (Save_RoomCoinTaken_800849D4(room & 0xFFFF) == 0)) {
        for (i = 0; i < 0x7F; i++) {
            if (base[i].room == 0xFF) {
                base[i].room = room;
                base[i].unk1 = 1;
                base[i + 1].room = 0xFF;
                return;
            }
        }
    }
}

int Save_CountCoins_80084AD4(void) {
    unsigned char *result = (unsigned char *)Save_GetCoinTable_800963C8();
    int count = 0;
    int i = count;
    int terminator = 0xFF;
    unsigned char *entry = result;

    for (; i < 128; i++, entry += 2) {
        if (entry[0] == terminator)
            break;
        count++;
    }

    return count;
}
