#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnEffect_8014059C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, s32);

void ZakoAI_Type28_StartEmerge_80140658(Zako *arg0) {
    arg0->state = 3;
    arg0->anim = 1;
    arg0->animFrame = arg0->animTable[2];
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    ZakoAI_Type28_SpawnEffect_8014059C(arg0);
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->posX), (s16)(D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
}
