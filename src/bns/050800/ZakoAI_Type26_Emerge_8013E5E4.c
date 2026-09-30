#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubA {
    u8 unk00[0x4];
    u16 unk04;
} SubA;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type26_BurrowFX_8013E528(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type26_Emerge_8013E5E4(Zako *arg0) {
    u16 temp;

    arg0->state = 3;
    arg0->anim = 1;
    temp = ((SubA *)arg0->animTable)->unk04;
    arg0->velZ = 0;
    arg0->velY = 0;
    arg0->velX = 0;
    arg0->animFrame = temp;
    ZakoAI_Type26_BurrowFX_8013E528(arg0);
    Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - (s16)arg0->posX, D_800EC2A0_player.posZ - (s16)arg0->posZ, 0, 0x1000);
}
