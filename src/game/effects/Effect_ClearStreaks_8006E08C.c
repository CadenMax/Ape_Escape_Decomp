#include "ctx.h"

typedef struct {
    u8 pad0[6];
    u8 life;                            // 0x06 0 = free
    u8 pad1[5];
} StructBAF60;

extern StructBAF60 D_800BAF60_streaks;

// Clears the 8 entries of D_800BAF60_streaks. Called by Effects_ClearPools_8006AA10.
void Effect_ClearStreaks_8006E08C(void) {
    s32 i;
    u8 *p;

    i = 7;
    p = (u8 *)&D_800BAF60_streaks;
    p = p + 0x54;
    do {
        p[6] = 0;
        i -= 1;
        p -= 0xC;
    } while (i >= 0);
}
