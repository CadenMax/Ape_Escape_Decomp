#include "ctx.h"

typedef struct Unk80145430 {
    s8 unk0[9];
    s8 unk9;
    s8 unkA[2];
} Unk80145430;

extern Unk80145430 D_80145430_floorSections[];
extern u8 D_801441B8_breakFloorRing[];

extern void SpecterLand_Boss2_SetFloorSectionState_80142508(s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void SpecterLand_Boss2_SpawnShardBurst_8013D4A4(void *);
extern void Camera_Shake_80048A20(s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Boss2_BreakFloorAt_80142528(s16 *arg0) {
    s16 temp;
    s32 idx;

    temp = *arg0;
    idx = 0;
    if (temp < -0x3E8) {
        idx = 1;
    } else if (temp >= 0x3E9) {
        idx = 2;
    }
    SpecterLand_Boss2_SetFloorSectionState_80142508(idx, 2);
    D_80145430_floorSections[idx].unk9 = 0x32;
    Effect_SpawnRings_800702E4(arg0, D_801441B8_breakFloorRing, 1, 0, 0);
    SpecterLand_Boss2_SpawnShardBurst_8013D4A4(arg0);
    Camera_Shake_80048A20(2);
    Sound_PlaySE_800878D0(0x80);
    Sound_PlaySE_800878D0(0x6C);
    Sound_PlaySE_800878D0(0x60);
}
