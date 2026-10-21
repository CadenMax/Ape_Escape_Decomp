#include "ctx.h"
#include "game.h"

typedef struct {
    u8 unk0[0xA];
    u8 type;                            // item type; 0 = free slot
    u8 unkB[0xD];
} Struct800BF060;

extern Game D_800EC410_game;
extern Struct800BF060 D_800BF060_items[];
extern u8 D_800BF398_itemFromRoom[];
extern s32 D_800BF378_itemsCollected[];
extern char D_800A6240_strItemSightOverflow[];

extern s32 Stage_FirstRoom_8009772C(s32);
extern void printf(char *);

// On leaving a room (Room_StoreStateOnExit): stores a 32-bit mask in
// D_800BF378_itemsCollected[sight_idx] with bit i set when item slot i
// (D_800BF060_items) is empty or did not come from the room's item file.
void Items_StoreCollected_800848BC(void) {
    s32 idx;
    s32 i;
    s32 bits;

    idx = D_800EC410_game.room - Stage_FirstRoom_8009772C(D_800EC410_game.stage);
    if (idx >= 8) {
        printf(D_800A6240_strItemSightOverflow);
        idx = 0;
    }

    bits = 0;

    for (i = 0x1F; i >= 0; i--) {
        bits <<= 1;

        if ((D_800BF060_items[i].type == 0) || (D_800BF398_itemFromRoom[i] == 0)) {
            bits |= 1;
        }
    }

    D_800BF378_itemsCollected[idx] = bits;
}
