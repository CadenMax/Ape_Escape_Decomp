#include "ctx.h"
#include "room56boss.h"

extern Room56BossCtl D_80144BE8_bossCtl;
extern u8 D_80143F18_facingRing;

extern void SpecterLand_Room56Boss_SetAnim_801406F8(s32 arg0);
extern void Effect_SpawnRings_800702E4(void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4);
extern void Sound_PlaySE_800878D0(s32 arg0);

void SpecterLand_Room56Boss_ExposeArm_801409AC(void) {
    D_80144BE8_bossCtl.state = 0xA;
    D_80144BE8_bossCtl.timer = 0x5A;
    SpecterLand_Room56Boss_SetAnim_801406F8(D_80144BE8_bossCtl.arm + 9);
    Effect_SpawnRings_800702E4(&D_80144BE8_bossCtl.armPart->tip, &D_80143F18_facingRing, 1, 0, &D_80144BE8_bossCtl.armPart->dir);
    Sound_PlaySE_800878D0(0x27);
    Sound_PlaySE_800878D0(0x28);
}
