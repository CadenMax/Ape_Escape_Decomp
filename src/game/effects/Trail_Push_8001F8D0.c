#include "ctx.h"
#include "gadget.h"

typedef struct {
    u8 b[8];
} Buf8;

typedef struct {
    Buf8 lo;
    Buf8 hi;
    s32 life;                           // 0x10 0xFF when pushed, Trail_Draw fades it
} Item;

typedef struct {
    s32 count;                          // index of the newest item (Trail_Draw's head)
    Item items[12];
} Pool;

// the Stun Club points u.stunClub.outer / inner, copied as unaligned bytes
typedef struct {
    u8 pad[0x34];
    Buf8 outer;
    Buf8 inner;
} ClubPts;

extern Pool D_800B8B70_trail;
extern Gadgets D_800F51E0_gadgets;

void Trail_Push_8001F8D0(void) {
    s32 idx;

    idx = (D_800B8B70_trail.count + 1) % 12;
    D_800B8B70_trail.items[idx].lo = ((ClubPts *)&D_800F51E0_gadgets)->outer;
    D_800B8B70_trail.items[idx].hi = ((ClubPts *)&D_800F51E0_gadgets)->inner;
    D_800B8B70_trail.items[idx].life = 0xFF;
    D_800B8B70_trail.count = idx;
}
