#include "ctx.h"
#include "room56boss.h"

extern void SpecterLand_Room56Boss_SetAnim_801406F8(s32);
extern void SpecterLand_Room56Boss_FixedPointBurst_8014081C(void);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, void *);
extern void Sound_PlaySE_800878D0(s32);
extern u8 D_80144BF4_bossState;
extern u8 D_80143F18_facingRing[];
extern Room56BossPart D_80144460_bossParts[];

void SpecterLand_Room56Boss_StartDroneAttack_8014092C(void) {
    s16 sp[4];
    Room56BossPart *p;

    p = D_80144460_bossParts;
    D_80144BF4_bossState = 2;
    SpecterLand_Room56Boss_SetAnim_801406F8(1);
    SpecterLand_Room56Boss_FixedPointBurst_8014081C();
    sp[1] = -0x3300;
    sp[0] = 0;
    sp[2] = 0xEB8;
    Effect_SpawnRings_800702E4(sp, D_80143F18_facingRing, 1, 0, &p->dir);
    Sound_PlaySE_800878D0(0x81);
    Sound_PlaySE_800878D0(0x82);
}
