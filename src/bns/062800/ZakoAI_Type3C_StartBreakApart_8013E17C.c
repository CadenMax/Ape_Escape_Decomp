#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type3C_BreakSE_8013E15C(Zako *);
extern void Obj_Countdown_800558AC(Zako *, int);
extern void ZakoAI_Type3C_InitPieces_8013DD64(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type3C_StartBreakApart_8013E17C(Zako *arg0) {
    ZakoAI_Type3C_BreakSE_8013E15C(arg0);
    arg0->state = 0xD;
    arg0->size = 0;
    Obj_Countdown_800558AC(arg0, 0x5A);
    ZakoAI_Type3C_InitPieces_8013DD64(arg0);
    Zako_DropItems_8005218C(arg0);
    Zako_DisableCollision_80051E54(arg0);
}
