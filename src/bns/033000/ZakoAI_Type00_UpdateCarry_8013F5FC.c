#include "ctx.h"
#include "zako.h"

extern s16 ZakoAI_Type00_IsStickShaken_8013D000(void);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type00_AddGrabHitSphere_8013F368(Zako *);

void ZakoAI_Type00_UpdateCarry_8013F5FC(Zako *arg0) {
    if (arg0->flags.w & 1) {
        if ((arg0->state == 7) && (ZakoAI_Type00_IsStickShaken_8013D000() != 0)) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->flags.w &= ~1;
            arg0->animFrame = *arg0->animTable;
            Obj_Countdown_800558AC(arg0, 0x3C);
            return;
        }
        ZakoAI_Type00_AddGrabHitSphere_8013F368(arg0);
    }
}
