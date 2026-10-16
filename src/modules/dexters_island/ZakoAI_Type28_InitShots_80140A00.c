#include "ctx.h"
#include "zakoshots.h"

extern ZakoType28Shot D_801440F0_type28Shots[8];
extern u8 D_80144190_type28ShotModel[];

extern void ZakoAI_Type28_LoadShotModel_80140898(s32 arg0, u8 *arg1, s32 arg2);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));
extern void ZakoAI_Type28_UpdateShots_80140CAC(void);

void ZakoAI_Type28_InitShots_80140A00(s32 z) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_80140898(z, D_80144190_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_801440F0_type28Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_80140CAC);
}
