#include "ctx.h"

typedef struct {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB[0xD];
} Struct800BF060;

typedef struct {
    u8 pad[0x812C];
    u16 unk812C;
    u16 unk812E;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Struct800BF060 D_800BF060_items[];
extern u8 D_800BF398[];
extern s32 D_800BF378_itemsCollected[];
extern char D_800A6240[];

extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(char *);

// On leaving a room: records which of its 32 pickups (D_800BF060_items) are gone
// as a bit mask in D_800BF378_itemsCollected[sight_idx].
void Items_StoreCollected_800848BC(void) {
    s32 idx;
    s32 i;
    s32 bits;

    idx = D_800EC410.unk812E - Level_FirstRoom_8009772C(D_800EC410.unk812C);
    if (idx >= 8) {
        func_800A3800(D_800A6240);
        idx = 0;
    }
    bits = 0;
    for (i = 0x1F; i >= 0; i--) {
        bits <<= 1;
        if ((D_800BF060_items[i].unkA == 0) || (D_800BF398[i] == 0)) {
            bits |= 1;
        }
    }
    D_800BF378_itemsCollected[idx] = bits;
}
