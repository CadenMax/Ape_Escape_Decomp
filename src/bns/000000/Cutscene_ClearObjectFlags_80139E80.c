#include "ctx.h"

extern u32 D_8013C5D8;
extern u8 *D_8013C5E4;

void Cutscene_ClearObjectFlags_80139E80(void) {
    u32 i;

    for (i = 0; i < D_8013C5D8; i++) {
        D_8013C5E4[i] = 0;
    }
}
