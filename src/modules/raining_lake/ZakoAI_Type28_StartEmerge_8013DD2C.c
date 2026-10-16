#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnEffect_8013DC70(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type28_StartEmerge_8013DD2C(Zako *z) {
    u16 frame;

    z->state = 3;
    z->anim = 1;
    frame = ((SubA *)z->animTable)->anim1Start;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->animFrame = frame;
    ZakoAI_Type28_SpawnEffect_8013DC70(z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}
