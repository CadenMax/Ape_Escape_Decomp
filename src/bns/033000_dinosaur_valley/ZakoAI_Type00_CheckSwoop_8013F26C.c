#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s16 a, s16 b, s16 c);
extern void Obj_PlaySE_80055424(Zako *e, s32 b);

void ZakoAI_Type00_CheckSwoop_8013F26C(Zako *e) {
    if ((u32) (e->state - 2) >= 2U) {
        if (Player_WithinXZ_80057114(e->homeX, e->homeZ, e->areaRadius) != 0) {
            e->state = 2;
            e->anim = 2;
            e->animFrame = e->animTable[4];
            Obj_PlaySE_80055424(e, 0xB3);
            e->scaleX = D_800EC2A0_player.posX;
            e->scaleZ = D_800EC2A0_player.posZ;
        }
    }
}
