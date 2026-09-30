#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type07_FootstepShake_8013D780(Zako *arg0) {
    s32 temp_s1;

    temp_s1 = arg0->animFrame - arg0->animTable[arg0->anim * 2];
    if ((Math_InSquareXZ_80056E9C(arg0->posX - D_800EC2A0_player.posX, arg0->posZ - D_800EC2A0_player.posZ, 0xFA0) != 0) && ((temp_s1 == 0xF) || (temp_s1 == 0x31))) {
        Zako_ShakeCamera_800553EC(arg0, 1);
        Obj_PlaySE_80055424(arg0, 0xAC);
    }
}
