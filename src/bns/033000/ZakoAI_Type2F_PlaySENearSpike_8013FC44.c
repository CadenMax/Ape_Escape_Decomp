#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32 a, s32 b, s32 c);
extern void Obj_PlaySE_80055424(Zako *a, s32 b);

void ZakoAI_Type2F_PlaySENearSpike_8013FC44(Zako *arg0, s32 arg1) {
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0xA00) != 0) {
        Obj_PlaySE_80055424(arg0, arg1);
    }
}
