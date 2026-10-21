#include "ctx.h"
#include "zakoshots.h"

extern ZakoType1AShot D_80141418_type1AShots[];
extern void ZakoAI_Type20_UpdateShots_8013DDD8(void);
extern void Zako_AddFrameHook_800575A8(void *);

void ZakoAI_Type20_ClearShots_8013DBF8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_80141418_type1AShots[i].life = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type20_UpdateShots_8013DDD8);
}
