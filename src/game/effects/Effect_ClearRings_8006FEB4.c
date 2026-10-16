#include "ctx.h"

typedef struct {
    u8 pad[0x4A];
    u8 life;                            // 0x4A frames left, 0 = free
    u8 pad2[0x54 - 0x4A - 1];
} Struct800BAFC0;

extern Struct800BAFC0 D_800BAFC0_rings;

// Clears the 16 entries of D_800BAFC0_rings. Called by Effects_ClearPools_8006AA10.
void Effect_ClearRings_8006FEB4(void) {
    s32 i;
    u8 *base;
    Struct800BAFC0 *p;

    i = 0xF;
    base = (u8 *)&D_800BAFC0_rings;
    p = (Struct800BAFC0 *)(base + 0x4EC);
    do {
        p->life = 0;
        i -= 1;
        p -= 1;
    } while (i >= 0);
}
