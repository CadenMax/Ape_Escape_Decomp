#include "ctx.h"

extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);
extern void Effect_SpawnDebris_80071180(void *arg0, s32 arg1);

// // Effects 0x109 (+0x105/0x103) at a position plus Effect_SpawnDebris_80071180, with SE 0x4B/0x4D/0x5F/0xB9 by variant (0..2 fall through). Called by stage modules and Breakable_Update_800914CC.
void func_8006AAC0(void *arg0, s32 arg1, s32 arg2) {
    Effect_Spawn_80069918(0x109, arg0);
    Effect_SpawnDebris_80071180(arg0, arg1);
    switch (arg2) {
    case 0:
    default:
        Effect_Spawn_80069918(0x105, arg0);
        Effect_Spawn_80069918(0x103, arg0);
        Sound_PlaySE_800878D0(0x4B);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 1:
        Sound_PlaySE_800878D0(0x4D);
        Sound_PlaySE_800878D0(0x5F);
        break;
    case 2:
        Sound_PlaySE_800878D0(0xB9);
        break;
    }
}
