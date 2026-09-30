#include "ctx.h"
#include "tvtowerboss.h"

extern u8 D_80143F04_waitingFlag;
extern TVBossActor D_80143D70_bossActors;
extern void TVTower_Boss_StartTakeoff_8014097C(TVBossActor *);
extern void Camera_Shake_80048A20(int);

void TVTower_Boss_Start_80140760(void) {
    D_80143F04_waitingFlag = 0;
    TVTower_Boss_StartTakeoff_8014097C(&D_80143D70_bossActors);
    Camera_Shake_80048A20(1);
}
