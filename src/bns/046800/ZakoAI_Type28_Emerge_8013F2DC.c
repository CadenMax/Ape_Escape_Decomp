#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    char pad0[0x4];
    u16 unk4;
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type28_SpawnFx_8013F220(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, s32);

void ZakoAI_Type28_Emerge_8013F2DC(Zako *arg0) {
    u16 temp;

    arg0->state = 3;
    arg0->anim = 1;
    temp = arg0->animTable[2];
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    arg0->animFrame = temp;
    ZakoAI_Type28_SpawnFx_8013F220(arg0);
    Obj_TurnToward_8005687C(arg0, (s16)(D_800EC2A0_player.posX - arg0->posX), (s16)(D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
}
