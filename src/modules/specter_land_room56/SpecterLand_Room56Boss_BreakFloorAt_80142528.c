#include "ctx.h"
#include "room56boss.h"

extern Room56BossFloorSection D_80145430_floorSections[];
extern u8 D_801441B8_breakFloorRing[];

extern void SpecterLand_Room56Boss_SetFloorSectionState_80142508(s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Room56Boss_BreakFloorAt_80142528(s16 *pos) {
    s16 x;
    s32 idx;

    x = *pos;
    idx = 0;

    if (x < -0x3E8) {
        idx = 1;
    } else if (x >= 0x3E9) {
        idx = 2;
    }

    SpecterLand_Room56Boss_SetFloorSectionState_80142508(idx, 2);
    D_80145430_floorSections[idx].blink = 0x32;
    Effect_SpawnRings_800702E4(pos, D_801441B8_breakFloorRing, 1, 0, 0);
    SpecterLand_Room56Boss_SpawnShardBurst_8013D4A4(pos);
    Camera_Shake_80048A20(2);
    Sound_PlaySE_800878D0(0x80);
    Sound_PlaySE_800878D0(0x6C);
    Sound_PlaySE_800878D0(0x60);
}
