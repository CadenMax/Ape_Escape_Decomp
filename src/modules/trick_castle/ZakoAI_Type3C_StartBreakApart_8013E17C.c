#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type3C_BreakSE_8013E15C(Zako *);
extern void Obj_Countdown_800558AC(Zako *, int);
extern void ZakoAI_Type3C_InitPieces_8013DD64(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type3C_StartBreakApart_8013E17C(Zako *z) {
    ZakoAI_Type3C_BreakSE_8013E15C(z);
    z->state = 0xD;
    z->size = 0;
    Obj_Countdown_800558AC(z, 0x5A);
    ZakoAI_Type3C_InitPieces_8013DD64(z);
    Zako_DropItems_8005218C(z);
    Zako_DisableCollision_80051E54(z);
}
