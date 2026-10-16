#include "ctx.h"

extern u8 D_80141B54_hitRings[];
extern void Effect_SpawnRings_800702E4(s16 *, u8 *, s32, s32, s16 *);
extern void Effect_Spawn_80069918(s32, s16 *);

// Also called by main Mechanism_Signal_8005B8A0 (cmd 2) when the room is 0x29.
void GreatWall_HitEffect_8013D358(s16 x, s32 y, s16 z) {
    s16 pos[3];
    s16 dir[3];

    pos[0] = x;
    pos[1] = y - 0x80;
    dir[2] = -0x1000;
    pos[2] = z;
    dir[0] = 0;
    dir[1] = 0;
    Effect_SpawnRings_800702E4(pos, D_80141B54_hitRings, 1, 4, dir);
    Effect_Spawn_80069918(0x112, pos);
}
