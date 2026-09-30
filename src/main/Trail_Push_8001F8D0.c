#include "ctx.h"

typedef struct {
    u8 b[8];
} Buf8;

typedef struct {
    Buf8 lo;
    Buf8 hi;
    s32 unk10;
} Item;

typedef struct {
    s32 count;
    Item items[12];
} Pool;

typedef struct {
    u8 pad[0x34];
    Buf8 lo;
    Buf8 hi;
} Src;

extern Pool D_800B8B70_trail;
extern Src D_800F51E0_gadgets;

void Trail_Push_8001F8D0(void) {
    s32 idx;

    idx = (D_800B8B70_trail.count + 1) % 12;
    D_800B8B70_trail.items[idx].lo = D_800F51E0_gadgets.lo;
    D_800B8B70_trail.items[idx].hi = D_800F51E0_gadgets.hi;
    D_800B8B70_trail.items[idx].unk10 = 0xFF;
    D_800B8B70_trail.count = idx;
}
