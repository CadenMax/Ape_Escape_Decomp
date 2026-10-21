#include "ctx.h"
#include "zakoshots.h"

extern ZakoType26Shot D_801421D0_type26Shots[];
extern u8 D_80142270_type26ShotModel[];

extern void ZakoAI_Type26_BindShotModel_8013DF78(s32 arg0, u8 *arg1, s32 arg2);

void ZakoAI_Type26_InitShots_8013E0E0(s32 z) {
    s32 i;

    ZakoAI_Type26_BindShotModel_8013DF78(z, D_80142270_type26ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_801421D0_type26Shots[i].timer = 0;
    }
}
