#include "ctx.h"

typedef struct {
    s16 x, y, z;
    u8 unk6;
    u8 pad7;
    u8 unk8, unk9, unkA;
    u8 padB;
} StructBAF60;

extern StructBAF60 D_800BAF60_streaks[];
extern u8 D_800B1C21_streakNext;

// Fills the next D_800BAF60_streaks entry (type 6) with a position and three bytes. Called by Effect_SpawnStreak_8006E13C.
void Effect_AddStreak_8006E0B4(s16 *pos, s16 *arg1) {
    s32 i = D_800B1C21_streakNext;

    do {
        D_800BAF60_streaks[i].unk6 = 6;
        D_800BAF60_streaks[i].x = pos[0];
        D_800BAF60_streaks[i].y = pos[1];
    } while (0);
    D_800BAF60_streaks[i].z = pos[2];
    D_800BAF60_streaks[i].unk8 = arg1[0];
    D_800BAF60_streaks[i].unk9 = arg1[1];
    D_800BAF60_streaks[i].unkA = arg1[2];
    i = (i + 1) % 8;
    D_800B1C21_streakNext = i;
}
