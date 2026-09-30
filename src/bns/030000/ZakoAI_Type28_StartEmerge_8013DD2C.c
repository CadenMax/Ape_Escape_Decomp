#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    u8 pad0[4];
    u16 unk4;
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnEffect_8013DC70(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type28_StartEmerge_8013DD2C(Zako *arg0) {
    u16 temp;

    arg0->state = 3;
    arg0->anim = 1;
    temp = ((SubA *)arg0->animTable)->unk4;
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    arg0->animFrame = temp;
    ZakoAI_Type28_SpawnEffect_8013DC70(arg0);
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->posX), (s16)(D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
}
