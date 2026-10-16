#include "ctx.h"
#include "tvtowerboss.h"

extern void TVTower_SetActorAnim_80140948(TVBossActor *, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void TVTower_LoopSEBStart_8013DC10(s32);
extern u8 D_80143F05_itemDropped;

void TVTower_Boss_StartTakeoff_8014097C(TVBossActor *self) {
    self->state = 8;
    self->target.vy = -0x1480;
    self->target.vz = 0x978;
    self->target.vx = 0;
    self->lookAt = self->target;
    self->orbitAngle = 0x400;
    self->orbitRadius = 0x578;
    self->timer = 0x28;
    self->frameCount = 0;
    self->velY = -0x3C;
    self->lookAt.vy = self->posY;
    TVTower_SetActorAnim_80140948(self, 5);
    Sound_PlaySE_800878D0(0x8C);
    TVTower_LoopSEBStart_8013DC10(0xBB);
    D_80143F05_itemDropped = 0;
}
