#include "ctx.h"

extern u8 D_80141B54_hitRings[];
extern void Effect_SpawnRings_800702E4(s16 *, u8 *, s32, s32, s16 *);
extern void Effect_Spawn_80069918(s32, s16 *);

// Also called by main Gimmick_Signal_8005B8A0 (cmd 2) when the room is 0x29.
void GreatWall_HitEffect_8013D358(s16 arg0, s32 arg1, s16 arg2) {
    s16 sp18[3];
    s16 sp20[3];

    sp18[0] = arg0;
    sp18[1] = arg1 - 0x80;
    sp20[2] = -0x1000;
    sp18[2] = arg2;
    sp20[0] = 0;
    sp20[1] = 0;
    Effect_SpawnRings_800702E4(sp18, D_80141B54_hitRings, 1, 4, sp20);
    Effect_Spawn_80069918(0x112, sp18);
}
