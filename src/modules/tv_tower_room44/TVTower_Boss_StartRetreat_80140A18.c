#include "ctx.h"
#include "tvtowerboss.h"

extern void TVTower_SetActorAnim_80140948(TVBossActor *arg0, s32 arg1);
extern void Sound_PlaySE_800878D0(s32 arg0);

void TVTower_Boss_StartRetreat_80140A18(TVBossActor *self) {
    self->state = 0xF;
    self->target.vy = -0x1800;
    self->target.vz = 0x1400;
    self->target.vx = 0;
    self->lookAt = self->target;
    self->turning = 1;
    self->effectC8Frames = 0;
    TVTower_SetActorAnim_80140948(self, 9);
    Sound_PlaySE_800878D0(0x8C);
    Sound_PlaySE_800878D0(0x4D);
}
