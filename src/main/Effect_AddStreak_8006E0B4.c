#include "ctx.h"

typedef struct {
    s16 x, y, z;
    u8 unk6;
    u8 pad7;
    u8 unk8, unk9, unkA;
    u8 padB;
} StructBAF60;

extern StructBAF60 D_800BAF60[];
extern u8 D_800B1C21;

// Fills the next D_800BAF60 entry (type 6) with a position and three bytes. Called by Effect_SpawnStreak_8006E13C.
void Effect_AddStreak_8006E0B4(s16 *arg0, s16 *arg1) {
    s32 i = D_800B1C21;

    do {
        D_800BAF60[i].unk6 = 6;
        D_800BAF60[i].x = arg0[0];
        D_800BAF60[i].y = arg0[1];
    } while (0);
    D_800BAF60[i].z = arg0[2];
    D_800BAF60[i].unk8 = arg1[0];
    D_800BAF60[i].unk9 = arg1[1];
    D_800BAF60[i].unkA = arg1[2];
    i = (i + 1) % 8;
    D_800B1C21 = i;
}
