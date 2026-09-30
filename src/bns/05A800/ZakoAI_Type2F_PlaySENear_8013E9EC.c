#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type2F_PlaySENear_8013E9EC(Zako *arg0, s32 arg1) {
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0xA00) != 0) {
        Obj_PlaySE_80055424(arg0, arg1);
    }
}
