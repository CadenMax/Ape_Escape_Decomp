#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnEffect_8014059C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, s32);

void ZakoAI_Type28_StartEmerge_80140658(Zako *z) {
    z->state = 3;
    z->anim = 1;
    z->animFrame = z->animTable[2];
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    ZakoAI_Type28_SpawnEffect_8014059C(z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}
