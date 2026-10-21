#include "ctx.h"
#include "zakoshots.h"

extern ZakoType42Shot D_80141738_type42Shots[];

extern void ZakoAI_Type42_UpdateShots_8013DA0C(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void ZakoAI_Type42_InitShots_8013DC14(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_80141738_type42Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type42_UpdateShots_8013DA0C);
}
