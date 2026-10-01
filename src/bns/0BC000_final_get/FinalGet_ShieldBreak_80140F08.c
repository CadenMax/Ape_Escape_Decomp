#include "ctx.h"
#include "finalget.h"

extern void FinalGet_FloorDebrisSpawn_801407E4(s32, s32);
extern void Effect_Spawn_80069918(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_Shake_80048A20(s32);

void FinalGet_ShieldBreak_80140F08(FinalGetBoss *boss, s32 pos) {
    boss->timer = 0x168;
    boss->shield = 0;
    boss->radius = 0x80;
    FinalGet_FloorDebrisSpawn_801407E4(pos, 0x20);
    Effect_Spawn_80069918(0x112, pos);
    Sound_PlaySE_800878D0(0x92);
    Camera_Shake_80048A20(1);
}
