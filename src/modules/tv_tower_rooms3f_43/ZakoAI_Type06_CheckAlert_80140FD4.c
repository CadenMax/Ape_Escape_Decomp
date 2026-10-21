#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type06_PlayerInRange_80140FA0(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type06_CheckAlert_80140FD4(Zako *z) {
    if (ZakoAI_Type06_PlayerInRange_80140FA0(z) != 0) {
        z->state = 3;
        z->unk8F = 0;
        Obj_Countdown_800558AC(z, 0x1E);
        Obj_PlaySE_80055424(z, 0x9E);
    } else {
        return 0;
    }

    return 1;
}
