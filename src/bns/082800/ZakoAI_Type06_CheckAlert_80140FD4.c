#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type06_PlayerInRange_80140FA0(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type06_CheckAlert_80140FD4(Zako *arg0) {
    if (ZakoAI_Type06_PlayerInRange_80140FA0(arg0) != 0) {
        arg0->state = 3;
        arg0->unk8F = 0;
        Obj_Countdown_800558AC(arg0, 0x1E);
        Obj_PlaySE_80055424(arg0, 0x9E);
    } else {
        return 0;
    }
    return 1;
}
