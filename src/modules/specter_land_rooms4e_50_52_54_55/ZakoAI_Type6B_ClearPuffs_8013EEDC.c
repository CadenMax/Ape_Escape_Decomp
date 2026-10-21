#include "ctx.h"
#include "zakoshots.h"

extern ZakoType6BPuff D_80144A28_type6BPuffs[];

extern void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void ZakoAI_Type6B_ClearPuffs_8013EEDC(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        D_80144A28_type6BPuffs[i].life = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type6B_UpdatePuffs_8013F0CC);
}
