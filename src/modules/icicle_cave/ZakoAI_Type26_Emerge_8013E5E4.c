#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    u8 unk00[0x4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type26_BurrowEffect_8013E528(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type26_Emerge_8013E5E4(Zako *z) {
    u16 frame;

    z->state = 3;
    z->anim = 1;
    frame = ((SubA *)z->animTable)->anim1Start;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    z->animFrame = frame;
    ZakoAI_Type26_BurrowEffect_8013E528(z);
    Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - (s16)z->posX, D_800EC2A0_player.posZ - (s16)z->posZ, 0, 0x1000);
}
