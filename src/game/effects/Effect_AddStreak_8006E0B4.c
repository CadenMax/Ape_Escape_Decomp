#include "ctx.h"

typedef struct {
    s16 x, y, z;
    u8 life;                            // 0x06 frames left, 6 at spawn, 0 = free
    u8 pad7;
    u8 dx, dy, dz;                      // velocity, added to x/y/z each frame
    u8 padB;
} StructBAF60;

extern StructBAF60 D_800BAF60_streaks[];
extern u8 D_800B1C21_streakNext;

// Fills the next D_800BAF60_streaks entry (8-slot ring) with life 6, a position and the three velocity bytes. Only caller Effect_SpawnStreak_8006E13C.
void Effect_AddStreak_8006E0B4(s16 *pos, s16 *vel) {
    s32 i = D_800B1C21_streakNext;

    // do/while(0): makes the streakNext load issue before the array address; needed for the byte match
    do {
        D_800BAF60_streaks[i].life = 6;
        D_800BAF60_streaks[i].x = pos[0];
        D_800BAF60_streaks[i].y = pos[1];
    } while (0);

    D_800BAF60_streaks[i].z = pos[2];
    D_800BAF60_streaks[i].dx = vel[0];
    D_800BAF60_streaks[i].dy = vel[1];
    D_800BAF60_streaks[i].dz = vel[2];
    i = (i + 1) % 8;
    D_800B1C21_streakNext = i;
}
