#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    char pad0[0x4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnEffect_8013F220(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, s32);

void ZakoAI_Type28_Emerge_8013F2DC(Zako *z) {
    u16 frame;

    z->state = 3;
    z->anim = 1;
    frame = z->animTable[2];
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->animFrame = frame;
    ZakoAI_Type28_SpawnEffect_8013F220(z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}
