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

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(char *);

// On leaving a room: records which of its 32 pickups (D_800BF060_items) are gone
// as a bit mask in D_800BF378_itemsCollected[sight_idx].
void Items_StoreCollected_800848BC(void) {
    s32 idx;
    s32 i;
    s32 bits;

    idx = D_800EC410_game.room - Level_FirstRoom_8009772C(D_800EC410_game.level);
    if (idx >= 8) {
        func_800A3800(D_800A6240_strItemSightOverflow);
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
