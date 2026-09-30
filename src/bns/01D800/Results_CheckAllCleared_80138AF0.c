#include "ctx.h"

extern s8 D_80139B54[];
extern s16 D_80139592;
extern s32 Save_LevelStatus_80096660(s32);

void Results_CheckAllCleared_80138AF0(void) {
    s16 ok;
    s32 i;

    ok = 1;
    for (i = 0; D_80139B54[i] > 0; i++) {
        if (Save_LevelStatus_80096660(D_80139B54[i]) < 2) {
            ok = 0;
            break;
        }
    }
    D_80139592 = ok;
}
