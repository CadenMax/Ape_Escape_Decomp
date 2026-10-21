#include "ctx.h"
#include "zakoshots.h"

extern ZakoType26Shot D_801412E0_type26Shots[];
extern u8 D_80141380_type26ShotModel[];

extern void ZakoAI_Type26_BindShotModel_8013F2EC(void *, void *, s32);

void ZakoAI_Type26_InitShots_8013F454(void *z) {
    s32 i;

    ZakoAI_Type26_BindShotModel_8013F2EC(z, D_80141380_type26ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_801412E0_type26Shots[i].timer = 0;
    }
}
