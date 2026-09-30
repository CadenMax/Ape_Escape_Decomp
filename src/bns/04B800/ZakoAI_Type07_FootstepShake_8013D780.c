#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type07_FootstepShake_8013D780(Zako *z) {
    s32 frame;

    frame = z->animFrame - z->animTable[z->anim * 2];
    if ((Math_InSquareXZ_80056E9C(z->posX - D_800EC2A0_player.posX, z->posZ - D_800EC2A0_player.posZ, 0xFA0) != 0) && ((frame == 0xF) || (frame == 0x31))) {
        Zako_ShakeCamera_800553EC(z, 1);
        Obj_PlaySE_80055424(z, 0xAC);
    }
}
