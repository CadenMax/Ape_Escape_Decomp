#include "ctx.h"
#include "zako.h"

extern s32 D_80141158_type01BombHit;
extern void ZakoAI_Type4F_Explode_8013E994(void);

void ZakoAI_Type4F_CheckHitMount_8013EA38(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 5) {
        D_80141158_type01BombHit = 1;
        ZakoAI_Type4F_Explode_8013E994();
        return;
    }
    if (arg0->state == 1) {
        arg0->state = 2;
    }
}
