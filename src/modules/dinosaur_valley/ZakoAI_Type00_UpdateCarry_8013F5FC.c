#include "ctx.h"
#include "zako.h"

extern s16 ZakoAI_Type00_IsStickShaken_8013D000(void);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type00_AddGrabHitSphere_8013F368(Zako *);

void ZakoAI_Type00_UpdateCarry_8013F5FC(Zako *z) {
    if (z->flags.w & 1) {
        if ((z->state == 7) && (ZakoAI_Type00_IsStickShaken_8013D000() != 0)) {
            z->state = 1;
            z->anim = 0;
            z->flags.w &= ~1;
            z->animFrame = *z->animTable;
            Obj_Countdown_800558AC(z, 0x3C);
            return;
        }

        ZakoAI_Type00_AddGrabHitSphere_8013F368(z);
    }
}
