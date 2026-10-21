#include "ctx.h"

extern s8 D_80139B54_allClearStages[];
extern s16 D_80139592_allCleared;
extern s32 Save_StageStatus_80096660(s32);

void Results_CheckAllCleared_80138AF0(void) {
    s16 ok;
    s32 i;

    ok = 1;

    for (i = 0; D_80139B54_allClearStages[i] > 0; i++) {
        if (Save_StageStatus_80096660(D_80139B54_allClearStages[i]) < 2) {
            ok = 0;
            break;
        }
    }

    D_80139592_allCleared = ok;
}
